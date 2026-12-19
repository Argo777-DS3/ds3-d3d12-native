// The indoor test of tools/Find-IndoorPoints.ps1 (D-0340): the map pieces of an MSB (their FLVERs' LOD0 faces, placed by the
// MSB's scale, rotation in degrees X then Z then Y, and position) cast against from a point: floor, ceiling, walls and sky share.
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Numerics;
using SoulsFormats;

public static class Indoor
{
    public static List<float[]> Tris = new List<float[]>(); // 9 floats each, world space
    public static Dictionary<string, List<Vector3[]>> ModelCache = new Dictionary<string, List<Vector3[]>>();
    public static string Log = "";

    static List<Vector3[]> LoadModel(string mapDir, string area, string model)
    {
        List<Vector3[]> res;
        if (ModelCache.TryGetValue(model, out res)) return res;
        res = new List<Vector3[]>();
        // model "m000100" -> <area>_000100.mapbnd.dcx
        string file = Path.Combine(mapDir, area + "_" + model.Substring(1) + ".mapbnd.dcx");
        if (!File.Exists(file)) { Log += "missing " + file + "\n"; ModelCache[model] = res; return res; }
        var bnd = BND4.Read(DCX.Decompress(File.ReadAllBytes(file)));
        foreach (var f in bnd.Files)
        {
            if (!f.Name.EndsWith(".flver", StringComparison.OrdinalIgnoreCase)) continue;
            var flv = FLVER.Read(f.Bytes);
            foreach (var mesh in flv.Meshes)
            {
                var verts = new List<Vector3>();
                if (mesh.VertexGroups.Count > 1) Log += "mesh with " + mesh.VertexGroups.Count + " vertex groups in " + model + "\n";
                // the groups are concatenated: right while group 0 holds the positions (the Archives' pieces checked in game)
                foreach (var vg in mesh.VertexGroups) foreach (var v in vg.Vertices) verts.Add(v.Position);
                foreach (var fs in mesh.FaceSets)
                {
                    uint flags = (uint)fs.Flags;
                    if ((flags & 0x03000000u) != 0 || (flags & 0x80000000u) != 0) continue; // LOD1/2, motion blur
                    var idx = fs.Vertices.Select(x => (long)x).ToArray(); // uint indices: 0xFFFF (16-bit) or 0xFFFFFFFF restarts a strip
                    long restart = fs.IndexSize == 16 ? 0xFFFFL : 0xFFFFFFFFL;
                    if (fs.TriangleStrip)
                    {
                        bool flip = false;
                        for (int i = 0; i + 2 < idx.Length; i++)
                        {
                            long a = idx[i], b = idx[i + 1], c = idx[i + 2];
                            if (a == restart || b == restart || c == restart) { flip = false; continue; }
                            if (a != b && b != c && a != c && a < verts.Count && b < verts.Count && c < verts.Count)
                                res.Add(flip ? new[] { verts[(int)a], verts[(int)c], verts[(int)b] } : new[] { verts[(int)a], verts[(int)b], verts[(int)c] });
                            flip = !flip;
                        }
                    }
                    else
                    {
                        for (int i = 0; i + 2 < idx.Length; i += 3)
                        {
                            long a = idx[i], b = idx[i + 1], c = idx[i + 2];
                            if (a < verts.Count && b < verts.Count && c < verts.Count) res.Add(new[] { verts[(int)a], verts[(int)b], verts[(int)c] });
                        }
                    }
                }
            }
        }
        ModelCache[model] = res;
        return res;
    }

    public static int Build(string msbPath, string mapDir, string area)
    {
        Tris.Clear(); ModelCache.Clear(); Log = ""; Skipped = 0;
        var msb = MSB3.Read(DCX.Decompress(File.ReadAllBytes(msbPath)));
        foreach (var p in msb.Parts.MapPieces)
        {
            var tris = LoadModel(mapDir, area, p.ModelName);
            const float d2r = (float)(Math.PI / 180.0);
            var m = Matrix4x4.CreateScale(p.Scale) * Matrix4x4.CreateRotationX(p.Rotation.X * d2r) * Matrix4x4.CreateRotationZ(p.Rotation.Z * d2r)
                  * Matrix4x4.CreateRotationY(p.Rotation.Y * d2r) * Matrix4x4.CreateTranslation(p.Position);
            foreach (var t in tris)
            {
                var a = Vector3.Transform(t[0], m); var b = Vector3.Transform(t[1], m); var c = Vector3.Transform(t[2], m);
                Tris.Add(new[] { a.X, a.Y, a.Z, b.X, b.Y, b.Z, c.X, c.Y, c.Z });
            }
        }
        return Tris.Count;
    }

