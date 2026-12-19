#pragma once
#include <mutex>
#include <condition_variable>
#include <thread>

namespace Toastbox {

struct Signal {
    struct Stop : std::exception {};
    
    template<typename T_Cond>
    void wait(std::unique_lock<std::mutex>& lock, T_Cond cond) {
        _cv.wait(lock, [&] {
            if (_stop) throw Stop();
            return cond();
        });
    }
    
    template<typename T_Duration, typename T_Cond>
    void waitFor(std::unique_lock<std::mutex>& lock, T_Duration dur, T_Cond cond) {
        _cv.wait_for(lock, dur, [&] {
            if (_stop) throw Stop();
            return cond();
        });
    }
    
    template<typename T_TimePoint, typename T_Cond>
    void waitUntil(std::unique_lock<std::mutex>& lock, T_TimePoint deadline, T_Cond cond) {
        _cv.wait_until(lock, deadline, [&] {
            if (_stop) throw Stop();
            return cond();
        });
    }
    
    template<typename T_Cond>
    auto wait(T_Cond cond) {
        auto l = std::unique_lock(_lock);
        wait(l, cond);
        return l;
    }
    
    template<typename T_Duration, typename T_Cond>
    auto waitFor(T_Duration dur, T_Cond cond) {
        auto l = std::unique_lock(_lock);
        waitFor(l, dur, cond);
        return l;
    }
    
    template<typename T_TimePoint, typename T_Cond>
    auto waitUntil(T_TimePoint deadline, T_Cond cond) {
        auto l = std::unique_lock(_lock);
        waitUntil(l, deadline, cond);
        return l;
    }
    
    template<typename T_Duration>
    void sleepFor(std::unique_lock<std::mutex>& lock, T_Duration dur) {
        waitFor(lock, dur, [] { return false; });
    }
    
    template<typename T_TimePoint>
    void sleepUntil(std::unique_lock<std::mutex>& lock, T_TimePoint deadline) {
        waitUntil(lock, deadline, [] { return false; });
    }
    
    template<typename T_Duration>
    void sleepFor(T_Duration dur) {
        auto l = std::unique_lock(_lock);
        sleepFor(l, dur);
    }
    
    template<typename T_TimePoint>
    void sleepUntil(T_TimePoint deadline) {
        auto l = std::unique_lock(_lock);
        sleepUntil(l, deadline);
    }
    
    std::unique_lock<std::mutex> lock() {
        auto l = std::unique_lock(_lock);
        if (_stop) throw Stop();
        return l;
    }
    
    void signalOne() { _cv.notify_one(); }
    void signalAll() { _cv.notify_all(); }
    
    void stop(const std::unique_lock<std::mutex>& lock, bool x=true) {
        assert((bool)lock);
        _stop = x;
        _cv.notify_all();
    }
    
    void stop(bool x=true) {
        stop(std::unique_lock(_lock), x);
    }
    
    std::mutex _lock;
    std::condition_variable _cv;
    bool _stop = false;
};

// Thread: Signal + jthread
// ~Thread(): stops the signal and joins thread
struct Thread {
    Signal signal;
    std::jthread thread;
    
    template<typename Fn>
    Thread(Fn&& fn) : thread(std::forward<Fn>(fn)) {}
    
    template<typename Fn, typename... Args>
    Thread(Fn&& fn, Args&&... args)
        : thread(
            std::forward<Fn>(fn),
            std::ref(signal),
            std::forward<Args>(args)...
        ) {}
    
    ~Thread() {
        signal.stop();
        // <-- thread dtor waits for thread to exit
    }
    
    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;
    
    Thread(Thread&&) = delete;
    Thread& operator=(Thread&&) = delete;
};

} // namespace Toastbox
