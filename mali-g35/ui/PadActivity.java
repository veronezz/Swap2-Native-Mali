package dev.swapcache;
import dev.nxnative.android.Integrated34;
import android.app.Activity;
import android.os.Bundle;
import android.view.*;
import android.widget.*;
public final class PadActivity extends Activity implements View.OnClickListener {
 PadMap map;LinearLayout box;TextView hint;Button mode,restore,save;
 Button[] rows=new Button[16];int selected=-1,axes;
 Button button(String s){return Integrated34.action(box,s,this);}
 TextView text(String s){return Integrated34.note(box,s);}
 protected void onCreate(Bundle b){
   super.onCreate(b);map=PadMap.read(getFilesDir());
   box=Integrated34.page(this,"Controle físico");
   text("Toque na ação e aperte o botão físico. A função anterior troca de lugar. O perfil vale para todos os jogos e controles.");
   mode=button("");hint=text("");save=button("Salvar e voltar");
   for(int i=0;i<16;i++)rows[i]=button("");
   restore=button("Restaurar padrão");refresh("O modo deve coincidir com o layout do Swap2. Mudar o modo redefine as trocas.");
 }
 void refresh(String s){
   mode.setText(map.labels?"Base por letras • mudar para posição":"Base por posição • mudar para letras");
   hint.setText(s);
   for(int i=0;i<16;i++){
     int j=map.source[i];rows[i].setText(PadMap.NAME[i]+"   ←   "+(i==selected?"Aperte agora…":map.labels&&j<4?PadMap.NAME[j]:PadMap.PAD[j]));
   }
 }
 public void onClick(View v){
   if(v==save){
     try{map.save(getFilesDir());finish();}catch(Exception e){refresh("Falha ao salvar. "+e.getMessage());}return;
   }
   if(v==restore||v==mode){selected=-1;map.reset(v==mode?!map.labels:map.labels);refresh("Padrão restaurado. Salve para aplicar.");return;}
   for(int j=0;j<16;j++)if(v==rows[j]){selected=selected==j?-1:j;refresh(selected<0?"Cancelado":"Aperte o botão no controle.");}
 }
 void capture(int i){if(selected<0)return;map.bind(selected,i);selected=-1;refresh("Ajustado. Salve antes de abrir o jogo.");}
 public boolean dispatchKeyEvent(KeyEvent e){
   int i=PadMap.index(e.getKeyCode());
   if(i>=0 && PadMap.controller(e.getSource())){
     if(e.getAction()==0 && e.getRepeatCount()==0)capture(i);return true;
   }
   return super.dispatchKeyEvent(e);
 }
 public boolean dispatchGenericMotionEvent(MotionEvent e){
   if(PadMap.controller(e.getSource())){
     int now=PadProvider.axes(e,axes),edge=now&~axes;axes=now;
     if(edge!=0)capture(Integer.numberOfTrailingZeros(edge));return true;
   }
   return super.dispatchGenericMotionEvent(e);
 }
}
