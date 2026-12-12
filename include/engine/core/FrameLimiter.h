#include "engine/core/HighResolutionWaiter.h"
#include <chrono>
#include <thread>

class FrameLimiter
{
private:
    std::chrono::steady_clock::duration period_;
    std::chrono::steady_clock::time_point next_frame_;
    HighResolutionWaiter waiter_;

public:
    explicit FrameLimiter(double fps);
    void wait();
    void resetFPS(double fps);
};
