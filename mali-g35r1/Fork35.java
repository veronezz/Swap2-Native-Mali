import java.io.File;
import org.jf.dexlib2.*;
import org.jf.dexlib2.iface.*;
import org.jf.dexlib2.iface.instruction.*;
import org.jf.dexlib2.iface.reference.StringReference;
import org.jf.dexlib2.immutable.instruction.*;
import org.jf.dexlib2.immutable.reference.ImmutableStringReference;
import org.jf.dexlib2.immutable.*;
import java.util.*;

public class Fork35 {
    static int repoChanges, versionChanges;
    public static void main(String[] args) throws Exception {
        DexFile original = DexFileFactory.loadDexFile(new File(args[0]), Opcodes.forApi(33));
        List<ClassDef> classes=new ArrayList<>();
        for(ClassDef c:original.getClasses()){
            if(!c.getType().endsWith("/UpdateCheck;") && !c.getType().endsWith("/Updater;")){
                classes.add(c);
                continue;
            }
            List<Method> methods=new ArrayList<>();
            for(Method m:c.getMethods()){
                MethodImplementation impl=m.getImplementation();
                if(impl!=null && (m.getName().equals("<clinit>") || m.getName().equals("version"))){
                    List<Instruction> code=new ArrayList<>();
                    for(Instruction ins:impl.getInstructions()){
                        Opcode op=ins.getOpcode();
                        if(op==Opcode.CONST_STRING || op==Opcode.CONST_STRING_JUMBO){
                            String value=((StringReference)((ReferenceInstruction)ins).getReference()).getString();
                            String next=null;
                            if(value.equals("mamcjr/Swap2-Native")){
                                next="veronezz/Swap2-Native-Mali";
                                repoChanges++;
                            }else if(value.equals("0.2.5-beta")){
                                next="0.2.5.36-beta";
                                versionChanges++;
                            }
                            if(next!=null){
                                int reg=((OneRegisterInstruction)ins).getRegisterA();
                                ImmutableStringReference ref=new ImmutableStringReference(next);
                                if(op==Opcode.CONST_STRING) ins=new ImmutableInstruction21c(op,reg,ref);
                                else ins=new ImmutableInstruction31c(op,reg,ref);
                            }
                        }
                        code.add(ins);
                    }
                    MethodImplementation changed=new ImmutableMethodImplementation(impl.getRegisterCount(),code,impl.getTryBlocks(),impl.getDebugItems());
                    m=new ImmutableMethod(m.getDefiningClass(),m.getName(),m.getParameters(),m.getReturnType(),m.getAccessFlags(),m.getAnnotations(),m.getHiddenApiRestrictions(),changed);
                }
                methods.add(m);
            }
            List<Field> fields=new ArrayList<>();
            for(Field f:c.getFields()){
                if(f.getName().equals("REPO") && f.getInitialValue() instanceof org.jf.dexlib2.iface.value.StringEncodedValue){
                    f=new ImmutableField(f.getDefiningClass(),f.getName(),f.getType(),f.getAccessFlags(),
                        new org.jf.dexlib2.immutable.value.ImmutableStringEncodedValue("veronezz/Swap2-Native-Mali"),
                        f.getAnnotations(),f.getHiddenApiRestrictions());
                }
                fields.add(f);
            }
            classes.add(new ImmutableClassDef(c.getType(),c.getAccessFlags(),c.getSuperclass(),c.getInterfaces(),c.getSourceFile(),c.getAnnotations(),fields,methods));
        }
        DexFileFactory.writeDexFile(args[1],new ImmutableDexFile(original.getOpcodes(),classes));
        if(repoChanges==0 || versionChanges==0)throw new IllegalStateException("Updater not found");
        DexFile result=DexFileFactory.loadDexFile(new File(args[1]), Opcodes.forApi(33));
        boolean repo=false,version=false;
        for(ClassDef c:result.getClasses())for(Method m:c.getMethods()){
            if(m.getImplementation()==null)continue;
            for(Instruction ins:m.getImplementation().getInstructions()){
                if(ins.getOpcode()!=Opcode.CONST_STRING && ins.getOpcode()!=Opcode.CONST_STRING_JUMBO)continue;
                String value=((StringReference)((ReferenceInstruction)ins).getReference()).getString();
                if(value.equals("mamcjr/Swap2-Native"))throw new IllegalStateException("Old release endpoint");
                if(c.getType().endsWith("/UpdateCheck;") && value.equals("veronezz/Swap2-Native-Mali"))repo=true;
                if(c.getType().endsWith("/Updater;") && value.equals("0.2.5.36-beta"))version=true;
            }
        }
        if(!repo || !version)throw new IllegalStateException("Check failed: "+repo+" "+version);
    }
}
