#include "engine/packages/BatchConfig.h"

BatchConfig::BatchConfig(EngineBatchConfig batchconfig):
    target_time_(batchconfig.target_time_),
    target_time2_(batchconfig.target_time2_),
    target_time3_(batchconfig.target_time3_)
{
    if(batchconfig.update_func_)
    {
        update_func_=reinterpret_cast<void(*)(Batch*)>(batchconfig.update_func_);
    }
}