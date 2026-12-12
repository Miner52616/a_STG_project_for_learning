#pragma once

class EngineBatchConfig
{
public:
    void (*update_func_)(void* batch)=nullptr;
    int target_time_=1;
    int target_time2_=1;
    int target_time3_=1;
};