#include "engine/core/FrameLimiter.h"

FrameLimiter::FrameLimiter(double fps)
{
    period_=std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(1.0/fps));
    next_frame_=std::chrono::steady_clock::now()+period_;
}

void FrameLimiter::wait()
{
    //auto wakeup=next_frame_-std::chrono::microseconds(1500);
    //std::this_thread::sleep_until(wakeup);

    waiter_.waitUntil(next_frame_);
    
    /*
    // 最后1ms活跃等待
    while(std::chrono::steady_clock::now()<next_frame_)
    {
        //空循环等待
    }
        */
        

    next_frame_+=period_;

    //已经严重错过目标时间则重新建立时间基准，避免连续追赶
    auto now=std::chrono::steady_clock::now();

    if(now>=next_frame_)
    {
        next_frame_=now+period_;
    }
}

void FrameLimiter::resetFPS(double fps)
{
    period_=std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(1.0/fps));
    next_frame_=std::chrono::steady_clock::now()+period_;
}