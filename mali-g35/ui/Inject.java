import org.jf.dexlib2.*;
import org.jf.dexlib2.iface.*;
import org.jf.dexlib2.builder.*;
import org.jf.dexlib2.builder.instruction.*;
import org.jf.dexlib2.immutable.*;
import org.jf.dexlib2.immutable.reference.*;
import java.util.*;
public class Inject {
 public static void main(String[] args)throws Exception{
  DexFile src=DexFileFactory.loadDexFile("main.dex",Opcodes.forApi(33));
  List<ClassDef> out=new ArrayList<>();
  String ns="Ldev/nxnative/android/";
  int count=0;
  for(ClassDef c:src.getClasses()){
   boolean game=c.getType().equals(ns+"GameSettings;");
   if(!game&&!c.getType().equals(ns+"MainActivity;")){out.add(c);continue;}
   List<Method> methods=new ArrayList<>();
   for(Method m:c.getMethods()){
    String name=m.getName();
    if(game?Arrays.asList("graphics","controls","preparation").contains(name):name.equals("paneControls")){
     MutableMethodImplementation code=new MutableMethodImplementation(m.getImplementation());
     int start=code.getRegisterCount()-m.getParameters().size()-(game?0:1);
     List<String> types=new ArrayList<>(Arrays.asList(ns+"MainActivity;","Landroid/widget/LinearLayout;"));
     if(game)types.add(1,ns+"Game;");
     code.addInstruction(0,new BuilderInstruction3rc(Opcode.INVOKE_STATIC_RANGE,start,types.size(),new ImmutableMethodReference(ns+"Integrated34;",name,types,"V")));
     m=new ImmutableMethod(m.getDefiningClass(),name,m.getParameters(),"V",m.getAccessFlags(),m.getAnnotations(),m.getHiddenApiRestrictions(),code);
     count++;
    }
    methods.add(m);
   }
   out.add(new ImmutableClassDef(c.getType(),c.getAccessFlags(),c.getSuperclass(),c.getInterfaces(),c.getSourceFile(),c.getAnnotations(),c.getFields(),methods));
  }
  if(count!=4)throw new Exception();
  DexFileFactory.writeDexFile("new.dex",new ImmutableDexFile(src.getOpcodes(),out));
 }
}
