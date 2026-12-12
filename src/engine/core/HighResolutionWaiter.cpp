#include <Windows.h>
#include "engine/core/HighResolutionWaiter.h"

HighResolutionWaiter::HighResolutionWaiter(std::chrono::microseconds spinTime):
    spin_time_(spinTime)
{
    timer_=CreateWaitableTimerExW
    (
        nullptr,
        nullptr,
        CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
        TIMER_ALL_ACCESS
    );
}

HighResolutionWaiter::~HighResolutionWaiter()
{
    if(timer_)
    {
        CloseHandle(timer_);
    }
}

void HighResolutionWaiter::waitUntil(std::chrono::steady_clock::time_point deadline)
{
    // 留出最后一段时间进行主动等待
    auto sleepDeadline=deadline-spin_time_;

    auto now=std::chrono::steady_clock::now();

    if(timer_&&now<sleepDeadline)
    {
        auto remaining=std::chrono::duration_cast<std::chrono::nanoseconds>(sleepDeadline-now).count();

        LARGE_INTEGER dueTime;

        //负数代表相对时间，单位为100ns
        dueTime.QuadPart=-((remaining+99)/100);

        if
        (
            SetWaitableTimer
            (
                timer_,
                &dueTime,
                0,
                nullptr,
                nullptr,
                FALSE
            )
        )
        {
            WaitForSingleObject(timer_, INFINITE);
        }
    }

    //主动等待
    while(std::chrono::steady_clock::now()<deadline)
    {

    }
}