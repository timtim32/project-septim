// Vulkan RHI backend: pass events (debug-utils labels), object names and the frame profiler.
//
// [Display] bVkProfile=1 (or VK_RHI_PROFILE=1) writes VkProfile.csv: one row per presented frame with the GPU time of
// each pass category (from timestamp queries around the engine's pass events), the GPU time of each backend effect
// (ambient occlusion, post-process, tonemap, bloom, depth pyramid, depth of field; timed as nested events so they leave
// their engine category) and CPU-side counters. New columns go at the end of a row so older scripts keep reading the
// same positions. Frames that created pipelines or compiled shaders on the render thread are also logged to RHI.log as
// stalls.
#include "RHI/Vulkan/VkDevice.h"

#include <stdio.h>
#include <stdlib.h>

namespace rhi
{
namespace vk
{

static const char* const kCategoryNames[VulkanDevice::kProfCategories] = {
    "water",    "offscreen", "scene", "post",   "other",  "fx_ao",     "fx_post", "fx_tonemap",
    "fx_bloom", "fx_depth",  "fx_cs", "fx_fog", "fx_vol", "fx_shafts", "fx_ssr",  "fx_dof"};

static int CategoryOf(const char* pName)
{
    for (int i = 0; i < VulkanDevice::kProfCategories; i++)
        if (i != VulkanDevice::kProfOther && !strcmp(pName, kCategoryNames[i]))
            return i;
    return VulkanDevice::kProfOther;
}

void VulkanDevice::NameObject(VkObjectType eType, uint64_t uiHandle, const char* pName)
{
    if (!m_bLabels || !vkSetDebugUtilsObjectNameEXT || !uiHandle)
        return;
    VkDebugUtilsObjectNameInfoEXT k = {VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT};
    k.objectType = eType;
    k.objectHandle = uiHandle;
    k.pObjectName = pName;
    vkSetDebugUtilsObjectNameEXT(m_hDevice, &k);
}

void VulkanDevice::ProfInit()
{
    m_bLabels = m_pInstance->m_bDebugUtils && vkCmdBeginDebugUtilsLabelEXT && vkCmdEndDebugUtilsLabelEXT;
    const char* pEnv = getenv("VK_RHI_PROFILE");
    m_bProfile = IsProfilingConfigured() || (pEnv && *pEnv == '1');
    if (!m_bProfile)
        return;
    uint32_t uiCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(m_hPhysical, &uiCount, 0);
    std::vector<VkQueueFamilyProperties> kFamilies(uiCount);
    vkGetPhysicalDeviceQueueFamilyProperties(m_hPhysical, &uiCount, kFamilies.data());
    if (!kFamilies[m_uiQueueFamily].timestampValidBits)
    {
        Log("Vulkan: profiler disabled, the queue has no timestamps");
        m_bProfile = false;
        return;
    }
    m_dTimestampPeriod = m_kProps.limits.timestampPeriod;
    for (SlotProfile& s : m_akSlotProf)
    {
        VkQueryPoolCreateInfo k = {VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        k.queryType = VK_QUERY_TYPE_TIMESTAMP;
        k.queryCount = kProfQueries;
        VK_CHECK(vkCreateQueryPool(m_hDevice, &k, 0, &s.pool));
    }
    m_pProfCsv = fopen("VkProfile.csv", "w");
    if (m_pProfCsv)
        fprintf(
            m_pProfCsv,
            "frame,cpu_ms,gpu_ms,gpu_water,gpu_offscreen,gpu_scene,gpu_post,gpu_other,draws,"
            "pipeline_binds,pipelines_created,pipeline_ms,shaders_compiled,shader_ms,sampler_pushes,"
            "ubo_binds,upload_kb,submit_ms,present_ms,fence_ms,readbacks,readback_ms,lock_wait_ms,draw_cpu_ms,ns_per_"
            "draw,state_calls,state_cpu_ms,ns_per_state,deduped_calls,loader_lock_wait_ms,submits,staging_flushes,"
            "staging_wait_ms,throttle_ms,ring_kb,ring_overflows,const_ms,flush_wait_ms,gpu_fx_ao,gpu_fx_post,gpu_fx_"
            "tonemap,gpu_fx_bloom,gpu_fx_depth,gpu_fx_cs,gpu_fx_fog,gpu_fx_vol,gpu_fx_shafts,gpu_fx_ssr,gpu_fx_dof\n");
    Log("Vulkan: frame profiler on (VkProfile.csv)");
}

void VulkanDevice::ProfShutdown()
{
    for (SlotProfile& s : m_akSlotProf)
        if (s.pool)
            vkDestroyQueryPool(m_hDevice, s.pool, 0);
    if (m_pProfCsv)
        fclose(m_pProfCsv);
    m_pProfCsv = 0;
}

void VulkanDevice::ProfCmdBegin(VkCommandBuffer hCmd)
{
    if (m_bLabels)
        for (const std::string& k : m_kEventStack)
        {
            VkDebugUtilsLabelEXT kLabel = {VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT};
            kLabel.pLabelName = k.c_str();
            vkCmdBeginDebugUtilsLabelEXT(hCmd, &kLabel);
        }
    if (!m_bProfile)
        return;
    SlotProfile& s = m_akSlotProf[m_uiFrame];
    vkCmdResetQueryPool(hCmd, s.pool, 0, kProfQueries);
    s.used = 0;
    s.pending = false;
    ProfMark(m_iCategory);
}

void VulkanDevice::ProfMark(int iCategory)
{
    if (!m_bProfile || !Frame().mainOpen)
        return;
    SlotProfile& s = m_akSlotProf[m_uiFrame];
    if (s.used >= kProfQueries)
        return;
    vkCmdWriteTimestamp2(Frame().main, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s.pool, s.used);
    s.category[s.used++] = (uint8_t)iCategory;
}

void VulkanDevice::W_BeginEvent(const char* pName)
{
    if (!m_bLabels && !m_bProfile)
        return;
    EndRendering();  // labels and pass boundaries stay outside render pass instances
    m_kEventStack.push_back(pName);
    m_iCategory = CategoryOf(pName);
    if (!Frame().mainOpen)
    {
        MainCmd();  // replays the label stack and writes the first timestamp
        return;
    }
    if (m_bLabels)
    {
        VkDebugUtilsLabelEXT kLabel = {VK_STRUCTURE_TYPE_DEBUG_UTILS_LABEL_EXT};
        kLabel.pLabelName = pName;
        vkCmdBeginDebugUtilsLabelEXT(Frame().main, &kLabel);
    }
    ProfMark(m_iCategory);
}

void VulkanDevice::W_EndEvent()
{
    if ((!m_bLabels && !m_bProfile) || m_kEventStack.empty())
        return;
    EndRendering();
    m_kEventStack.pop_back();
    m_iCategory = m_kEventStack.empty() ? kProfOther : CategoryOf(m_kEventStack.back().c_str());
    if (!Frame().mainOpen)
        return;
    if (m_bLabels)
        vkCmdEndDebugUtilsLabelEXT(Frame().main);
    ProfMark(m_iCategory);
}

void VulkanDevice::ProfBeforeSubmit(bool bEndsFrame)
{
    if (m_bLabels)
        for (size_t i = 0; i < m_kEventStack.size(); i++)
            vkCmdEndDebugUtilsLabelEXT(Frame().main);
    if (!m_bProfile)
        return;
    ProfMark(255);
    SlotProfile& s = m_akSlotProf[m_uiFrame];
    s.frame = m_uiPresents;
    s.endsFrame = bEndsFrame;
    s.pending = true;
}

void VulkanDevice::ProfSlotDone(uint32_t uiSlot)
{
    if (!m_bProfile)
        return;
    SlotProfile& s = m_akSlotProf[uiSlot];
    if (!s.pending)
        return;
    s.pending = false;
    if (s.used < 2)
        return;
    uint64_t auiTimes[kProfQueries];
    if (vkGetQueryPoolResults(m_hDevice, s.pool, 0, s.used, sizeof(auiTimes), auiTimes, sizeof(uint64_t),
                              VK_QUERY_RESULT_64_BIT) != VK_SUCCESS)
        return;
    FrameRow& r = m_kProfRows[s.frame];
    for (uint32_t i = 0; i + 1 < s.used; i++)
    {
        double ms = (double)(auiTimes[i + 1] - auiTimes[i]) * m_dTimestampPeriod * 1e-6;
        if (s.category[i] < kProfCategories)
            r.gpu[s.category[i]] += ms;
        r.gpuTotal += ms;
    }
    if (s.endsFrame && r.haveCpu)
    {
        ProfWriteRow(s.frame, r);
        m_kProfRows.erase(s.frame);
    }
}

void VulkanDevice::ProfFrameEnd(int64_t iCpuFrameTicks)
{
    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    double fMs = 1000.0 / (double)kFreq.QuadPart;
    m_kProf.cpuFrameTicks = iCpuFrameTicks;
    m_kProf.lockWaitTicks = m_kMutex.m_iWaitTicks;
    m_kProf.loaderWaitTicks = m_aLoaderLockWaitTicks.exchange(0);
    m_kProf.stagingWaitTicks = m_aStagingWaitTicks.exchange(0);
    m_kProf.throttleTicks = m_aThrottleTicks.exchange(0);
    m_kProf.stagingFlushes = m_aStagingFlushes.exchange(0);
    m_kProf.shaderTicks += m_aProfShaderTicks.exchange(0);
    m_kProf.shadersCompiled += m_aProfShadersCompiled.exchange(0);
    m_kMutex.m_iWaitTicks = 0;
    if (m_kProf.pipelinesCreated || m_kProf.shadersCompiled)
    {
        double fCompileMs = (m_kProf.pipelineTicks + m_kProf.shaderTicks) * fMs;
        int iNoticeMs = ShaderNoticeMs();
        if (iNoticeMs > 0 && fCompileMs > iNoticeMs && ShaderNoticeAllowed())
        {
            bool bNew = !ShaderNoticeShowing();
            ShowShaderNotice();
            if (bNew)
                Log("Vulkan: shader notice shown: frame %llu waited %.0f ms for compiles",
                    (unsigned long long)m_uiPresents, fCompileMs);
        }
        static int s_iLogged;
        if (s_iLogged++ < 200)
            Log("Vulkan: render-thread compile in frame %llu: %u pipelines (%.2f ms), %u shaders (%.2f ms), frame %.2f ms",
                (unsigned long long)m_uiPresents, m_kProf.pipelinesCreated, m_kProf.pipelineTicks * fMs,
                m_kProf.shadersCompiled, m_kProf.shaderTicks * fMs, iCpuFrameTicks * fMs);
    }
    if (m_bProfile)
    {
        FrameRow& r = m_kProfRows[m_uiPresents];
        r.cpu = m_kProf;
        r.haveCpu = true;
        // Rows whose GPU half never arrives (a dropped submit) would pile up: keep the map small.
        if (m_kProfRows.size() > 64)
            m_kProfRows.erase(m_kProfRows.begin());
    }
    m_kProf = ProfCounters();
}

void VulkanDevice::ProfWriteRow(uint64_t uiFrame, FrameRow& r)
{
    g_aStatGpuUs += (int64_t)(r.gpuTotal * 1000.0);
    g_aStatGpuFrames++;
    {
        ProfileRow k;
        k.uiFrame = uiFrame;
        k.fGpuTotal = (float)r.gpuTotal;
        for (int i = 0; i < kProfCategories; i++)
            k.afGpu[i] = (float)r.gpu[i];
        std::lock_guard<std::mutex> kLock(m_kProfRingMutex);
        m_kProfRing.push_back(k);
        if (m_kProfRing.size() > 512)
            m_kProfRing.pop_front();
    }
    if (!m_pProfCsv)
        return;
    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    double fMs = 1000.0 / (double)kFreq.QuadPart;
    const ProfCounters& c = r.cpu;
    fprintf(m_pProfCsv,
            "%llu,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%u,%u,%u,%.3f,%u,%.3f,%u,%u,%llu,%.3f,%.3f,%.3f,%u,%.3f,%.3f,%.3f,"
            "%.0f,%u,%.3f,%.0f,%u,%.3f,%u,%u,%.3f,%.3f,%llu,%u,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%"
            ".3f,%.3f\n",
            (unsigned long long)uiFrame, c.cpuFrameTicks * fMs, r.gpuTotal, r.gpu[0], r.gpu[1], r.gpu[2], r.gpu[3],
            r.gpu[4], c.draws, c.pipelineBinds, c.pipelinesCreated, c.pipelineTicks * fMs, c.shadersCompiled,
            c.shaderTicks * fMs, c.samplerPushes, c.uboBinds, (unsigned long long)(c.uploadBytes >> 10),
            c.submitTicks * fMs, c.presentTicks * fMs, c.fenceTicks * fMs, c.readbacks, c.readbackTicks * fMs,
            c.lockWaitTicks * fMs, c.drawTicks * fMs, c.draws ? c.drawTicks * fMs * 1e6 / c.draws : 0.0, c.stateCalls,
            c.stateTicks * fMs, c.stateCalls ? c.stateTicks * fMs * 1e6 / c.stateCalls : 0.0, c.dedupedCalls,
            c.loaderWaitTicks * fMs, c.submits, c.stagingFlushes, c.stagingWaitTicks * fMs, c.throttleTicks * fMs,
            (unsigned long long)(c.ringBytes >> 10), c.ringOverflows, c.constTicks * fMs, c.flushWaitTicks * fMs,
            r.gpu[5], r.gpu[6], r.gpu[7], r.gpu[8], r.gpu[9], r.gpu[10], r.gpu[11], r.gpu[12], r.gpu[13], r.gpu[14],
            r.gpu[15]);
}

bool VulkanDevice::GetProfileRows(std::vector<ProfileRow>& kOut, const char* const** pppNames, int* piBuckets)
{
    if (!m_bProfile)
        return false;
    std::lock_guard<std::mutex> kLock(m_kProfRingMutex);
    kOut.assign(m_kProfRing.begin(), m_kProfRing.end());
    *pppNames = kCategoryNames;
    *piBuckets = kProfCategories;
    return true;
}

}  // namespace vk
}  // namespace rhi
