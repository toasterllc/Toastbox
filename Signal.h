#pragma once
#include <mutex>
#include <condition_variable>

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
    void wait_for(std::unique_lock<std::mutex>& lock, T_Duration dur, T_Cond cond) {
        _cv.wait_for(lock, dur, [&] {
            if (_stop) throw Stop();
            return cond();
        });
    }
    
    template<typename T_TimePoint, typename T_Cond>
    void wait_until(std::unique_lock<std::mutex>& lock, T_TimePoint deadline, T_Cond cond) {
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
    auto wait_for(T_Duration dur, T_Cond cond) {
        auto l = std::unique_lock(_lock);
        wait_for(l, dur, cond);
        return l;
    }
    
    template<typename T_TimePoint, typename T_Cond>
    auto wait_until(T_TimePoint deadline, T_Cond cond) {
        auto l = std::unique_lock(_lock);
        wait_until(l, deadline, cond);
        return l;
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

} // namespace Toastbox
