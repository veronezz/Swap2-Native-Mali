package dev.swapcache;
import java.io.*;
import java.nio.*;
import java.nio.charset.StandardCharsets;
import java.security.*;
import java.util.Arrays;
public final class Portable {
 static final int MAX=8388608;
 static final byte[] MAGIC="SWAP2C24".getBytes(StandardCharsets.US_ASCII);
 static void require(boolean ok) throws IOException {if(!ok)throw new IOException("Arquivo incompatível ou incompleto.");}
 static byte[] read(InputStream in,int max)throws IOException{
   ByteArrayOutputStream out=new ByteArrayOutputStream();
   byte[] b=new byte[32768]; int n;
   while((n=in.read(b))!=-1){require(n>0 && n+out.size()<=max);out.write(b,0,n);}
   return out.toByteArray();
 }
 static byte[] file(File f,int max)throws IOException{
   try(InputStream in=new FileInputStream(f)){return read(in,max);}
 }
 static int validate(byte[] k,int len)throws IOException{
   require(len>=24 && len<=MAX && len<=k.length);
   ByteBuffer b=ByteBuffer.wrap(k).order(ByteOrder.LITTLE_ENDIAN);
   require(b.getLong()==0x003257504b56584eL && b.getInt()==992);
   int count=b.getInt(); require(count>0 && count<=16384 && b.getInt()==923826477);
   int p=24;
   for(int i=0;i<count;i++){
     require(p+48<=len);
     int kind=k[p]&255, n=b.getInt(p+4);
     require(kind<=2 && k[p+1]==0 && b.getLong(p+8)!=0 && n<=992 && (kind==1?n==0:n>=212));
     p+=48+((n+7)&~7);require(p<=len);
   }
   require(p==len);return count;
 }
 static File base(File root,String id)throws IOException{
   require(id.matches("[0-9A-F]{16}"));
   File dir=new File(root,id);
   require(dir.getCanonicalFile().getParentFile().equals(root.getCanonicalFile()));
   return new File(dir,"vk_pipelines.keys");
 }
 static byte[] pack(File root,String id)throws Exception{
   File f=base(root,id);
   if(!f.isFile())throw new IOException("Jogue e encerre normalmente antes de exportar.");
   byte[] k=file(f,MAX);validate(k,k.length);
   File h=new File(f+".g18");byte[] hot=h.exists()?file(h,512):new byte[0];require(hot.length%8==0);
   ByteBuffer b=ByteBuffer.allocate(24+k.length+512+32);
   b.put(MAGIC).put(id.getBytes(StandardCharsets.US_ASCII)).put(k).put(Arrays.copyOf(hot,512));
   MessageDigest md=MessageDigest.getInstance("SHA-256");md.update(b.array(),0,b.position());b.put(md.digest());
   return b.array();
 }
 static int install(File root,String id,byte[] a)throws Exception{
   require(a.length>=592 && a.length<=MAX+568 && Arrays.equals(MAGIC,Arrays.copyOf(a,8)));
   MessageDigest md=MessageDigest.getInstance("SHA-256");md.update(a,0,a.length-32);
   require(MessageDigest.isEqual(md.digest(),Arrays.copyOfRange(a,a.length-32,a.length)));
   if(!id.equals(new String(a,8,16,StandardCharsets.US_ASCII)))throw new IOException("O pacote é de outro jogo.");
   byte[] data=Arrays.copyOfRange(a,24,a.length-32);
   int count=validate(data,data.length-512);
   File dest=new File(base(root,id)+".shared24");
   File dir=dest.getParentFile();require(dir.isDirectory()||dir.mkdirs());
   File tmp=File.createTempFile("cache24",".tmp",dir);
   try{
     try(FileOutputStream out=new FileOutputStream(tmp)){out.write(data);out.getFD().sync();}
     if(!tmp.renameTo(dest))throw new IOException("Não foi possível salvar o pacote.");
   }finally{tmp.delete();}
   return count;
 }
}
