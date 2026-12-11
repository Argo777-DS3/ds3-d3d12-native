// I-0144 12.1 suite 11: viewpoints on the m38 lava planes (read-only). Adapted from tools/Find-IndoorPoints.cs (same triangle loading,
// transform and 2 m XZ grid / DDA); C# 5 only (Windows PowerShell 5.1 Add-Type).
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Numerics;
using System.Text;
using SoulsFormats;

public static class LavaViews
{
    public static List<float[]> Tris = new List<float[]>();
    public static List<int> TriPiece = new List<int>();
    public static List<string> PieceNames = new List<string>();
    static Dictionary<string, List<Vector3[]>[]> Cache = new Dictionary<string, List<Vector3[]>[]>();
    public static StringBuilder Log = new StringBuilder();
    public static int Skipped;
    static Dictionary<long, List<int>> Grid;
    const float Cell = 2f;
    static long Key(int cx, int cz) { return ((long)cx << 32) ^ (uint)cz; }

    // [0] = occluder triangles, [1] = lava-material triangles
    static List<Vector3[]>[] LoadModel(string mapDir, string area, string model)
    {
        List<Vector3[]>[] res;
        if (Cache.TryGetValue(model, out res)) return res;
        res = new List<Vector3[]>[] { new List<Vector3[]>(), new List<Vector3[]>() };
        string file = Path.Combine(mapDir, area + "_" + model.Substring(1) + ".mapbnd.dcx");
        if (!File.Exists(file)) { Log.AppendLine("missing " + file); Cache[model] = res; return res; }
        var bnd = BND4.Read(DCX.Decompress(File.ReadAllBytes(file)));
        foreach (var f in bnd.Files)
        {
            if (!f.Name.EndsWith(".flver", StringComparison.OrdinalIgnoreCase)) continue;
            var flv = FLVER.Read(f.Bytes);
            foreach (var mesh in flv.Meshes)
            {
                string mtd = (mesh.MaterialIndex >= 0 && mesh.MaterialIndex < flv.Materials.Count) ? flv.Materials[mesh.MaterialIndex].MTD : "";
                int target = mtd.IndexOf("FlowVertexOffset", StringComparison.OrdinalIgnoreCase) >= 0 ? 1 : 0;
                var verts = new List<Vector3>();
                foreach (var vg in mesh.VertexGroups) foreach (var v in vg.Vertices) verts.Add(v.Position);
                foreach (var fs in mesh.FaceSets)
                {
                    uint flags = (uint)fs.Flags;
                    if ((flags & 0x03000000u) != 0 || (flags & 0x80000000u) != 0) continue;
                    var idx = fs.Vertices.Select(x => (long)x).ToArray();
                    long restart = fs.IndexSize == 16 ? 0xFFFFL : 0xFFFFFFFFL;
                    if (fs.TriangleStrip)
                    {
                        bool flip = false;
                        for (int i = 0; i + 2 < idx.Length; i++)
                        {
                            long a = idx[i], b = idx[i + 1], c = idx[i + 2];
                            if (a == restart || b == restart || c == restart) { flip = false; continue; }
                            if (a != b && b != c && a != c && a < verts.Count && b < verts.Count && c < verts.Count)
                                res[target].Add(flip ? new[] { verts[(int)a], verts[(int)c], verts[(int)b] } : new[] { verts[(int)a], verts[(int)b], verts[(int)c] });
                            flip = !flip;
                        }
                    }
                    else
                        for (int i = 0; i + 2 < idx.Length; i += 3)
                        {
                            long a = idx[i], b = idx[i + 1], c = idx[i + 2];
                            if (a < verts.Count && b < verts.Count && c < verts.Count) res[target].Add(new[] { verts[(int)a], verts[(int)b], verts[(int)c] });
                        }
                }
            }
        }
        Cache[model] = res; return res;
    }

