using System;using System.IO;using SoulsFormats;
public static class Order{
 public static void Run(string bnd,string flverName){
  var b=BND4.Read(DCX.Decompress(File.ReadAllBytes(bnd)));
  foreach(var bf in b.Files){ if(!Path.GetFileName(bf.Name.Replace((char)92,'/')).Equals(flverName,StringComparison.OrdinalIgnoreCase))continue;
   var f=FLVER.Read(bf.Bytes);var raw=bf.Bytes;if(raw[0]==0x44&&raw[1]==0x43)raw=DCX.Decompress(raw);Console.WriteLine("raw head "+raw[0]+","+raw[1]+" len "+raw.Length);
   foreach(var mm in f.Meshes){var vg=mm.VertexGroups[0]; if(mm.MaterialIndex!=3)continue;
    int a=0,b2=0;for(int i=0;i+4<raw.Length;i+=4){if(raw[i]==255&&raw[i+1]==0&&raw[i+2]==255&&raw[i+3]==255)a++; if(raw[i]==255&&raw[i+1]==255&&raw[i+2]==0&&raw[i+3]==255)b2++;}
    int na=0;foreach(var v in vg.Vertices){var c=v.Colors[0];if(c.R==255&&c.G==0&&c.B==255&&c.A==255)na++;}
    Console.WriteLine("pattern FF 00 FF FF count="+a+"  pattern FF FF 00 FF count="+b2+"  vertices read as (255,0,255,255) in mat3: "+na);
    break;}
  }}
}
