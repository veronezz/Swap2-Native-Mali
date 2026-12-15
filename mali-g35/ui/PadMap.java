package dev.swapcache;
import java.io.*;
import java.util.*;
final class PadMap {
 static final int[] KEY={96,97,99,100,102,103,104,105,106,107,108,109,19,20,21,22};
 static final String[] NAME={"A","B","X","Y","L","R","ZL","ZR","L3","R3","+","−","↑","↓","←","→"};
 static final String[] PAD={"A / inferior","B / direita","X / esquerda","Y / superior","L1","R1","L2","R2","L3","R3","Start","Select","↑","↓","←","→"};
 boolean labels;
 final int[] source=new int[16];
 PadMap(){reset(false);}
 int nativeIndex(int i){return !labels && i<4?i^1:i;}
 void reset(boolean v){labels=v;for(int i=0;i<16;i++)source[i]=nativeIndex(i);}
 static int index(int key){for(int i=0;i<16;i++)if(KEY[i]==key)return i;return -1;}
 int target(int i){for(int j=0;j<16;j++)if(source[j]==i)return j;throw new IllegalStateException();}
 void bind(int action,int i){int old=target(i);source[old]=source[action];source[action]=i;}
 int code(int i){return KEY[nativeIndex(target(i))];}
 boolean changed(int i){return code(i)!=KEY[i];}
 static PadMap read(File dir){
   PadMap m=new PadMap();
   try(DataInputStream in=new DataInputStream(new FileInputStream(new File(dir,"pad25.bin")))){
     if(in.readInt()!=0x53503235)return m;
     m.labels=in.readBoolean();int bits=0;
     for(int i=0;i<16;i++){int v=in.readUnsignedByte();if(v>=16||(bits&(1<<v))!=0)return new PadMap();bits|=1<<v;m.source[i]=v;}
   }catch(IOException e){return new PadMap();}
   return m;
 }
 void save(File dir)throws IOException{
   File tmp=File.createTempFile("pad25",".tmp",dir);
   try{
     try(DataOutputStream out=new DataOutputStream(new FileOutputStream(tmp))){
       out.writeInt(0x53503235);out.writeBoolean(labels);for(int i:source)out.writeByte(i);
     }
     if(!tmp.renameTo(new File(dir,"pad25.bin")))throw new IOException("Gravação recusada");
   }finally{tmp.delete();}
 }
 static boolean controller(int s){return (s&0x401)==0x401||(s&0x1000010)==0x1000010||(s&0x201)==0x201;}
 static int bits(float l,float r,float x,float y,int prev){
   float[] value={l,r,-y,y,-x,x}; int out=0;
   for(int j=0;j<6;j++){int bit=1<<(j<2?6+j:10+j);if(value[j]>((prev&bit)==0?0.55f:0.35f))out|=bit;}
   return out;
 }
}