    static Matrix4x4 PartMatrix(MSB3.Part p)
    {
        const float d2r = (float)(Math.PI / 180.0);
        return Matrix4x4.CreateScale(p.Scale) * Matrix4x4.CreateRotationX(p.Rotation.X * d2r) * Matrix4x4.CreateRotationZ(p.Rotation.Z * d2r)
             * Matrix4x4.CreateRotationY(p.Rotation.Y * d2r) * Matrix4x4.CreateTranslation(p.Position);
    }

    static void BuildGrid()
    {
        Grid = new Dictionary<long, List<int>>();
        for (int i = 0; i < Tris.Count; i++)
        {
            var t = Tris[i];
            float x0 = Math.Min(t[0], Math.Min(t[3], t[6])), x1 = Math.Max(t[0], Math.Max(t[3], t[6]));
            float z0 = Math.Min(t[2], Math.Min(t[5], t[8])), z1 = Math.Max(t[2], Math.Max(t[5], t[8]));
            int cx0 = (int)Math.Floor(x0 / Cell), cx1 = (int)Math.Floor(x1 / Cell), cz0 = (int)Math.Floor(z0 / Cell), cz1 = (int)Math.Floor(z1 / Cell);
            if ((long)(cx1 - cx0 + 1) * (cz1 - cz0 + 1) > 4000) { Skipped++; if (Skipped <= 20) Log.AppendLine(string.Format("left out: piece {0} x {1:F0}..{2:F0} z {3:F0}..{4:F0}", PieceNames[TriPiece[i]], x0, x1, z0, z1)); continue; }
            for (int cx = cx0; cx <= cx1; cx++) for (int cz = cz0; cz <= cz1; cz++)
            { List<int> l; long k = Key(cx, cz); if (!Grid.TryGetValue(k, out l)) { l = new List<int>(); Grid[k] = l; } l.Add(i); }
        }
    }

    static float Hit(Vector3 o, Vector3 d, float[] t)
    {
        var v0 = new Vector3(t[0], t[1], t[2]); var e1 = new Vector3(t[3], t[4], t[5]) - v0; var e2 = new Vector3(t[6], t[7], t[8]) - v0;
        var p = Vector3.Cross(d, e2); float det = Vector3.Dot(e1, p);
        if (Math.Abs(det) < 1e-9f) return float.PositiveInfinity;
        float inv = 1f / det; var s = o - v0; float u = Vector3.Dot(s, p) * inv; if (u < 0 || u > 1) return float.PositiveInfinity;
        var q = Vector3.Cross(s, e1); float v = Vector3.Dot(d, q) * inv; if (v < 0 || u + v > 1) return float.PositiveInfinity;
        float dist = Vector3.Dot(e2, q) * inv; return dist > 1e-4f ? dist : float.PositiveInfinity;
    }

    // nearest hit within max along d (unit); tri = index of the triangle hit or -1
    static float Cast(Vector3 o, Vector3 d, float max, out int tri)
    {
        var seen = new HashSet<int>(); float best = max; tri = -1;
        int cx = (int)Math.Floor(o.X / Cell), cz = (int)Math.Floor(o.Z / Cell);
        int sx = d.X > 0 ? 1 : -1, sz = d.Z > 0 ? 1 : -1;
        float tdx = Math.Abs(d.X) > 1e-6f ? Cell / Math.Abs(d.X) : float.PositiveInfinity;
        float tdz = Math.Abs(d.Z) > 1e-6f ? Cell / Math.Abs(d.Z) : float.PositiveInfinity;
        float tx = Math.Abs(d.X) > 1e-6f ? ((d.X > 0 ? (cx + 1) * Cell - o.X : o.X - cx * Cell) / Math.Abs(d.X)) : float.PositiveInfinity;
        float tz = Math.Abs(d.Z) > 1e-6f ? ((d.Z > 0 ? (cz + 1) * Cell - o.Z : o.Z - cz * Cell) / Math.Abs(d.Z)) : float.PositiveInfinity;
        for (int step = 0; step < 300; step++)
        {
            List<int> l;
            if (Grid.TryGetValue(Key(cx, cz), out l))
                foreach (int i in l) { if (!seen.Add(i)) continue; float h = Hit(o, d, Tris[i]); if (h < best) { best = h; tri = i; } }
            float tnext = Math.Min(tx, tz);
            if (best <= tnext || tnext > max) break;
            if (tx < tz) { cx += sx; tx += tdx; } else { cz += sz; tz += tdz; }
        }
        return best;
    }

