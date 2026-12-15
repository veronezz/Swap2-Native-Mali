from pathlib import Path
import tempfile,subprocess,os
def check(code,work):
 exe=work/'check'
 subprocess.run([os.getenv('CC','cc'),'-std=gnu11','-x','c','-','-o',str(exe)],input=code,text=True,check=True)
 subprocess.run([str(exe)],check=True,env={})
with tempfile.TemporaryDirectory() as d:
 work=Path(d)
 (work/'romfs').mkdir()
 (work/'ok35').touch()
 check('#include <assert.h>\n#define LOG(...) printf(__VA_ARGS__)\n'+Path('perfil35.h').read_text().replace('/storage/emulated/0/Download/Mali35',d)+r'''
int main(void){
 setenv("DM_TEMP","/com.swap2maliv1/files/temp/OTHER",1);
 perfil35();assert(!getenv("DM_VK_MALI_G21"));
 setenv("DM_TEMP","/storage/emulated/0/Android/data/com.swap2maliv1/files/temp/0400486024DEC000",1);
 setenv("DM_VK_MALI_PROFILE35","0",1);perfil35();assert(!getenv("DM_VK_MALI_G21"));
 unsetenv("DM_VK_MALI_PROFILE35");
 setenv("DM_VK_MALI_PART_WAIT","12",1);
 setenv("DM_ROMFS_OVERLAY","/custom",1);perfil35();
 assert(!strcmp(getenv("DM_ROMFS_OVERLAY"),"/custom"));
 assert(!strcmp(getenv("DM_VK_MALI_PART_WAIT"),"12"));
 assert(!strcmp(getenv("DM_VK_MALI_G21"),"1"));
 setenv("DM_ROMFS_OVERLAY","/storage/emulated/0/Android/data/com.swap2maliv1/files/overlay/0400486024DEC000/scene_720p",1);
 perfil35();assert(strstr(getenv("DM_ROMFS_OVERLAY"),"/romfs:/storage/"));
 assert(!getenv("DM_VK_FOLIAGE") && !getenv("DM_VK_DISPATCH_OFF"));
}
''',work)
 s=Path('src/dm/gfx/vk_android/vka_pso.c').read_text()
 a=s.index('static unsigned rank31(')
 check('''#include <assert.h>
#include <stdint.h>
#include <string.h>
typedef struct {int bad,kind;uint64_t key[2];} pwrec;
#define VKA_PW_GFX 1
static int warm;
#define VKA_ENV(k,d) (strcmp(k,"DM_VK_MALI_WARM35")?1:warm)
'''+s[a:s.index('#endif',a)]+'''
int main(void){
 pwrec data[]={{1,1,{0x27d946c5a63213a1ULL,0x1948fc2bdc4d5c28ULL}},{0,1,{0x27d946c5a63213a1ULL,0x1948fc2bdc4d5c28ULL}},{0,1,{0xb043cd73376b399eULL,0xce1d8486fe519fc7ULL}}};
 for(warm=0;warm<2;warm++){
 size_t o[]={0,sizeof(pwrec),2*sizeof(pwrec)};unsigned hits=0;
 unsigned n=rank31(o,3,0,(const uint8_t*)data,&hits);
 assert(n==hits && hits==1+warm && o[0]==(2-warm)*sizeof(pwrec));
 }
}
''',work)
print(' OK')
