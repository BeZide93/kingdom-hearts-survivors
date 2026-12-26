#include "kingdomapi.hpp"
#include "run.hpp"

namespace {
using Pad = YS::HARDPAD;

struct Survivors {
    static constexpr auto name = "Survivors";
    static constexpr auto modifier = Pad::R3;
    kh::Run run;
    int minutes = 20;
    bool lobby{};

    bool bind() {
        minutes = std::clamp(kapi::option("Minutes", 20), 1, 20);
        return KAPI_LINKSYMBOL(YS::OBJENTRY::Get);
    }
    void reset() {
        if (run.running()) kapi::log("timer interrupted");
        run = kh::Run{};
        lobby = false;
    }
    void probe() {
        for (int id : {301, 302, 303, 120})
            kapi::log("object=%d entry=%d", id, YS::OBJENTRY::Get(id) != nullptr);
    }
    void step(int world, int room, unsigned tap, int dt) {
        if (tap & Pad::UP) {
            if (run.running() || lobby) {
                reset();
                kapi::info("Survivors preview closed");
            } else if (world == 4 && (room == 2 || room == 17)) {
                lobby = true;
                kapi::info("Survivors preview   %d min\nDown starts timer only", minutes);
            } else kapi::info("Survivors preview   Visit The Great Maw");
            return;
        }
        if (lobby && (tap & Pad::DOWN)) {
            lobby = false;
            run.begin(GetTickCount(), minutes, kh::Meta{});
            kapi::info("Timer started   No spawns");
            return;
        }
        if (!run.running()) return;
        run.advance(dt);
        if (run.phase == kh::Phase::Victory) {
            kapi::info("Timer complete");
            reset();
        } else if (tap & Pad::DOWN) {
            int seconds = (run.duration - run.elapsed + 999) / 1000;
            kapi::info("Preview   %d:%02d\nPlanned object %d", seconds / 60,
                       seconds % 60, run.pending().object);
        }
    }
};

Survivors mod;
kapi::Session session;
}

extern "C" {
__declspec(dllexport) int KAPI_TargetGame = 2;
__declspec(dllexport) int KAPI_MinimumVersion = 2;
__declspec(dllexport) int KAPI_Priority = 1;
__declspec(dllexport) const char* KAPI_BinaryLabels = "BeZide93.Survivors";

__declspec(dllexport) bool KAPI_Initialize(const char* root) {
    session.start(root, mod);
    // Host 2215153 unloads a rejected binary but retains its Execute pointer.
    // Keep diagnostics loaded and the callback inert if a binding is missing.
    return true;
}

__declspec(dllexport) void KAPI_Execute() {
    if (!kapi::ready) return;
    __try { session.tick(mod); }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        kapi::ready = false;
        kapi::log("disabled after callback fault %08lx", GetExceptionCode());
    }
}
}
