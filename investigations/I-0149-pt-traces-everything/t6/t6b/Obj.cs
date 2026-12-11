using System;using System.IO;using System.Text;using System.Linq;using System.Collections.Generic;using SoulsFormats;
public static class Obj{
 public static void Run(string dir,string outp){
  var sb=new StringBuilder();
  foreach(var file in Directory.EnumerateFiles(dir,"*.objbnd.dcx")){
   try{var b=BND4.Read(DCX.Decompress(File.ReadAllBytes(file)));
    foreach(var bf in b.Files){ if(!bf.Name.ToLower().EndsWith(".flver"))continue;
     FLVER f; try{f=FLVER.Read(bf.Bytes);}catch{continue;}
     for(int mi=0;mi<f.Materials.Count;mi++){var m=f.Materials[mi];
      string gx05="";if(m.GXBytes!=null){int at=0;var gx=m.GXBytes;while(at+12<=gx.Length){uint tag=BitConverter.ToUInt32(gx,at);int len=BitConverter.ToInt32(gx,at+8);if(tag==0x7FFFFFFF||len<12)break;if(tag==0x35305847)gx05=BitConverter.ToSingle(gx,at+12).ToString("G6");at+=len;}}
      int nv=0;double gsum=0,gmax=-1,gmin=9;int ncol=0;string cols="";
      foreach(var mesh in f.Meshes){if(mesh.MaterialIndex!=mi)continue;
       foreach(var vg in mesh.VertexGroups){var lay=f.VertexStructLayouts[vg.VertexStructLayoutIndex];var ci=new List<int>();foreach(var mem in lay)if(mem.Semantic.ToString()=="VertexColor")ci.Add(mem.Index);
        cols=string.Join("+",ci);ncol=ci.Count; if(ci.Count==0)continue;
        foreach(var v in vg.Vertices){for(int k=0;k<ci.Count&&k<v.Colors.Count;k++){ if(ci[k]!=1)continue; double g=v.Colors[k].G/255.0;nv++;gsum+=g;if(g>gmax)gmax=g;if(g<gmin)gmin=g;}}}}
      sb.Append(Path.GetFileName(file)).Append('\t').Append(Path.GetFileName(bf.Name.Replace((char)92,'/'))).Append('\t').Append(mi).Append('\t').Append(m.Name).Append('\t').Append(Path.GetFileName((m.MTD??"").Replace((char)92,'/'))).Append('\t').Append(gx05).Append('\t').Append(cols).Append('\t').Append(nv).Append('\t').Append(nv>0?gmin.ToString("G4"):"").Append('\t').Append(nv>0?gmax.ToString("G4"):"").Append('\t').Append(nv>0?(gsum/nv).ToString("G4"):"").Append('\n');}
    }}catch(Exception e){sb.Append("FAIL\t"+file+"\t"+e.Message+"\n");}}
  File.WriteAllText(outp,sb.ToString());}
}
