package dev.swapcache;
import dev.nxnative.android.Integrated34;
import android.app.Activity;
import android.os.Bundle;
import android.content.Intent;
import android.view.View;
import android.widget.*;
import java.io.*;
public final class CacheActivity extends Activity implements View.OnClickListener {
 LinearLayout box; EditText game; TextView status; Button send,receive,route; String target;
 File root;
 TextView line(String s,int size){return Integrated34.note(box,s);}
 Button action(String s){return Integrated34.action(box,s,this);}
 protected void onCreate(Bundle state){
   super.onCreate(state);
   File ext=getExternalFilesDir(null);
   box=Integrated34.page(this,"Cache de pipelines");
   if(ext==null){line("Armazenamento indisponível.",17);return;}
   root=new File(ext,"temp");
   line("Feche o jogo antes de continuar. Use a mesma atualização e os mesmos shaders nos dois aparelhos.",16);
   target=state==null?getIntent().getStringExtra("game34"):state.getString("title24");
   if(target==null||!target.matches("[a-fA-F0-9]{16}")){finish();return;}
   game=new EditText(this);game.setText(target);line(target,16);
   send=action("Exportar cache");receive=action("Importar cache");
   route=action("Priorizar rota de Kokiri");
   status=line("O pacote contém chaves e prioridades. O driver compila no próprio aparelho.",16);
   line("Importe apenas de fontes confiáveis. A importação substitui o pacote compartilhado anterior. As chaves válidas se juntam ao histórico local na próxima abertura.",14);
 }
 protected void onSaveInstanceState(Bundle b){super.onSaveInstanceState(b);b.putString("title24",target);}
 void lock(boolean x){send.setEnabled(!x);receive.setEnabled(!x);route.setEnabled(!x);game.setEnabled(!x);}
 public void onClick(View v){
   try{
     target=game.getText().toString().trim().toUpperCase(java.util.Locale.ROOT);
     if(v==route){
       final String id=target;lock(true);status.setText("Buscando combinações no cache…");
       new Thread(new Runnable(){public void run(){
         String r;
         try{r=Route.rank(root,id);}catch(Exception e){r="Falha. "+e.getMessage();}
         final String msg=r;
         runOnUiThread(new Runnable(){public void run(){lock(false);status.setText(msg);}});
       }}).start();return;
     }
     File f=Portable.base(root,target);boolean save=v==send;
     if(save && !f.isFile()){status.setText("Ainda não há cache local para este jogo. Jogue e encerre normalmente.");return;}
     Intent i=new Intent(save?"android.intent.action.CREATE_DOCUMENT":"android.intent.action.OPEN_DOCUMENT");
     i.addCategory("android.intent.category.OPENABLE");i.setType(save?"application/octet-stream":"*/*");
     if(save)i.putExtra("android.intent.extra.TITLE","Swap2-"+target+".s2cache");
     startActivityForResult(i,save?41:42);
   }catch(Exception e){status.setText("Confira o ID de 16 dígitos e o seletor de arquivos. "+e.getMessage());}
 }
 protected void onActivityResult(final int code,int result,final Intent i){
   super.onActivityResult(code,result,i);
   if(result!=-1||i==null||i.getData()==null||target==null||status==null||(code!=41&&code!=42))return;
   lock(true);status.setText("Verificando arquivo…");
   final String id=target;
   new Thread(new Runnable(){public void run(){
     String msg;
     try{
       if(code==41){
         byte[] a=Portable.pack(root,id);
         try(OutputStream out=getContentResolver().openOutputStream(i.getData(),"wt")){out.write(a);}
         msg="Exportado. Compartilhe o arquivo .s2cache.";
       }else{
         byte[] a;
         try(InputStream in=getContentResolver().openInputStream(i.getData())){a=Portable.read(in,Portable.MAX+568);}
         int n=Portable.install(root,id,a);
         msg=n+" chaves recebidas. Abra o jogo para validar e mesclar.";
       }
     }catch(Exception e){msg="Falha. "+e.getMessage();}
     final String text=msg;
     runOnUiThread(new Runnable(){public void run(){status.setText(text);lock(false);}});
   }}).start();
 }
}
