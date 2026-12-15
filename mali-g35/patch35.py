from pathlib import Path
import shutil
v=Path('src/dm/gfx/vk_android')
host=Path('src/dm/host/plat')
def edit(p,a,b):
 s=p.read_text()
 if s.count(a)!=1:raise ValueError((p,a))
 p.write_text(s.replace(a,b))
shutil.copyfile('perfil35.h',host/'perfil35.h')
a='__attribute__((visibility("default"))) int nxhost_main(int argc, char **argv) {'
edit(host/'front_android.c',a,'#include "perfil35.h"\n'+a+'\n    perfil35();')
p=v/'vka_pso.c'
a='        {0xb043cd73376b399eULL,0xce1d8486fe519fc7ULL},'
edit(p,a,'''        {0x27d946c5a63213a1ULL,0x1948fc2bdc4d5c28ULL},
        {0xb043cd73376b399eULL,0xc59d87f9d3522e50ULL},
        {0xc6021680d053fff6ULL,0xc59d87f9d3522e50ULL},
        {0x8676b705fc92f8ccULL,0xf512e793419407b6ULL},
        {0xf74d5ddd9797852bULL,0x553e9ce56424355fULL},
'''+a)
edit(p,'VKA_ENV("DM_VK_MALI_WARM34",1)?0u:9u):(VKA_ENV("DM_VK_MALI_LEARN32",0)?14u:15u)','VKA_ENV("DM_VK_MALI_WARM34",1)?(VKA_ENV("DM_VK_MALI_WARM35",0)?0u:5u):14u):(VKA_ENV("DM_VK_MALI_LEARN32",0)?19u:20u)')
p=v/'vka_draw.c'
edit(p,'if(n<=12 || !(n%256))\n            VLOG("MALI-V3G13 UI','if(n<=12 || (!(n%256) && (!(n%8192) || !VKA_ENV("DM_VK_MALI_QUIET35",0))))\n            VLOG("MALI-V3G13 UI')
edit(p,'        VLOG("MALI-V3G11 target','''        static _Atomic unsigned reports35;
        unsigned r35=atomic_fetch_add(&reports35,1);
        if(r35<8 || !(r35%256) || probe || limit || !VKA_ENV("DM_VK_MALI_QUIET35",0))
            VLOG("MALI-V3G11 target''')
p=v/'vka_tex.c'
edit(p,'    unsigned hot33=0;','''    int rank35=keep21 && g14_tier==3 && g14_avail>=640*VKTL_MIB &&
        g_img_psi<VKTL_PSI_SHRINK && VKA_ENV("DM_VK_MALI_RANK35",0);
    unsigned hits35=0;
    unsigned hot33=0;''')
edit(p,'                if(reuse33 && repeats>=1','''                if(rank35 && !sup && repeats>=2 && frame-last<90 && im->bytes<=VKTL_MIB){
                    rank+=72;
                    hits35++;
                }
                if(reuse33 && repeats>=1''')
edit(p,'    if(hot33){','''    if(hits35){static unsigned logs35;if(!(logs35++%32))VLOG("MALI-G35 reranked=%u candidates=%d",hits35,nc);}
    if(hot33){''')
