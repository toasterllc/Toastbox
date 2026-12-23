#pragma once
#include <mutex>
#include <condition_variable>
#include <thread>
#include "Signal.h"

namespace Toastbox {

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