    // all hit heights of a vertical line through (x,z) between yLo and yHi (ascending), with their triangle
    static List<KeyValuePair<float, int>> Column(float x, float z, float yLo, float yHi)
    {
        var res = new List<KeyValuePair<float, int>>();
        List<int> l; if (!Grid.TryGetValue(Key((int)Math.Floor(x / Cell), (int)Math.Floor(z / Cell)), out l)) return res;
        var o = new Vector3(x, yHi, z); var d = new Vector3(0, -1, 0);
        foreach (int i in l) { float h = Hit(o, d, Tris[i]); if (!float.IsPositiveInfinity(h)) { float y = yHi - h; if (y >= yLo) res.Add(new KeyValuePair<float, int>(y, i)); } }
        res.Sort((a, b) => a.Key.CompareTo(b.Key));
        return res;
    }

    // standing floors of a column: slabs (hits within 0.5 m merged, the top kept) with >= 2.2 m of free height above them
    static List<float> Floors(float x, float z, float yLo, float yHi)
    {
        var hits = Column(x, z, yLo, yHi + 3f); var slabs = new List<float[]>(); // [bottom, top]
        foreach (var h in hits) { if (slabs.Count > 0 && h.Key - slabs[slabs.Count - 1][1] < 0.5f) slabs[slabs.Count - 1][1] = h.Key; else slabs.Add(new float[] { h.Key, h.Key }); }
        var res = new List<float>();
        for (int i = 0; i < slabs.Count; i++)
        {
            float top = slabs[i][1]; if (top > yHi) continue;
            float head = i + 1 < slabs.Count ? slabs[i + 1][0] - top : 99f;
            if (head >= 2.2f) res.Add(top);
        }
        return res;
    }

    class Cand { public string Src; public float X, Y, Z, Vis, Edge, Yaw, YawVis; public int Visible; public float F3d0; public Dictionary<int,int> Block = new Dictionary<int,int>(); }

