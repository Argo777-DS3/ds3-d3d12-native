using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using SoulsFormats;

public static class Census
{
    public static ConcurrentBag<string> Rows = new ConcurrentBag<string>();
    public static ConcurrentBag<string> Fails = new ConcurrentBag<string>();
    public static int Flvers, Materials, Files;
    static Dictionary<string, MTD> byRel = new Dictionary<string, MTD>();
    static Dictionary<string, MTD> byBase = new Dictionary<string, MTD>();
    static string F(float v) { return v.ToString("0.####", CultureInfo.InvariantCulture); }
    static string Val(object o)
    {
        if (o == null) return "";
        if (o is Array) { var l = new List<string>(); foreach (var e in (Array)o) l.Add(Val(e)); return string.Join(",", l); }
        if (o is float) return F((float)o);
        return Convert.ToString(o, CultureInfo.InvariantCulture);
    }
    static string Norm(string p) { return p.Replace('\\', '/').ToLowerInvariant(); }
    public static int LoadMtd(string path)
    {
        var bnd = BND4.Read(DCX.Decompress(File.ReadAllBytes(path)));
        int n = 0;
        foreach (var f in bnd.Files)
        {
            try
            {
                var m = MTD.Read(f.Bytes); var p = Norm(f.Name);
                int i = p.IndexOf("/mtd/"); string rel = i >= 0 ? p.Substring(i + 5) : p;
                byRel[rel] = m; byBase[Path.GetFileName(p)] = m; n++;
            }
            catch (Exception e) { Fails.Add("MTD " + f.Name + " " + e.Message); }
        }
        return n;
    }
    static MTD FindMtd(string path)
    {
        var p = Norm(path); int i = p.IndexOf("/mtd/"); string rel = i >= 0 ? p.Substring(i + 5) : p;
        MTD m; if (byRel.TryGetValue(rel, out m)) return m;
        if (byBase.TryGetValue(Path.GetFileName(p), out m)) return m; return null;
    }
    class Stat { public int n; public double sum; public float min = 9, max = -9; public int pos; }
    static void ParseGx(byte[] gx, out string gx05, out string gx15, out string ids)
    {
        gx05 = ""; gx15 = ""; var il = new List<string>();
        if (gx != null)
        {
            int at = 0;
            for (int c = 0; c < 65536 && at + 12 <= gx.Length; c++)
            {
                uint key = BitConverter.ToUInt32(gx, at); int len = BitConverter.ToInt32(gx, at + 8);
                if (key == 0x7FFFFFFF || len < 12 || len > gx.Length - at) break;
                string id = Encoding.ASCII.GetString(gx, at, 4); il.Add(id);
                if (id == "GX05" && len >= 16) gx05 = F(BitConverter.ToSingle(gx, at + 12));
                if (id == "GX15" && len >= 24) gx15 = F(BitConverter.ToSingle(gx, at + 12)) + "," + F(BitConverter.ToSingle(gx, at + 16)) + "," + F(BitConverter.ToSingle(gx, at + 20));
                at += len;
            }
        }
        ids = string.Join(" ", il);
    }
    public static void Do(string root, string kind, string file)
    {
        string rel = file.Substring(root.Length).TrimStart('\\', '/').Replace('\\', '/');
        string cont = Path.GetFileName(file); string area = kind == "map" ? Path.GetFileName(Path.GetDirectoryName(file)) : "";
        System.Threading.Interlocked.Increment(ref Files);
        try
        {
            var bnd = BND4.Read(DCX.Decompress(File.ReadAllBytes(file)));
            foreach (var bf in bnd.Files)
            {
                if (!bf.Name.EndsWith(".flver", StringComparison.OrdinalIgnoreCase)) continue;
                try { One(kind, rel, cont, area, Path.GetFileName(bf.Name.Replace('\\', '/')), FLVER.Read(bf.Bytes)); }
                catch (Exception e) { Fails.Add(rel + "!" + bf.Name + " " + e.Message.Replace('\n', ' ')); }
            }
        }
        catch (Exception e) { Fails.Add(rel + " " + e.Message.Replace('\n', ' ')); }
    }
    static void One(string kind, string rel, string cont, string area, string fname, FLVER f)
    {
        System.Threading.Interlocked.Increment(ref Flvers);
        // per material accumulators
        int nm = f.Materials.Count;
        var verts = new int[nm]; var meshes = new int[nm];
        var st = new Stat[nm, 2, 1]; // [mat, colour sem idx 0/1]
        for (int i = 0; i < nm; i++) for (int s = 0; s < 2; s++) st[i, s, 0] = new Stat();
        foreach (var mesh in f.Meshes)
        {
            int mi = mesh.MaterialIndex; if (mi < 0 || mi >= nm) continue;
            meshes[mi]++;
            bool first = true;
            foreach (var vg in mesh.VertexGroups)
            {
                if (first) { verts[mi] += vg.Vertices.Count; first = false; }
                var sem = new List<int>();
                if (vg.VertexStructLayoutIndex >= 0 && vg.VertexStructLayoutIndex < f.VertexStructLayouts.Count)
                    foreach (var mem in f.VertexStructLayouts[vg.VertexStructLayoutIndex])
                        if (mem.Semantic.ToString() == "VertexColor") sem.Add(mem.Index);
                if (sem.Count == 0) continue;
                foreach (var v in vg.Vertices)
                    for (int k = 0; k < sem.Count && k < v.Colors.Count; k++)
                    {
                        int si = sem[k]; if (si < 0 || si > 1) continue;
                        float g = v.Colors[k].G / 255f; var s = st[mi, si, 0];
                        s.n++; s.sum += g; if (g < s.min) s.min = g; if (g > s.max) s.max = g; if (g > 0.01f) s.pos++;
                    }
            }
        }
        for (int i = 0; i < nm; i++)
        {
            var m = f.Materials[i]; System.Threading.Interlocked.Increment(ref Materials);
            string gx05, gx15, ids; ParseGx(m.GXBytes, out gx05, out gx15, out ids);
            var mtd = FindMtd(m.MTD ?? "");
            string spx = mtd != null ? mtd.ShaderPath : ""; string w = "", sst = "", sca = "";
            if (mtd != null)
                foreach (var p in mtd.Params)
                {
                    if (p.Name == "g_SSSWidth") w = Val(p.Value);
                    else if (p.Name == "g_SSSStrength") sst = Val(p.Value);
                    else if (p.Name == "g_SSSStrength_UseCAParam") sca = Val(p.Value);
                }
            var sb = new StringBuilder();
            sb.Append(kind).Append('\t').Append(area).Append('\t').Append(rel).Append('\t').Append(cont).Append('\t').Append(fname).Append('\t')
              .Append(i).Append('\t').Append(m.Name).Append('\t').Append(m.MTD == null ? "" : Path.GetFileName(m.MTD.Replace('\\', '/'))).Append('\t')
              .Append(Path.GetFileName((spx ?? "").Replace('\\', '/'))).Append('\t').Append(gx05).Append('\t').Append(gx15).Append('\t')
              .Append(w).Append('\t').Append(sst).Append('\t').Append(sca).Append('\t').Append(ids).Append('\t').Append(meshes[i]).Append('\t').Append(verts[i]);
            for (int s = 0; s < 2; s++)
            {
                var a = st[i, s, 0];
                if (a.n == 0) sb.Append("\t\t\t\t");
                else sb.Append('\t').Append(F(a.min)).Append('\t').Append(F(a.max)).Append('\t').Append(F((float)(a.sum / a.n))).Append('\t').Append(F((float)a.pos / a.n));
            }
            Rows.Add(sb.ToString());
        }
    }
    public static void Run(string root, string mtdPath, string outPath)
    {
        Console.WriteLine("mtds " + LoadMtd(mtdPath));
        var jobs = new List<Tuple<string, string>>();
        foreach (var f in Directory.EnumerateFiles(Path.Combine(root, "chr"), "*.chrbnd.dcx")) jobs.Add(Tuple.Create("chr", f));
        foreach (var f in Directory.EnumerateFiles(Path.Combine(root, "parts"), "*.partsbnd.dcx")) jobs.Add(Tuple.Create("parts", f));
        foreach (var d in Directory.EnumerateDirectories(Path.Combine(root, "map"), "m??_??_??_??"))
            foreach (var f in Directory.EnumerateFiles(d, "*.mapbnd.dcx")) jobs.Add(Tuple.Create("map", f));
        Console.WriteLine("jobs " + jobs.Count);
        Parallel.ForEach(jobs, new ParallelOptions { MaxDegreeOfParallelism = 6 }, j => Do(root, j.Item1, j.Item2));
        var hdr = "kind\tarea\tcontainer_path\tcontainer\tflver\tmat_idx\tmat_name\tmtd\tshader_spx\tgx05\tgx15\tsss_width\tsss_strength\tsss_use_ca\tgx_ids\tmeshes\tverts\tc0_gmin\tc0_gmax\tc0_gmean\tc0_gshare\tc1_gmin\tc1_gmax\tc1_gmean\tc1_gshare";
        var rows = Rows.ToList(); rows.Sort(StringComparer.Ordinal);
        File.WriteAllLines(outPath, new[] { hdr }.Concat(rows));
        File.WriteAllLines(outPath + ".fails.txt", Fails.ToArray());
        Console.WriteLine("files " + Files + " flvers " + Flvers + " materials " + Materials + " rows " + rows.Count + " fails " + Fails.Count);
    }
}
