// The event ring (DevTools.h). Writers claim a slot with one atomic add and publish it with a release store of its
// sequence number; readers copy a slot and keep it only if the sequence number is the same before and after, so a
// writer never waits for a reader and a torn read is dropped instead of returned.
#include "DevTools/DevTools.h"

#include <atomic>
#include <chrono>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace devtools
{
namespace
{
const int kRingSize = 4096;   // a power of two

struct Slot
{
    std::atomic<uint64_t> seq;   // 0 = being written; else the event's 1-based sequence number
    double fTime;
    uint64_t uiFrame;
    int iType;
    char acText[240];
};

Slot s_akRing[kRingSize];
std::atomic<uint64_t> s_uiNext{0};
std::atomic<uint64_t> s_uiFrame{0};
std::atomic<uint64_t> s_auiLastFrame[EV_COUNT];
const std::chrono::steady_clock::time_point s_kStart = std::chrono::steady_clock::now();

const char* const kapNames[EV_COUNT] = {"load", "setting",    "shader",  "pipeline",
                                        "cell", "validation", "warning", "command", "combat",
                                        "coop"};
}  // namespace

const char* EventTypeName(int aiType) { return aiType >= 0 && aiType < EV_COUNT ? kapNames[aiType] : nullptr; }

double Now() { return std::chrono::duration<double>(std::chrono::steady_clock::now() - s_kStart).count(); }

void SetFrame(uint64_t auiFrame) { s_uiFrame.store(auiFrame, std::memory_order_relaxed); }

uint64_t GetFrame() { return s_uiFrame.load(std::memory_order_relaxed); }

void Event(EventType aeType, const char* apFormat, ...)
{
    uint64_t uiSeq = s_uiNext.fetch_add(1, std::memory_order_relaxed) + 1;
    Slot& s = s_akRing[(uiSeq - 1) & (kRingSize - 1)];
    s.seq.store(0, std::memory_order_relaxed);
    std::atomic_thread_fence(std::memory_order_release);
    s.fTime = Now();
    s.uiFrame = GetFrame();
    s.iType = aeType;
    va_list kArgs;
    va_start(kArgs, apFormat);
    vsnprintf(s.acText, sizeof(s.acText), apFormat, kArgs);
    va_end(kArgs);
    s.seq.store(uiSeq, std::memory_order_release);
    if (aeType >= 0 && aeType < EV_COUNT)
        s_auiLastFrame[aeType].store(s.uiFrame ? s.uiFrame : 1, std::memory_order_relaxed);
}

uint64_t LastEventFrame(EventType aeType)
{
    return aeType >= 0 && aeType < EV_COUNT ? s_auiLastFrame[aeType].load(std::memory_order_relaxed) : 0;
}

int ReadEvents(uint64_t auiAfter, EventRecord* apOut, int aiMax, uint64_t* apDropped)
{
    uint64_t uiLast = s_uiNext.load(std::memory_order_acquire);
    uint64_t uiFirst = uiLast > (uint64_t)kRingSize ? uiLast - kRingSize + 1 : 1;
    uint64_t uiDropped = 0;
    if (auiAfter + 1 < uiFirst)
    {
        uiDropped = uiFirst - (auiAfter + 1);
        auiAfter = uiFirst - 1;
    }
    int n = 0;
    for (uint64_t q = auiAfter + 1; q <= uiLast && n < aiMax; q++)
    {
        const Slot& s = s_akRing[(q - 1) & (kRingSize - 1)];
        uint64_t uiSeq = s.seq.load(std::memory_order_acquire);
        if (uiSeq < q)
            break;   // still being written: stop here, so the caller's next read (after the last returned) gets it
        if (uiSeq != q)
        {
            uiDropped++;   // overwritten meanwhile
            continue;
        }
        EventRecord& r = apOut[n];
        r.uiSeq = q;
        r.fTime = s.fTime;
        r.uiFrame = s.uiFrame;
        r.iType = s.iType;
        memcpy(r.acText, s.acText, sizeof(r.acText));
        r.acText[sizeof(r.acText) - 1] = 0;
        std::atomic_thread_fence(std::memory_order_acquire);
        if (s.seq.load(std::memory_order_relaxed) != q)
        {
            uiDropped++;
            continue;
        }
        n++;
    }
    if (apDropped)
        *apDropped = uiDropped;
    return n;
}
}  // namespace devtools
