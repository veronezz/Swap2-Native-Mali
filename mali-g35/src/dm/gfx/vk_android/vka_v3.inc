// Point pass for a verified, attribute-free, vertex-indexed SSBO writer.
// Command recording is serial. Only the read-only module is used by PSO workers.
#include "vka_v3_spv.h"
#include "vka_v38_spv.h"
typedef struct {
    _Atomic(VkShaderModule) ro;
    VkPipeline pipe;
    vka_layout lay;
    const vka_shader *owner;
    unsigned runs;
} V3Writer;
static V3Writer v3_writers[2];
static int v3_index(uint64_t key){
    return key==0xd0330ddb01bc632aull?0:key==0x801831711ec757f4ull?1:-1;
}
VkShaderModule v3_read_module(uint64_t key){
    int i=v3_index(key);
    return i<0?VK_NULL_HANDLE:atomic_load(&v3_writers[i].ro);
}
static int v3_init(vka_shader *s,V3Writer *ctx,int idx) {
    if(ctx->owner) return ctx->owner==s && ctx->pipe;
    ctx->owner=s;
    char err[128]={0}; size_t nb=0;
    const dmsh_vk_module *m=vka_shlib_module(s->lib,s->e,DMSH_VK_MOD_BASE);
    uint32_t *w=m?vka_shlib_spirv(s->lib,m,&nb,err,sizeof err):NULL;
    const uint32_t *ref=idx?v38_source:v3_source;
    int exact=w && nb==(idx?sizeof v38_source:sizeof v3_source) && !memcmp(w,ref,nb);
    free(w);
    if(!exact){VRED("MALI-V3B2 different module, keeping original");return 0;}
    if(!v3_layout(s,&ctx->lay)) return 0;
    const uint32_t *src[]={idx?v38_points:v3_points,idx?v38_stores:v3_stores,idx?v38_readonly:v3_readonly};
    size_t bytes[]={idx?sizeof v38_points:sizeof v3_points,idx?sizeof v38_stores:sizeof v3_stores,idx?sizeof v38_readonly:sizeof v3_readonly};
    VkShaderModule sm[3]={0};
    VkResult r=VK_SUCCESS;
    for(unsigned i=0;i<3;i++){
        VkShaderModuleCreateInfo ci={VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,.codeSize=bytes[i],.pCode=src[i]};
        r=vk.vkCreateShaderModule(V.dev,&ci,NULL,&sm[i]);
        if(r){sm[i]=VK_NULL_HANDLE;break;}
    }
    if(!r){
        VkPipelineShaderStageCreateInfo st[2]={
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,.stage=VK_SHADER_STAGE_VERTEX_BIT,.module=sm[0],.pName="main"},
            {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,.stage=VK_SHADER_STAGE_FRAGMENT_BIT,.module=sm[1],.pName="main"}};
        VkPipelineVertexInputStateCreateInfo vi={VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
        VkPipelineInputAssemblyStateCreateInfo ia={VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,.topology=VK_PRIMITIVE_TOPOLOGY_POINT_LIST};
        VkViewport vp={0,0,1024,1024,0,1};
        VkRect2D sc={{0,0},{1024,1024}};
        VkPipelineViewportStateCreateInfo vs={VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,.viewportCount=1,.pViewports=&vp,.scissorCount=1,.pScissors=&sc};
        VkPipelineRasterizationStateCreateInfo rs={VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,.lineWidth=1};
        VkPipelineMultisampleStateCreateInfo ms={VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,.rasterizationSamples=VK_SAMPLE_COUNT_1_BIT};
        VkPipelineRenderingCreateInfo ri={VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
        VkGraphicsPipelineCreateInfo ci={VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,.pNext=&ri,.stageCount=2,.pStages=st,.pVertexInputState=&vi,
            .pInputAssemblyState=&ia,.pViewportState=&vs,.pRasterizationState=&rs,.pMultisampleState=&ms,.layout=ctx->lay.layout};
        r=vk.vkCreateGraphicsPipelines(V.dev,VK_NULL_HANDLE,1,&ci,NULL,&ctx->pipe);
        if(r) ctx->pipe=VK_NULL_HANDLE;
    }
    for(int i=0;i<3;i++) if(sm[i] && (i!=2 || !ctx->pipe)) vk.vkDestroyShaderModule(V.dev,sm[i],NULL);
    if(ctx->pipe) atomic_store(&ctx->ro,sm[2]);
    VLOG("MALI-V3B2 point pipeline %016llx result=%d ready=%d",(unsigned long long)s->key,r,!!ctx->pipe);
    return !!ctx->pipe;
}
static void v3_barrier(void){
    VkMemoryBarrier m={VK_STRUCTURE_TYPE_MEMORY_BARRIER,.srcAccessMask=VK_ACCESS_MEMORY_WRITE_BIT,
        .dstAccessMask=VK_ACCESS_MEMORY_READ_BIT|VK_ACCESS_MEMORY_WRITE_BIT};
    vk.vkCmdPipelineBarrier(g_cb,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,1,&m,0,NULL,0,NULL);
}
static int v3_pre(vka_dstate *d,vka_shader *s,const p_draw *dw){
    int idx=s?v3_index(s->key):-1;
    if(idx<0 || V.props.vendorID!=0x13b5 || V.vstores || !V.fstores ||
       !VKA_ENV("DM_VK_VS_FRAG",0) || VKA_ENV("DM_VK_PSO_ASYNC",0) || !dw || dw->ind || dw->mdi_cnt ||
       dw->count<=0 || dw->first<0 || g_wk.n[0]<0 || g_wk.pool[0]) return 0;
    uint32_t inst=dw->instances>0?(uint32_t)dw->instances:1;
    uint64_t total=(uint64_t)dw->count*inst;
    V3Writer *ctx=&v3_writers[idx];
    if(idx && !VKA_ENV("DM_VK_MALI_VS_8018",1)) return 0;
    if(total>1048576 || !v3_init(s,ctx,idx)) return 0;
    vka_rp_end();
    vka_dyn_invalidate();
    vka_shader *one[VKA_NSTAGE]={s};
    if(!bind_sets(d,one,&ctx->lay,VK_PIPELINE_BIND_POINT_GRAPHICS,NULL)){
        vka_dyn_invalidate(); VRED_ONCE("MALI-V3B2 bind failed, keeping original");return 0;
    }
    v3_barrier();
    VkRenderingInfo ri={VK_STRUCTURE_TYPE_RENDERING_INFO,.renderArea={{0,0},{1024,1024}},.layerCount=1};
    vk.vkCmdBeginRendering(g_cb,&ri);
    vk.vkCmdBindPipeline(g_cb,VK_PIPELINE_BIND_POINT_GRAPHICS,ctx->pipe);
    uint32_t pc[5]={dw->first,dw->count,d->b.base_instance,(uint32_t)total,0};
    vk.vkCmdPushConstants(g_cb,ctx->lay.layout,VK_SHADER_STAGE_VERTEX_BIT,0,sizeof pc,pc);
    vk.vkCmdDraw(g_cb,dw->count,inst,dw->first,d->b.base_instance);
    vk.vkCmdEndRendering(g_cb);
    v3_barrier();
    vka_dyn_invalidate();
    unsigned runs=++ctx->runs;
    if(runs<=8 || !(runs%256)) VLOG("MALI-V3B2 recorded %016llx run=%u points=%u discard=%d",(unsigned long long)s->key,runs,pc[3],d->rast_discard);
    return 1;
}