    public static void Run(string msbPath, string mapDir, string area, string outDir, string logPath)
    {
        Tris.Clear(); TriPiece.Clear(); PieceNames.Clear(); Cache.Clear(); Skipped = 0;
        var msb = MSB3.Read(DCX.Decompress(File.ReadAllBytes(msbPath)));
        string[] lavaParts = { "m001580_9000", "m001581_9000" };
        var lavaTris = new Dictionary<string, List<float[]>>();
        var pieceBox = new Dictionary<string, Vector3[]>();
        foreach (var p in msb.Parts.MapPieces)
        {
            var model = LoadModel(mapDir, area, p.ModelName); var m = PartMatrix(p);
            int pi = PieceNames.Count; PieceNames.Add(p.Name);
            foreach (var t in model[0])
            {
                var a = Vector3.Transform(t[0], m); var b = Vector3.Transform(t[1], m); var c = Vector3.Transform(t[2], m);
                Tris.Add(new[] { a.X, a.Y, a.Z, b.X, b.Y, b.Z, c.X, c.Y, c.Z }); TriPiece.Add(pi);
            }
            if (lavaParts.Contains(p.Name))
            {
                var lt = new List<float[]>(); var mn = new Vector3(1e9f); var mx = new Vector3(-1e9f);
                foreach (var t in model[1])
                {
                    var a = Vector3.Transform(t[0], m); var b = Vector3.Transform(t[1], m); var c = Vector3.Transform(t[2], m);
                    lt.Add(new[] { a.X, a.Y, a.Z, b.X, b.Y, b.Z, c.X, c.Y, c.Z });
                }
                lavaTris[p.Name] = lt;
                var allmn = new Vector3(1e9f); var allmx = new Vector3(-1e9f);
                foreach (var lst in model) foreach (var t in lst) foreach (var v in t) { var w = Vector3.Transform(v, m); allmn = Vector3.Min(allmn, w); allmx = Vector3.Max(allmx, w); }
                pieceBox[p.Name] = new[] { allmn, allmx };
            }
        }
        BuildGrid();
        Log.AppendLine("occluder triangles " + Tris.Count + ", left out (too large) " + Skipped);

        // bonfires
        var fires = new List<KeyValuePair<string, Vector3>>();
        foreach (var o in msb.Parts.Objects) if (o.ModelName == "o000100") fires.Add(new KeyValuePair<string, Vector3>(o.EventEntityID.ToString(), o.Position));
        fires.Sort((a, b) => string.CompareOrdinal(a.Key, b.Key));
        // other (non map piece) parts and regions as candidates / name lookup
        var named = new List<KeyValuePair<string, Vector3>>(); var partCands = new List<KeyValuePair<string, Vector3>>();
        foreach (var p in msb.Parts.GetEntries())
        {
            string tn = p.GetType().Name; if (tn == "MapPiece") continue;
            named.Add(new KeyValuePair<string, Vector3>(p.Name, p.Position));
            if (tn == "Enemy" || tn == "Player") partCands.Add(new KeyValuePair<string, Vector3>(tn + ":" + p.Name, p.Position));
        }
        foreach (var r in msb.Regions.GetEntries())
        {
            string tn = r.GetType().Name;
            if (tn == "InvasionPoint" || tn == "SpawnPoint" || tn == "EnvironmentMapPoint") partCands.Add(new KeyValuePair<string, Vector3>(tn + ":" + r.Name, r.Position));
        }
        Directory.CreateDirectory(outDir);
        var summary = new StringBuilder();
        var fireHdr = string.Join("\t", fires.Select(f => "d3d_fire" + f.Key + "\td_h_fire" + f.Key).ToArray());
        string hdr = "plan\trank\tsrc\tx\ty\tz\tfloor_y\teye_y\tvisible_share\tdist_to_lava_edge_h\tyaw_to_centre_deg\tyaw_to_visible_centroid_deg\tnearest_msb_part\tnearest_part_dist\ttop_blocker\t" + fireHdr;
        var allRows = new List<string>(); var topRows = new List<string>(); allRows.Add(hdr); topRows.Add(hdr);

        foreach (string plan in lavaParts)
        {
            var lt = lavaTris[plan];
            float lmnx = 1e9f, lmxx = -1e9f, lmny = 1e9f, lmxy = -1e9f, lmnz = 1e9f, lmxz = -1e9f;
            foreach (var t in lt) for (int k = 0; k < 3; k++) { float x = t[k * 3], y = t[k * 3 + 1], z = t[k * 3 + 2];
                lmnx = Math.Min(lmnx, x); lmxx = Math.Max(lmxx, x); lmny = Math.Min(lmny, y); lmxy = Math.Max(lmxy, y); lmnz = Math.Min(lmnz, z); lmxz = Math.Max(lmxz, z); }
            summary.AppendLine(string.Format("{0}: lava-material triangles {1}; lava mesh bbox x {2:F2}..{3:F2} y {4:F3}..{5:F3} z {6:F2}..{7:F2}", plan, lt.Count, lmnx, lmxx, lmny, lmxy, lmnz, lmxz));
            var pb = pieceBox[plan];
            summary.AppendLine(string.Format("{0}: whole piece bbox (all meshes) x {1:F2}..{2:F2} y {3:F2}..{4:F2} z {5:F2}..{6:F2}", plan, pb[0].X, pb[1].X, pb[0].Y, pb[1].Y, pb[0].Z, pb[1].Z));
            // surface samples: 2 m grid over the triangles' XZ projection, y interpolated
            var samples = new List<Vector3>();
            for (float x = (float)Math.Floor(lmnx); x <= lmxx; x += 2f) for (float z = (float)Math.Floor(lmnz); z <= lmxz; z += 2f)
            {
                foreach (var t in lt)
                {
                    float x0 = t[0], z0 = t[2], x1 = t[3], z1 = t[5], x2 = t[6], z2 = t[8];
                    float den = (z1 - z2) * (x0 - x2) + (x2 - x1) * (z0 - z2); if (Math.Abs(den) < 1e-9f) continue;
                    float a = ((z1 - z2) * (x - x2) + (x2 - x1) * (z - z2)) / den, b = ((z2 - z0) * (x - x2) + (x0 - x2) * (z - z2)) / den, c = 1 - a - b;
                    if (a < 0 || b < 0 || c < 0) continue;
                    samples.Add(new Vector3(x, a * t[1] + b * t[4] + c * t[7], z)); break;
                }
            }
            float lavaY = samples.Count > 0 ? samples.Average(s => s.Y) : (lmny + lmxy) / 2;
            var centre = new Vector3(samples.Average(s => s.X), lavaY, samples.Average(s => s.Z));
            summary.AppendLine(string.Format("{0}: {1} surface samples (2 m grid), surface y mean {2:F3}, centre x {3:F2} z {4:F2}", plan, samples.Count, lavaY, centre.X, centre.Z));

            // above the surface: map pieces within 3 m over the samples (other than the lava mesh itself)
            var above = new Dictionary<string, int>(); int covered = 0; float minUp = 99;
            foreach (var s in samples)
            {
                int tri; float h = Cast(new Vector3(s.X, s.Y + 0.05f, s.Z), new Vector3(0, 1, 0), 3f, out tri);
                if (tri >= 0) { covered++; minUp = Math.Min(minUp, h); string n = PieceNames[TriPiece[tri]]; int c0; above.TryGetValue(n, out c0); above[n] = c0 + 1; }
            }
            summary.AppendLine(string.Format("{0}: samples with a map-piece surface within 3 m above: {1}/{2}; pieces: {3}", plan, covered, samples.Count, string.Join(", ", above.OrderByDescending(k => k.Value).Take(8).Select(k => k.Key + "=" + k.Value).ToArray())));
            // pieces near the surface (within 1 m of it, any side), horizontal footprint
            var near = new Dictionary<string, int>();
            foreach (var s in samples)
            {
                int tri; float h = Cast(new Vector3(s.X, s.Y - 1f, s.Z), new Vector3(0, 1, 0), 2f, out tri);
                if (tri >= 0) { string n = PieceNames[TriPiece[tri]]; int c0; near.TryGetValue(n, out c0); near[n] = c0 + 1; }
            }
            summary.AppendLine(string.Format("{0}: pieces cut by the vertical +-1 m band around the surface (sample counts): {1}", plan, string.Join(", ", near.OrderByDescending(k => k.Value).Take(8).Select(k => k.Key + "=" + k.Value).ToArray())));

            // candidates
            var cands = new List<Cand>();
            Func<float, float, float> hdist = (x, z) => (float)Math.Sqrt(Math.Pow(Math.Max(Math.Max(lmnx - x, x - lmxx), 0f), 2) + Math.Pow(Math.Max(Math.Max(lmnz - z, z - lmxz), 0f), 2));
            var pts = new List<KeyValuePair<string, Vector3>>(); // src, ground point (y = floor)
            foreach (var pc in partCands)
            {
                if (hdist(pc.Value.X, pc.Value.Z) > 40f) continue;
                int tri; float dn = Cast(new Vector3(pc.Value.X, pc.Value.Y + 1.5f, pc.Value.Z), new Vector3(0, -1, 0), 20f, out tri);
                float fy = tri >= 0 ? pc.Value.Y + 1.5f - dn : pc.Value.Y;
                pts.Add(new KeyValuePair<string, Vector3>(pc.Key + (tri >= 0 ? "" : "(nofloor)"), new Vector3(pc.Value.X, fy, pc.Value.Z)));
            }
            for (float x = (float)Math.Floor((lmnx - 40f) / 4f) * 4f; x <= lmxx + 40f; x += 4f) for (float z = (float)Math.Floor((lmnz - 40f) / 4f) * 4f; z <= lmxz + 40f; z += 4f)
            {
                if (hdist(x, z) > 40f) continue;
                foreach (float fy in Floors(x, z, lavaY - 6f, lavaY + 25f)) pts.Add(new KeyValuePair<string, Vector3>("grid", new Vector3(x, fy, z)));
            }
            summary.AppendLine(string.Format("{0}: {1} candidate ground points ({2} from MSB parts/regions within 40 m)", plan, pts.Count, partCands.Count(pc => hdist(pc.Value.X, pc.Value.Z) <= 40f)));
            foreach (var pt in pts)
            {
                var g = pt.Value;
                // inside the lava footprint (nearest sample under 2 m horizontally) and within 4 m of its height: on/in the lava
                float edge = 1e9f; foreach (var s in samples) { float dx = s.X - g.X, dz = s.Z - g.Z; edge = Math.Min(edge, (float)Math.Sqrt(dx * dx + dz * dz)); }
                if (edge < 2.5f && Math.Abs(g.Y - lavaY) < 4f) continue;
                var eye = new Vector3(g.X, g.Y + 1.6f, g.Z); int vis = 0; var blk = new Dictionary<int, int>(); float sx = 0, sz = 0;
                foreach (var s in samples)
                {
                    var tgt = new Vector3(s.X, s.Y + 0.1f, s.Z); var d = tgt - eye; float len = d.Length(); d /= len; int tri;
                    float h = Cast(eye, d, len - 0.05f, out tri);
                    if (tri < 0) { vis++; sx += s.X; sz += s.Z; } else { int pi = TriPiece[tri]; int c0; blk.TryGetValue(pi, out c0); blk[pi] = c0 + 1; }
                }
                var cd = new Cand(); cd.Src = pt.Key; cd.X = g.X; cd.Y = eye.Y; cd.Z = g.Z; cd.Vis = (float)vis / samples.Count; cd.Visible = vis; cd.Edge = edge;
                cd.Yaw = (float)((Math.Atan2(centre.X - g.X, centre.Z - g.Z) * 180 / Math.PI + 360) % 360);
                cd.YawVis = vis > 0 ? (float)((Math.Atan2(sx / vis - g.X, sz / vis - g.Z) * 180 / Math.PI + 360) % 360) : float.NaN;
                cd.Block = blk; cands.Add(cd);
                cd.F3d0 = g.Y; // floor y stored here; eye y = Y
            }
            // nearest part, fires
            Func<Cand, string> rowOf = null;
            Func<Cand, string> blockerOf = c => c.Block.Count == 0 ? "-" : PieceNames[c.Block.OrderByDescending(k => k.Value).First().Key] + "=" + c.Block.OrderByDescending(k => k.Value).First().Value;
            rowOf = c =>
            {
                string nn = "-"; float nd = 1e9f;
                foreach (var q in named) { float dx = q.Value.X - c.X, dy = q.Value.Y - c.F3d0, dz = q.Value.Z - c.Z; float dd = (float)Math.Sqrt(dx * dx + dy * dy + dz * dz); if (dd < nd) { nd = dd; nn = q.Key; } }
                var fs = new List<string>();
                foreach (var f in fires) { float dx = f.Value.X - c.X, dy = f.Value.Y - c.F3d0, dz = f.Value.Z - c.Z; fs.Add(((float)Math.Sqrt(dx * dx + dy * dy + dz * dz)).ToString("F1") + "\t" + ((float)Math.Sqrt(dx * dx + dz * dz)).ToString("F1")); }
                return string.Format("{0}\t{1:F2}\t{2:F2}\t{3:F2}\t{4:F2}\t{5:F3}\t{6:F1}\t{7:F0}\t{8}\t{9}\t{10}\t{11}\t{12}",
                    c.Src, c.X, c.F3d0 + 1.6f - 1.6f, c.Z, c.F3d0, c.Vis, c.Edge, c.Yaw, float.IsNaN(c.YawVis) ? "-" : c.YawVis.ToString("F0"), nn, nd.ToString("F1"), blockerOf(c), string.Join("\t", fs.ToArray()));
            };
            // rows: src x y z floor visible edge yaw yawvis near neard blocker fires
            Func<Cand, string> fmt = c =>
            {
                string r = rowOf(c); var a = r.Split('\t');
                // a: 0 src,1 x,2 y(floor),3 z,4 floor,5 vis,6 edge,7 yaw,8 yawvis,9 near,10 neard,11 blocker,12.. fires
                return a[0] + "\t" + a[1] + "\t" + a[4] + "\t" + a[3] + "\t" + a[4] + "\t" + (c.Y).ToString("F2") + "\t" + a[5] + "\t" + a[6] + "\t" + a[7] + "\t" + a[8] + "\t" + a[9] + "\t" + a[10] + "\t" + a[11] + "\t" + string.Join("\t", a.Skip(12).ToArray());
            };
            var ranked = cands.Where(c => c.Vis > 0).OrderByDescending(c => c.Vis).ThenBy(c => c.Edge).ToList();
            int nAll = 0; foreach (var c in ranked) { nAll++; allRows.Add(plan + "\t" + nAll + "\t" + fmt(c)); }
            var chosen = new List<Cand>();
            foreach (var c in ranked)
            {
                bool close = false; foreach (var q in chosen) if (Math.Abs(q.X - c.X) < 5f && Math.Abs(q.Z - c.Z) < 5f && Math.Abs(q.F3d0 - c.F3d0) < 3f) { close = true; break; }
                if (!close) chosen.Add(c); if (chosen.Count == 15) break;
            }
            int rk = 0; foreach (var c in chosen) { rk++; topRows.Add(plan + "\t" + rk + "\t" + fmt(c)); }
            summary.AppendLine(string.Format("{0}: candidates with any lava visible {1}/{2}; best visible share {3:F2}; with share>=0.5: {4}; share>=0.9: {5}", plan, ranked.Count, cands.Count, ranked.Count > 0 ? ranked[0].Vis : 0, ranked.Count(c => c.Vis >= 0.5f), ranked.Count(c => c.Vis >= 0.9f)));
        }
        File.WriteAllLines(Path.Combine(outDir, "lava-views-top15.tsv"), topRows.ToArray(), new UTF8Encoding(false));
        File.WriteAllLines(Path.Combine(outDir, "lava-views-all.tsv"), allRows.ToArray(), new UTF8Encoding(false));
        var fl = new List<string>(); fl.Add("fire_entity\tx\ty\tz"); foreach (var f in fires) fl.Add(f.Key + "\t" + f.Value.X.ToString("F2") + "\t" + f.Value.Y.ToString("F2") + "\t" + f.Value.Z.ToString("F2"));
        File.WriteAllLines(Path.Combine(outDir, "m38-fires.tsv"), fl.ToArray(), new UTF8Encoding(false));
        File.WriteAllText(logPath, summary.ToString() + "\n" + Log.ToString());
        Console.WriteLine(summary.ToString()); Console.WriteLine(Log.ToString());
    }
}
