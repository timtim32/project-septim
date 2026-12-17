// Shader reload (vibctl reload-shaders and the DevTools file watcher; docs/live-control.md "Shader reload"). On the
// worker, in stream order: the shader files are read again (shaders::Reload), and what was built from a changed one is
// let go, so it is built again from the new text when next drawn:
// - a pass's pipelines and shader modules (post, SSAO, contact shadows, height fog, sun shafts, SSR, volumetrics,
//   the depth pyramid and debug views, the overlay); its layouts, samplers and images stay;
// - the replacement shaders, rebuilt at once for every engine shader that has one (RebuildReplacements).
// Pipelines and modules are freed through Defer, once the frames that use them are done. A source that no longer
// compiles keeps its previous text (CompileWithPreviousSources). The draw/ sources go into every translated engine
// shader: those need a restart.
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/ShaderSources.h"
#include "DevTools/DevTools.h"

#include <set>
#include <string.h>

namespace rhi
{
namespace vk
{

void VulkanDevice::ReloadShaders()
{
    Emit([this]() { W_ReloadShaders(); });
}

void VulkanDevice::ReleasePassShaders(const std::string& kGroup, int& iReleased)
{
    VkDevice hDev = m_hDevice;
    auto Pipe = [&](VkPipeline& h) {
        if (!h)
            return;
        VkPipeline x = h;
        Defer([hDev, x]() { vkDestroyPipeline(hDev, x, 0); });
        if (m_hLastKeyPipeline == x)
            m_hLastKeyPipeline = VK_NULL_HANDLE;
        h = VK_NULL_HANDLE;
    };
    auto Mod = [&](VkShaderModule& h) {
        if (!h)
            return;
        VkShaderModule x = h;
        Defer([hDev, x]() { vkDestroyShaderModule(hDev, x, 0); });
        h = VK_NULL_HANDLE;
    };
    auto Pipes = [&](auto& kMap) {
        for (auto& e : kMap)
            Pipe(e.second);
        kMap.clear();
    };
    iReleased++;
    if (kGroup == "post")
    {
        Pipes(m_kPostPipes);
        for (auto& e : m_kPostPS)
            Mod(e.second);
        m_kPostPS.clear();
        Mod(m_hPostVS);
    }
    else if (kGroup == "ssao")
    {
        Pipes(m_kGtaoComposite);
        Pipe(m_hGtaoMainPipe);
        Pipe(m_hGtaoDenoisePipe);
        Mod(m_hGtaoCompositePS);
    }
    else if (kGroup == "contactshadows")
    {
        for (auto& e : m_kCsMarch)
            Pipe(e.hPipe);
        m_kCsMarch.clear();
        Pipes(m_kCsComposite);
        Mod(m_hCsCompositePS);
    }
    else if (kGroup == "heightfog")
    {
        Pipes(m_kHfPipelines);
        Mod(m_hHfPS);
    }
    else if (kGroup == "sunshafts")
    {
        Pipes(m_kShAddPipes);
        Pipe(m_hShMaskPipe);
        Pipe(m_hShBlurPipe);
        Mod(m_hShMaskPS);
        Mod(m_hShBlurPS);
        Mod(m_hShAddPS);
    }
    else if (kGroup == "ssr")
    {
        Pipes(m_kSsrCompositePipes);
        Pipes(m_kSsrOverlayPipes);
        Pipe(m_hSsrMarchPipe);
        Pipe(m_hSsrPyrFirstPipe);
        Mod(m_hSsrMarchPS);
        Mod(m_hSsrCompositePS);
        Mod(m_hSsrOverlayPS);
    }
    else if (kGroup == "volumetric")
    {
        Pipe(m_hVolInjectPipe);
        Pipe(m_hVolTemporalPipe);
        Pipe(m_hVolIntegratePipe);
        Pipes(m_kVolApplyPipelines);
        Mod(m_hVolApplyPS);
    }
    else if (kGroup == "framedata")
    {
        Pipes(m_kDbgPipelines);
        Pipe(m_hPyrFirstPipe);
        Pipe(m_hPyrDownPipe);
        Mod(m_hDbgVS);
        Mod(m_ahDbgPS[0]);
        Mod(m_ahDbgPS[1]);
    }
    else if (kGroup == "overlay")
    {
        Pipes(m_kOvPipelines);
        Mod(m_hOvVS);
        Mod(m_hOvPS);
    }
    else
        iReleased--;
}

void VulkanDevice::W_ReloadShaders()
{
    int64_t t0 = Ticks();
    std::vector<std::string> kChanged = shaders::Reload();
    ShaderReloadReport r = {};
    std::set<std::string> kGroups;
    std::string kNames, kRestart;
    for (const std::string& k : kChanged)
    {
        std::string kGroup = k.substr(0, k.find('/'));
        kNames += (kNames.empty() ? "" : " ") + k;
        if (kGroup == "draw")
            kRestart += (kRestart.empty() ? "" : " ") + k;
        else if (k == "ssao/vs")
        {
            // The full-screen vertex shader of the AO-style passes: their pipelines were all built with it.
            for (const char* p : {"ssao", "contactshadows", "heightfog", "sunshafts", "ssr", "volumetric"})
                kGroups.insert(p);
            VkDevice hDev = m_hDevice;
            if (VkShaderModule h = m_hAOVS)
                Defer([hDev, h]() { vkDestroyShaderModule(hDev, h, 0); });
            m_hAOVS = VK_NULL_HANDLE;
        }
        else
            kGroups.insert(kGroup);
    }
    int iPasses = 0;
    for (const std::string& g : kGroups)
        if (g != "replacement")
            ReleasePassShaders(g, iPasses);
    int iRepl = kGroups.count("replacement") ? RebuildReplacements() : 0;
    // The engine's next draw binds its own pipeline, descriptors and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;

    LARGE_INTEGER kFreq;
    QueryPerformanceFrequency(&kFreq);
    r.uiFiles = (uint32_t)kChanged.size();
    r.uiPasses = (uint32_t)iPasses;
    r.uiReplacements = (uint32_t)iRepl;
    r.fMs = (float)((double)(Ticks() - t0) * 1000.0 / (double)kFreq.QuadPart);
    snprintf(r.acFiles, sizeof(r.acFiles), "%s", kNames.c_str());
    snprintf(r.acRestart, sizeof(r.acRestart), "%s", kRestart.c_str());
    if (!kChanged.empty())
    {
        devtools::Event(devtools::EV_SHADER, "reloaded %s: %d passes, %d replacements, %.1f ms%s%s", kNames.c_str(),
                        iPasses, iRepl, r.fMs, kRestart.empty() ? "" : "; needs a restart: ", kRestart.c_str());
        Log("RHI: shader reload: %s (%d passes, %d replacements, %.1f ms)", kNames.c_str(), iPasses, iRepl, r.fMs);
    }
    ShaderReloadDone(r);
}

}  // namespace vk
}  // namespace rhi
