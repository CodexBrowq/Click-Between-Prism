#include "InputTimer.hpp"

namespace cbp {

namespace {

uint64_t nowNs() {
    static LARGE_INTEGER freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    return static_cast<uint64_t>(
        (static_cast<double>(counter.QuadPart) / freq.QuadPart) * 1e9);
}

DWORD WINAPI threadEntry(LPVOID param) {
    reinterpret_cast<InputTimer*>(param)->pollLoop();
    return 0;
}

} // namespace

void InputTimer::pollLoop() {
    m_keyState.assign(m_watchedKeys.size(), false);

    // Poll far faster than any realistic display refresh rate. This is the
    // whole point: catch the click the instant it happens, not whenever the
    // render thread next asks.
    constexpr double kPollIntervalUs = 200.0; // ~5000 Hz

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    while (m_running.load(std::memory_order_relaxed)) {
        {
            std::lock_guard<std::mutex> lock(m_mutex);
            uint64_t ts = nowNs();
            for (size_t i = 0; i < m_watchedKeys.size(); ++i) {
                bool down = (GetAsyncKeyState(m_watchedKeys[i]) & 0x8000) != 0;
                if (down != m_keyState[i]) {
                    m_events.push_back(InputEvent{ts, m_watchedKeys[i], down});
                    m_keyState[i] = down;
                }
            }
        }

        // Short spin-wait for sub-millisecond timing accuracy. Trades CPU
        // for precision -- the same tradeoff the original CBF mod and
        // RobTop's own CBS implementation both make.
        LARGE_INTEGER start;
        QueryPerformanceCounter(&start);
        while (true) {
            LARGE_INTEGER now;
            QueryPerformanceCounter(&now);
            double elapsedUs =
                (static_cast<double>(now.QuadPart - start.QuadPart) / freq.QuadPart) * 1e6;
            if (elapsedUs >= kPollIntervalUs) break;
        }
    }
}

void InputTimer::start() {
    if (m_running.exchange(true)) return;
    m_threadHandle = CreateThread(nullptr, 0, threadEntry, this, 0, nullptr);
}

void InputTimer::stop() {
    if (!m_running.exchange(false)) return;
    if (m_threadHandle) {
        WaitForSingleObject(static_cast<HANDLE>(m_threadHandle), 1000);
        CloseHandle(static_cast<HANDLE>(m_threadHandle));
        m_threadHandle = nullptr;
    }
}

std::deque<InputEvent> InputTimer::drainEvents() {
    std::lock_guard<std::mutex> lock(m_mutex);
    std::deque<InputEvent> out;
    out.swap(m_events);
    return out;
}

void InputTimer::setWatchedKeys(std::vector<int> keys) {
    std::lock_guard<std::mutex> lock(m_mutex);
    m_watchedKeys = std::move(keys);
    m_keyState.assign(m_watchedKeys.size(), false);
}

} // namespace cbp
