using System;using System.IO;using SoulsFormats;
public static class Tex{ public static void Run(string file){
 var b=BND4.Read(DCX.Decompress(File.ReadAllBytes(file)));
 foreach(var bf in b.Files){ Console.WriteLine("  file "+bf.Name); if(!bf.Name.ToLower().EndsWith(".flver"))continue; var f=FLVER.Read(bf.Bytes);
  foreach(var m in f.Materials){Console.WriteLine("  mat "+m.Name+" "+m.MTD); foreach(var t in m.Textures)Console.WriteLine("     "+t.Type+" = "+t.Path);} } } }
