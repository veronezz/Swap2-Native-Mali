#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
static void perfil35(void){
    const char *t=getenv("DM_TEMP"), *enable=getenv("DM_VK_MALI_PROFILE35");
    const char suffix[]="/com.swap2maliv1/files/temp/0400486024DEC000";
    if(!t || strlen(t)<sizeof suffix-1 || strcmp(t+strlen(t)-(sizeof suffix-1),suffix) || (enable && !strcmp(enable,"0"))) return;
    static const char *const defaults[][2]={
        {"DM_VK_MALI_WARM33","1"},
        {"DM_VK_MALI_REUSE33","1"},
        {"DM_VK_MALI_STREAM33","1"},
        {"DM_VK_MALI_OBJECT33","0"},
        {"DM_VK_MALI_G21","1"},
        {"DM_VK_MALI_G24","1"},
        {"DM_VK_MALI_FILTER23","1"},
        {"DM_VK_RAM_SAVER","1"},
        {"DM_VK_IMG_FB_AVAIL","1"},
        {"DM_VK_IMG_DRAIN_MB","96"},
        {"DM_VK_IMG_MOVE_MB","16"},
        {"DM_VK_TEX_SOFT","1"},
        {"DM_VK_TEX_SOFT_LEVELS","2"},
        {"DM_VK_MESH_PREDICT","0"},
        {"DM_VK_MALI_LEARNED_ONLY","1"},
        {"DM_VK_MALI_UI_ONLY","4"},
        {"DM_VK_MALI_3D_MAX","1280"},
        {"DM_NVN_TEXINFO","12288x12288"},
        {"DM_VK_MALI_COMPACT","1"},
        {"DM_VK_MALI_BC_STATS","1"},
        {"DM_VK_PLACE_PART_MB","64"},
        {"DM_VK_OCCLUSION","0"},
        {"DM_VK_ENC","0"},
        {"DM_VK_WORKER","0"},
        {"DM_VK_GPL","1"},
        {"DM_VK_GPL_OPT","0"},
        {"DM_VK_PREPARE","1"},
        {"DM_VK_PREWARM","1"},
        {"DM_VK_MALI_VIEW_SEED","1"},
        {"DM_VK_MALI_AHB_DIAG","1"},
        {"DM_VK_MALI_WG32","1"},
        {"DM_VK_IMG_SHORT_IDLE","0"},
        {"DM_VK_IMG_IDLE","120"},
        {"DM_VK_PCACHE_DELTA","0"},
        {"DM_VK_PCACHE_MIN_S","60"},
        {"DM_VK_PCACHE_SAVE_SLOW_S","20"},
        {"DM_VK_PCACHE_QUIET_S","5"},
        {"DM_VK_MALI_SPLIT_MAX","1024"},
        {"DM_VK_CHUNK","32"},
        {"DM_VK_CHUNK_PASS","48"},
        {"DM_VK_ALIAS","prefer"},
        {"DM_VK_AHB_ALIAS","1"},
        {"DM_VK_POOL_FB_BLIND_EAGER","0"},
        {"DM_VK_HANG_S","90"},
        {"DM_VK_UPLOAD_INFLIGHT_MB","16"},
        {"DM_VK_PLACE_SHADER_POOLS","0"},
        {"DM_MEM_FILEBACK","1"},
        {"DM_MEM_FILEBACK_KINDS","shader,texture"},
        {"DM_VK_SHPOOL_LOG","0"},
        {"DM_VK_CRUMBS","0"},
        {"DM_LSFG","0"},
        {"DM_OPMODE","0"},
        {"DM_VK_VS_FRAG","1"},
        {"DM_VK_MALI_RESERVE_MB","1792"},
        {"DM_VK_MOD_IDLE_S","10"},
        {"DM_VK_MALI_PAGEOUT","2"},
        {"DM_MALI_TEXLOG","0"},
        {"DM_VK_MALI_NULL_MB","12"},
        {"DM_VK_MALI_BC6_PACK","1"},
        {"DM_VK_MALI_PART_WAIT","8"},
        {"DM_VK_MALI_ZSINGLE","1"},
        {"DM_VK_MESH_DRAWS","0"},
        {"DM_VK_MALI_MAP_RANGE","1"},
        {"DM_VK_MALI_ADAPT_IDLE","1"},
        {"DM_VK_MALI_MODERATE_IDLE","20"},
        {"DM_VK_MALI_ABORT_DIAG","1"},
        {"DM_VK_MALI_DSCALE","2048"},
        {"DM_VK_PREWARM_ORDER","1"},
        {"DM_VK_PREWARM_MAX","93"},
        {"DM_VK_PREWARM_MEM_MB","2560"},
        {"DM_VK_PREWARM_CONCURRENCY","1"},
        {"DM_VK_PREPARE_SLOTS","1"},
        {"DM_VK_PREPARE_MAX_S","75"},
        {"DM_VK_MALI_FOCUS","1"},
        {"DM_VK_MALI_REUSE","1"},
        {"DM_MALI_POOL_EXTRA_MB","0"},
        {"DM_VK_UPLOAD_BATCH_MB","16"},
        {"DM_VK_NDSR_INPUT","sqrt"},
        {"DM_VK_FSR","0"},
        {"DM_VK_PSO_SLOTS","2"},
        {"DM_VK_PSO_FRAME_APART","0"},
        {"DM_VK_MALI_KEEP_TRACK","1"},
        {"DM_VK_MALI_HIGHLIGHTS","10"},
        {"DM_VK_MALI_PROBE28","1"},
        {"DM_VK_MALI_LINK30","1"},
        {"DM_VK_MALI_TEX30","1"},
        {"DM_VK_MALI_RANK31","1"},
        {"DM_VK_MALI_DEPTH31","4096"},
        {"DM_VK_MALI_SUN32","1"},
        {"DM_VK_MALI_REBIND32","1"},
        {"DM_VK_MALI_LEARN32","1"},

        {"DM_VK_MALI_WARM35","1"},
        {"DM_VK_MALI_QUIET35","1"}
    };
    unsigned added=0;
    for(size_t i=0;i<sizeof defaults/sizeof defaults[0];i++)
        if(!getenv(defaults[i][0]) && !setenv(defaults[i][0],defaults[i][1],0)) added++;
    const char *o=getenv("DM_ROMFS_OVERLAY");
    const char *root="/storage/emulated/0/Download/Mali35/romfs";
    char both[2048];
    int active=0;
    if((!o || !*o || !strcmp(o,"/storage/emulated/0/Android/data/com.swap2maliv1/files/overlay/0400486024DEC000/scene_720p")) &&
        access("/storage/emulated/0/Download/Mali35/ok35",R_OK)==0 && access(root,R_OK)==0){
        int len=snprintf(both,sizeof both,"%s%s%s",root,o&&*o?":":"",o?o:"");
        if(len>0 && len<(int)sizeof both) active=!setenv("DM_ROMFS_OVERLAY",both,1);
    }
    LOG("MALI-G35 defaults=%u merged=%d",added,active);
}
