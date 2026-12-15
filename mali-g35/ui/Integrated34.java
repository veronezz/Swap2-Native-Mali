package dev.nxnative.android;
import android.app.*;
import android.content.*;
import android.view.*;
import android.widget.*;
import dev.swapcache.*;
import java.io.*;
import java.util.Locale;
public final class Integrated34 {
 public static LinearLayout page(Activity a,String title){
  LauncherTheme.apply(a);
  ScrollView scroll=new ScrollView(a);
  int p=Ui.dp(a,18);
  scroll.setPadding(p,3*p,p,3*p);
  LinearLayout l=Ui.card(a);scroll.addView(l);a.setContentView(scroll);
  Ui.add(l,Ui.section(a,title),0);return l;
 }
 public static Button action(LinearLayout l,String name,View.OnClickListener cb){
  Button b=Ui.button(l.getContext(),name,Ui.Kind.TONAL,cb);Ui.add(l,b,8);return b;
 }
 public static TextView note(LinearLayout l,String s){
  TextView t=Ui.body(l.getContext(),s);Ui.add(l,t,8);return t;
 }
 static LinearLayout group(LinearLayout l,String name){
  Context c=l.getContext();LinearLayout card=Ui.card(c);
  Ui.add(l,card,12);Ui.add(card,Ui.section(c,name),0);return card;
 }
 public static void paneControls(final MainActivity a,LinearLayout l){
  action(group(l,"Controle físico"),"Mapear botões de todos os jogos",new View.OnClickListener(){
   public void onClick(View v){a.startActivity(new Intent(a,PadActivity.class));}});
 }
 public static void controls(MainActivity a,Game g,LinearLayout l){paneControls(a,l);}
 public static void preparation(final MainActivity a,final Game g,LinearLayout l){
  action(group(l,"Cache de pipelines"),"Importar, exportar e priorizar rota",new View.OnClickListener(){
   public void onClick(View v){a.startActivity(new Intent(a,CacheActivity.class).putExtra("game34",g.titleId));}});
 }
 public static void graphics(MainActivity a,Game g,LinearLayout l){
  if(g.titleId==null||!g.titleId.matches("[a-fA-F0-9]{16}"))return;
  LinearLayout card=group(l,"Imagem e texturas");
  File root=a.getExternalFilesDir(null);
  if(root==null){note(card,"Armazenamento indisponível");return;}
  new Options(card,new File(new File(root,"temp"),g.titleId.toUpperCase(Locale.ROOT)));
 }
 static final class Options implements View.OnClickListener{
  final String[][] labels={{"Seguir perfil","Bilinear","FSR 1 leve","FSR 1 completo","Rede original"},{"Desligado","Leve","Forte"},{"Original","Laterais coloridas","Esticar tudo"},{"Perfil","Limite 1×","Limite 2×","Limite 4×"},{"Padrão","Priorizar 16 MiB"}};
  final String[] title={"Escala NDSR","Antisserrilhado","Tela","Anisotropia","Texturas repetidas"};
  final Button[] buttons=new Button[5];final TextView status;final File dir;
  int[] val=new int[5];
  Options(LinearLayout l,File d){
   dir=d;
   for(int i=0;i<5;i++)buttons[i]=action(l,"",this);
   status=note(l,"");
   try{
    for(int i=0;i<2;i++){
     File f=file(i);if(!f.isFile())continue;
     BufferedReader r=new BufferedReader(new FileReader(f));String s;
     try{s=r.readLine();}finally{r.close();}
     if(s==null||!s.matches(i==0?"G29 (1 [012]|[0234] 0)":"G34 [012] [0123] [01]"))continue;
     for(int j=0;j<2+i;j++)val[i*2+j]=s.charAt(4+2*j)-48;
    }
    draw("Toque para alternar. As mudanças valem na próxima abertura do jogo.");
   }catch(IOException e){draw("Erro de leitura. "+e.getMessage());}
  }
  File file(int i){return new File(dir,i==0?"graphics29.txt":"graphics34.txt");}
  void draw(String msg){
   for(int i=0;i<5;i++)buttons[i].setText(title[i]+"  ·  "+labels[i][val[i]]);
   status.setText(msg+"\nO AA usa bilinear. Esticar altera o HUD. As laterais coloridas preservam o centro e dependem da rotação da tela.");
  }
  public void onClick(View v){
   int i=0;while(i<5&&buttons[i]!=v)i++;if(i==5)return;
   int[] n=val.clone();n[i]=(n[i]+1)%labels[i].length;
   if(i==0)n[1]=0;if(i==1&&n[1]>0)n[0]=1;
   String data=i<2?"G29 "+n[0]+" "+n[1]:"G34 "+n[2]+" "+n[3]+" "+n[4];
   try{
    if(!dir.isDirectory()&&!dir.mkdirs())throw new IOException("Pasta indisponível");
    File tmp=File.createTempFile("g34",".tmp",dir);
    try{
     FileOutputStream out=new FileOutputStream(tmp);
     try{out.write((data+"\n").getBytes("US-ASCII"));}finally{out.close();}
     if(!tmp.renameTo(file(i<2?0:1)))throw new IOException("Falha ao gravar");
    }finally{tmp.delete();}
    val=n;draw("Salvo. Reabra o jogo.");
   }catch(IOException e){draw(e.getMessage());}
  }
 }
}
