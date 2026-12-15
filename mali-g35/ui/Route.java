package dev.swapcache;
import java.io.*;
import java.nio.*;
import java.util.*;
final class Route {
 static final long[][] pairs={
    {0xec7d20cf378a3f42L,0xf9f4470a354f02eeL},
    {0xf4e8b877f70ea62fL,0x8ff95d2dfe5911dbL},
    {0xd14e32c25680db7bL,0xe64ff2788b442476L},
    {0x007cb92faff90780L,0x612cd4b36022fe71L},
    {0x007cb92faff90780L,0xe14ad266fd11bb74L},
    {0xe536c0eb99c0ea70L,0xd5915c78735eb60eL},
    {0xfeeb8703b8395530L,0x3b3892d2da340fd0L},
    {0xdf7b900597bc7087L,0x13d0c16f8f49b754L},
    {0x8f745c086d5dc5e5L,0xdc1f673fbaf8cbeaL},
    {0x9eb28c3d07ce9f7eL,0xd88d51f99d8d3b07L},
    {0x6aac453ad523c273L,0xab8afbd8fcd63640L},
    {0x27d946c5a63213a1L,0xb3f30b697b6e396dL},
    {0xbcd4c19a5fc29206L,0x22d992487d033654L},
    {0xd14e32c25680db7bL,0xc6313103f575b2aaL},
    {0xee527a00fdac0d01L,0x0a3cbf34da2ee6aaL},
    {0x09cfeb7835c034d7L,0x754d01410308b96fL},
    {0xbcd4c19a5fc29206L,0xfd693195d8e03751L},
    {0x70d03d4142efc05aL,0xc99c6c1503efba2cL},
    {0x1638e482d816cab8L,0x66362c8b843083efL},
    {0x391f35e6a27a3f35L,0xb28cb32fc48ef9b0L},
    {0x00a7dda7c5ca4295L,0x1bbdd20999f5645cL},
    {0x1557a6ddaf1a7773L,0xf79d48fb4847adf1L},
    {0x1557a6ddaf1a7773L,0xd0f59d57333f4bceL},
    {0xdf5ce7cff1bfcca1L,0xd6904c641bac6110L} };
 static long fnv(ByteBuffer b,int p,int n,long h){
   while(n>=8){h=(h^b.getLong(p))*0x9E3779B97F4A7C15L;h^=h>>>29;p+=8;n-=8;}
   while(n-->0)h=(h^(b.get(p++)&255L))*1099511628211L;
   return h^(h>>>32);
 }
 static String rank(File root,String id)throws IOException{
   if(!id.equals("0400486024DEC000"))throw new IOException("Rota disponível apenas para Kokiri.");
   File f=Portable.base(root,id),hot=new File(f+".g18");
   if(!f.isFile())throw new IOException("Jogue e saia normalmente para registrar as chaves.");
   byte[] k=Portable.file(f,Portable.MAX);
   Portable.validate(k,k.length);
   ByteBuffer b=ByteBuffer.wrap(k).order(ByteOrder.LITTLE_ENDIAN);
   byte[] h=hot.exists()?Portable.file(hot,512):new byte[0];Portable.require(h.length%8==0);
   ByteBuffer old=ByteBuffer.wrap(h).order(ByteOrder.LITTLE_ENDIAN);
   LinkedHashSet<Long> prior=new LinkedHashSet<>(),ranked=new LinkedHashSet<>();
   while(old.hasRemaining())prior.add(old.getLong());
   for(long[] pair:pairs){
     Long pick=null;
     for(int p=24;p<k.length;){
       int n=b.getInt(p+4);
       if(k[p]==0 && b.getLong(p+8)==pair[0] && b.getLong(p+16)==pair[1]){
         long v=fnv(b,p+48,n,fnv(b,p,48,1469598103934665603L));
         if(prior.contains(v)){pick=v;break;}
         pick=v;
       }
       p+=48+((n+7)&~7);
     }
     if(pick!=null)ranked.add(pick);
   }
   int hits=ranked.size();
   if(hits==0)return "Nenhuma combinação encontrada. Histórico preservado.";
   ranked.addAll(prior);ByteBuffer out=ByteBuffer.allocate(512).order(ByteOrder.LITTLE_ENDIAN);
   for(long v:ranked)if(out.hasRemaining())out.putLong(v);
   File bak=new File(hot+".before25");
   if(!bak.exists())write(bak,h,h.length);
   write(hot,out.array(),out.position());
   return hits+" de 24 pares priorizados. Abra o jogo com o perfil Kokiri.";
 }
 static void write(File file,byte[] bytes,int n)throws IOException{
   File tmp=File.createTempFile("map25",".tmp",file.getParentFile());
   try{
     try(FileOutputStream out=new FileOutputStream(tmp)){out.write(bytes,0,n);out.getFD().sync();}
     if(!tmp.renameTo(file))throw new IOException("Não foi possível salvar prioridades.");
   }finally{tmp.delete();}
 }
}
