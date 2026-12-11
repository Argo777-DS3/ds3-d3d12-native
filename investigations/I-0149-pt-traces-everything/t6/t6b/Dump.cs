using System;using System.IO;using System.Linq;using System.Collections.Generic;using SoulsFormats;
public static class Dump{
 public static void Run(string bnd,string flverName,string matName){
  var b=BND4.Read(DCX.Decompress(File.ReadAllBytes(bnd)));
  foreach(var bf in b.Files){ if(!Path.GetFileName(bf.Name.Replace((char)92,'/')).Equals(flverName,StringComparison.OrdinalIgnoreCase))continue;
   var f=FLVER.Read(bf.Bytes);
   for(int mi=0;mi<f.Materials.Count;mi++){var m=f.Materials[mi]; if(matName!=null && m.Name!=matName)continue;
    Console.WriteLine("MAT["+mi+"] "+m.Name+" mtd="+m.MTD+" gxbytes="+(m.GXBytes==null?0:m.GXBytes.Length));
    if(m.GXBytes!=null){int at=0;var gx=m.GXBytes;while(at+12<=gx.Length){uint tag=BitConverter.ToUInt32(gx,at);int len=BitConverter.ToInt32(gx,at+8);string id=tag==0x7FFFFFFF?"END":System.Text.Encoding.ASCII.GetString(gx,at,4);
      string words="";for(int o=12;o+4<=len&&o<12+24&&at+o+4<=gx.Length;o+=4)words+=BitConverter.ToSingle(gx,at+o).ToString("G6")+"/"+BitConverter.ToUInt32(gx,at+o).ToString("X")+" ";
      Console.WriteLine("  GX "+id+" len="+len+" ver="+BitConverter.ToInt32(gx,at+4)+" "+words); if(tag==0x7FFFFFFF||len<12)break;at+=len;}}
    for(int me=0;me<f.Meshes.Count;me++){var mesh=f.Meshes[me]; if(mesh.MaterialIndex!=mi)continue;
     for(int g=0;g<mesh.VertexGroups.Count;g++){var vg=mesh.VertexGroups[g];
      Console.WriteLine("  mesh"+me+" vg"+g+" verts="+vg.Vertices.Count+" layoutIdx="+vg.VertexStructLayoutIndex);
      var lay=f.VertexStructLayouts[vg.VertexStructLayoutIndex];
      var cols=new List<int>();
      foreach(var mem in lay){Console.WriteLine("    member "+mem.Semantic+" idx="+mem.Index+" valuetype="+mem.ValueType+" off="+mem.StructOffset); if(mem.Semantic.ToString()=="VertexColor")cols.Add(mem.Index);}
      for(int k=0;k<cols.Count&&k<(vg.Vertices.Count>0?vg.Vertices[0].Colors.Count:0);k++){
        float mn=9,mx=-1,sum=0;int pc=0;foreach(var v in vg.Vertices){float gg=v.Colors[k].G/255f;if(gg<mn)mn=gg;if(gg>mx)mx=gg;sum+=gg;if(gg>0.01f)pc++;}
        float rmx=0,bmx=0,amx=0;foreach(var v in vg.Vertices){rmx=Math.Max(rmx,v.Colors[k].R/255f);bmx=Math.Max(bmx,v.Colors[k].B/255f);amx=Math.Max(amx,v.Colors[k].A/255f);}
        Console.WriteLine("    colour#"+k+" (FLVER index "+cols[k]+") G min/max/mean="+mn+"/"+mx+"/"+(sum/vg.Vertices.Count)+" >0.01 share="+((float)pc/vg.Vertices.Count)+" Rmax="+rmx+" Bmax="+bmx+" Amax="+amx);}
     }}}}}
}
