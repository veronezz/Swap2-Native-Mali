package dev.swapcache;
import android.app.*;
import android.content.*;
import android.view.*;
import android.os.Bundle;
import android.net.Uri;
import android.database.Cursor;
import java.lang.reflect.*;
import java.util.*;
public final class PadProvider extends ContentProvider implements Application.ActivityLifecycleCallbacks {
 public boolean onCreate(){
   ((Application)getContext().getApplicationContext()).registerActivityLifecycleCallbacks(this);
   return true;
 }
 public void onActivityResumed(Activity a){
   if(!a.getClass().getName().equals("dev.nxnative.android.GameActivity"))return;
   Window w=a.getWindow();Window.Callback cb=w.getCallback();
   if(cb==null)return;
   try{
     if(Proxy.isProxyClass(cb.getClass()) && Proxy.getInvocationHandler(cb) instanceof Input){
       Input old=(Input)Proxy.getInvocationHandler(cb);cb=old.original;w.setCallback(cb);
     }
     PadMap m=PadMap.read(a.getFilesDir());
     for(int i=0;i<16;i++)if(m.changed(i)){
       Input handler=new Input(cb,m);
       w.setCallback((Window.Callback)Proxy.newProxyInstance(getClass().getClassLoader(),new Class<?>[]{Window.Callback.class},handler));
       android.util.Log.i("Swap2Pad","G25 profile enabled");break;
     }
   }catch(RuntimeException e){android.util.Log.e("Swap2Pad","G25 original input retained",e);}
 }
 static int axes(MotionEvent e,int prev){
   return PadMap.bits(Math.max(e.getAxisValue(17),e.getAxisValue(23)),Math.max(e.getAxisValue(18),e.getAxisValue(22)),e.getAxisValue(15),e.getAxisValue(16),prev);
 }
 static final class Input implements InvocationHandler {
   final Window.Callback original;final PadMap m;
   final HashMap<Integer,Integer> prev=new HashMap<>();
   final boolean lx,rx,hx,hy;
   Input(Window.Callback c,PadMap p){original=c;m=p;lx=m.changed(6);rx=m.changed(7);hx=m.changed(14)||m.changed(15);hy=m.changed(12)||m.changed(13);}
   public Object invoke(Object proxy,Method method,Object[] args)throws Throwable{
     if(method.getName().equals("dispatchKeyEvent")){
       KeyEvent e=(KeyEvent)args[0];int i=PadMap.index(e.getKeyCode());
       if(i>=0 && PadMap.controller(e.getSource()) && m.changed(i)){
         KeyEvent t=new KeyEvent(e.getDownTime(),e.getEventTime(),e.getAction(),m.code(i),e.getRepeatCount(),e.getMetaState(),e.getDeviceId(),e.getScanCode(),e.getFlags(),0x401);
         original.dispatchKeyEvent(t);return true;
       }
     }else if(method.getName().equals("dispatchGenericMotionEvent") && (lx||rx||hx||hy)){
       MotionEvent e=(MotionEvent)args[0];
       if((e.getSource()&0x1000010)==0x1000010 && e.getPointerCount()==1 && e.getAction()==2){
         int dev=e.getDeviceId(),old=prev.containsKey(dev)?prev.get(dev):0,now=axes(e,old);
         if(old!=now){
           prev.put(dev,now);
           for(int i=6;i<16;i++){
             int bit=1<<i;
             if(((old^now)&bit)==0 || !(i==6?lx:i==7?rx:i>=14?hx:i>=12&&hy))continue;
             long t=e.getEventTime();
             original.dispatchKeyEvent(new KeyEvent(t,t,(now&bit)==0?1:0,m.code(i),0,0,dev,0,0,0x401));
           }
         }
         MotionEvent.PointerCoords pc=new MotionEvent.PointerCoords();e.getPointerCoords(0,pc);
         MotionEvent.PointerProperties pp=new MotionEvent.PointerProperties();e.getPointerProperties(0,pp);
         if(lx){pc.setAxisValue(17,0);pc.setAxisValue(23,0);}
         if(rx){pc.setAxisValue(18,0);pc.setAxisValue(22,0);}
         if(hx)pc.setAxisValue(15,0);if(hy)pc.setAxisValue(16,0);
         MotionEvent copy=MotionEvent.obtain(e.getDownTime(),e.getEventTime(),2,1,new MotionEvent.PointerProperties[]{pp},new MotionEvent.PointerCoords[]{pc},e.getMetaState(),e.getButtonState(),e.getXPrecision(),e.getYPrecision(),dev,e.getEdgeFlags(),e.getSource(),e.getFlags());
         try{return original.dispatchGenericMotionEvent(copy);}finally{copy.recycle();}
       }
     }
     try{return method.invoke(original,args);}catch(InvocationTargetException e){throw e.getCause();}
   }
 }
 public void onActivityCreated(Activity a,Bundle b){} public void onActivityStarted(Activity a){}
 public void onActivityPaused(Activity a){} public void onActivityStopped(Activity a){}
 public void onActivitySaveInstanceState(Activity a,Bundle b){} public void onActivityDestroyed(Activity a){}
 public Cursor query(Uri u,String[] p,String s,String[] a,String o){return null;}
 public String getType(Uri u){return null;} public Uri insert(Uri u,ContentValues v){return null;}
 public int delete(Uri u,String s,String[] a){return 0;} public int update(Uri u,ContentValues v,String s,String[] a){return 0;}
}
