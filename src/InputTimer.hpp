#pragma once
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <deque>
#include <mutex>
#include <vector>

namespace cbp {

// A single edge-triggered input event with a high-resolution timestamp,
// independent of whatever frame the game happens to be rendering when it
// gets consumed.
struct InputEvent {
    uint64_t timestampNs; // QueryPerformanceCounter-derived, nanoseconds
    int      virtualKey;
    bool     pressed;     // true = key down, false = key up
};

// Runs a dedicated high-frequency polling thread (independent of the
// game's render loop) and timestamps button transitions the moment they're
// observed, rather than waiting for the next rendered/physics frame to
// ask "is this key down right now?". The physics-step hook (see main.cpp)
// then decides which physics step each timestamped event actually belongs
// to, instead of rounding to whichever frame happened to be current when
// polled.
class InputTimer {
public:
    // Starts the polling thread. Safe to call once from onLoad.
    void start();

    // Signals the thread to stop and joins it. Call from onUnload.
    void stop();

    // Pops all events queued since the last call, oldest first. Intended
    // to be drained once per physics step once wired into the real hook.
    std::deque<InputEvent> drainEvents();

    // Which virtual-key codes to watch. Defaults to a few common GD binds;
    // extend once you've got real keybind config wired up.
    void setWatchedKeys(std::vector<int> keys);

    // Public so the free-function thread entry point can call it; not
    // intended to be called directly otherwise.
    void pollLoop();

private:
    std::atomic<bool> m_running{false};
    void*             m_threadHandle = nullptr;

    std::mutex             m_mutex;
    std::deque<InputEvent> m_events;

    std::vector<int> m_watchedKeys{VK_SPACE, VK_UP, VK_LBUTTON};
    std::vector<bool> m_keyState; // last observed state per watched key
};

} // namespace cbp
