// Click Between Prisms - input precision mod for PrismLoader.
//
// Concept credit: this is an independent implementation of the same idea
// popularized by theyareonit's "Click-Between-Frames" mod
// (https://github.com/theyareonit/Click-Between-Frames), and later shipped
// officially by RobTop as "Click Between Steps" in GD 2.208 (Jan 2026).
// No code from either was copied -- this was written from scratch against
// PrismLoader's own SDK -- but the underlying technique (timestamp input
// independently of the render frame, then apply it at the correct physics
// step) is the same one they popularized and RobTop later validated as a
// legitimate, leaderboard-accepted feature.
//
// If your target GD version already has native "Click Between Steps"
// (2.208+), players should just use that instead -- this mod exists for
// older versions or private servers that haven't picked up 2.208 yet.
//
// STATUS: the input-timestamping half of this (InputTimer) is fully
// functional today, independent of any GD internals. The half that
// consumes those timestamps and applies them at the correct physics step
// needs PlayLayer's physics-step function resolved for your GD build --
// left as a clearly marked integration point below, for the same reason
// as prism-tools: guessing an address wrong here doesn't just fail to
// work, it can corrupt game state.

#include <Prism/Mod.hpp>
#include <Prism/Log.hpp>

#include "InputTimer.hpp"

namespace {
cbp::InputTimer g_inputTimer;
}

// ---------------------------------------------------------------------------
// TODO: physics-step integration
// ---------------------------------------------------------------------------
// Once you've resolved PlayLayer's per-physics-step function (the thing GD
// calls up to 240x/sec to advance the simulation), hook it and, at the top
// of each call:
//
//   auto events = g_inputTimer.drainEvents();
//   for (auto& e : events) {
//       // Figure out which physics step `e.timestampNs` actually falls
//       // into (you'll need the step's start/end timestamps, which the
//       // hook has access to since it's called once per step), then
//       // apply e.pressed as if it happened exactly there, instead of
//       // at whatever step is currently executing when this hook fires.
//   }
//
// This is the actual "click between frames" part -- the InputTimer just
// gets you an accurate timestamp; this is what makes the physics engine
// honor it at the right moment instead of the next-polled moment.

class ClickBetweenPrismsMod : public prism::Mod {
public:
    prism::ModInfo getInfo() const override {
        return {
            .id          = "click-between-prisms",
            .name        = "Click Between Prisms",
            .version     = "0.1.0",
            .author      = "YourName",
            .description = "Frame-independent input timestamping for precise click timing.",
        };
    }

    void onLoad() override {
        PRISM_MOD_LOG(Info, "Click Between Prisms loading...");
        g_inputTimer.start();
        PRISM_MOD_LOG(Info, "Input timer running. Physics-step integration is still a TODO -- see main.cpp.");
    }

    void onUnload() override {
        g_inputTimer.stop();
        PRISM_MOD_LOG(Info, "Click Between Prisms unloaded.");
    }
};

PRISM_MOD(ClickBetweenPrismsMod)