    public static int Skipped;
    static Dictionary<long, List<int>> Grid;
    const float Cell = 2f;
    static long Key(int cx, int cz) { return ((long)cx << 32) ^ (uint)cz; }
    public static void BuildGrid()
    {
        Grid = new Dictionary<long, List<int>>();
        for (int i = 0; i < Tris.Count; i++)
        {
            var t = Tris[i];
            float x0 = Math.Min(t[0], Math.Min(t[3], t[6])), x1 = Math.Max(t[0], Math.Max(t[3], t[6]));
            float z0 = Math.Min(t[2], Math.Min(t[5], t[8])), z1 = Math.Max(t[2], Math.Max(t[5], t[8]));
            int cx0 = (int)Math.Floor(x0 / Cell), cx1 = (int)Math.Floor(x1 / Cell), cz0 = (int)Math.Floor(z0 / Cell), cz1 = (int)Math.Floor(z1 / Cell);
            // a triangle whose horizontal bounding box spans over 4000 cells of 2 m (about 16,000 m2: sky and sea planes, but also a
            // long thin diagonal one) is left out, logged
            if ((long)(cx1 - cx0 + 1) * (cz1 - cz0 + 1) > 4000) { Skipped++; if (Skipped <= 20) Log += string.Format("left out: x {0:F0}..{1:F0} z {2:F0}..{3:F0}\n", x0, x1, z0, z1); continue; }
            for (int cx = cx0; cx <= cx1; cx++) for (int cz = cz0; cz <= cz1; cz++)
            { List<int> l; long k = Key(cx, cz); if (!Grid.TryGetValue(k, out l)) { l = new List<int>(); Grid[k] = l; } l.Add(i); }
        }
    }

    // Möller-Trumbore, both faces; returns distance or +inf.
    static float Hit(Vector3 o, Vector3 d, float[] t)
    {
        var v0 = new Vector3(t[0], t[1], t[2]); var e1 = new Vector3(t[3], t[4], t[5]) - v0; var e2 = new Vector3(t[6], t[7], t[8]) - v0;
        var p = Vector3.Cross(d, e2); float det = Vector3.Dot(e1, p);
        if (Math.Abs(det) < 1e-9f) return float.PositiveInfinity;
        float inv = 1f / det; var s = o - v0; float u = Vector3.Dot(s, p) * inv; if (u < 0 || u > 1) return float.PositiveInfinity;
        var q = Vector3.Cross(s, e1); float v = Vector3.Dot(d, q) * inv; if (v < 0 || u + v > 1) return float.PositiveInfinity;
        float dist = Vector3.Dot(e2, q) * inv; return dist > 1e-4f ? dist : float.PositiveInfinity;
    }

    // 2D DDA over the XZ grid; the nearest hit within max.
    public static float Cast(Vector3 o, Vector3 d, float max)
    {
        var seen = new HashSet<int>();
        float best = max;
        int cx = (int)Math.Floor(o.X / Cell), cz = (int)Math.Floor(o.Z / Cell);
        int sx = d.X > 0 ? 1 : -1, sz = d.Z > 0 ? 1 : -1;
        float tdx = Math.Abs(d.X) > 1e-6f ? Cell / Math.Abs(d.X) : float.PositiveInfinity;
        float tdz = Math.Abs(d.Z) > 1e-6f ? Cell / Math.Abs(d.Z) : float.PositiveInfinity;
        float tx = Math.Abs(d.X) > 1e-6f ? ((d.X > 0 ? (cx + 1) * Cell - o.X : o.X - cx * Cell) / Math.Abs(d.X)) : float.PositiveInfinity;
        float tz = Math.Abs(d.Z) > 1e-6f ? ((d.Z > 0 ? (cz + 1) * Cell - o.Z : o.Z - cz * Cell) / Math.Abs(d.Z)) : float.PositiveInfinity;
        for (int step = 0; step < 200; step++)
        {
            List<int> l;
            if (Grid.TryGetValue(Key(cx, cz), out l))
                foreach (int i in l) { if (!seen.Add(i)) continue; float h = Hit(o, d, Tris[i]); if (h < best) best = h; }
            float tnext = Math.Min(tx, tz);
            if (best <= tnext || tnext > max) break;
            if (tx < tz) { cx += sx; tx += tdx; } else { cz += sz; tz += tdz; }
        }
        return best;
    }

    // floor below (from y+1.5 down), ceiling: the distance up from 0.5 m above the floor, walls: of 24 horizontal rays at 1.6 m, those hitting within
    // 25 m, the nearest wall; sky: the share of 160 upper-hemisphere rays
    // (8 elevations 12..82 degrees, 20 azimuths) escaping 80 m. Map pieces only: objects, characters and collision are not in the scene.
    public static string Probe(float x, float y, float z)
    {
        var o = new Vector3(x, y + 1.5f, z);
        float down = Cast(o, new Vector3(0, -1, 0), 20);
        float floorY = down < 20 ? o.Y - down : float.NaN;
        float fy = float.IsNaN(floorY) ? y : floorY;
        float up = Cast(new Vector3(x, fy + 0.5f, z), new Vector3(0, 1, 0), 80);
        int walls = 0; var eye = new Vector3(x, fy + 1.6f, z); float minWall = 25;
        for (int i = 0; i < 24; i++) { double a = i * Math.PI * 2 / 24; var d = new Vector3((float)Math.Cos(a), 0, (float)Math.Sin(a));
            float h = Cast(eye, d, 25); if (h < 25) walls++; if (h < minWall) minWall = h; }
        int sky = 0, n = 0;
        for (int i = 0; i < 8; i++) for (int j = 0; j < 20; j++) { double el = (12 + i * 10) * Math.PI / 180, az = j * Math.PI / 10 + i * 0.17;
            var d = Vector3.Normalize(new Vector3((float)(Math.Cos(el) * Math.Cos(az)), (float)Math.Sin(el), (float)(Math.Cos(el) * Math.Sin(az))));
            n++; if (Cast(eye, d, 80) >= 80) sky++; }
        return string.Format("{0:F2}	{1:F2}	{2}	{3:F1}	{4:F2}", floorY, up, walls, minWall, (double)sky / n);
    }

    public static float Down(float x, float y, float z) { return Cast(new Vector3(x, y, z), new Vector3(0, -1, 0), 60); }
}
