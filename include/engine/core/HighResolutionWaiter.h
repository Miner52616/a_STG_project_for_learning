
#include <chrono>
#include <thread>

class HighResolutionWaiter
{
private:
    void* timer_=nullptr;
    std::chrono::microseconds spin_time_;

public:
    HighResolutionWaiter(std::chrono::microseconds spinTime=std::chrono::microseconds(500));
    ~HighResolutionWaiter();
    void waitUntil(std::chrono::steady_clock::time_point deadline);
};
