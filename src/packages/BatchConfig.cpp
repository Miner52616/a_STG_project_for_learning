#include "Packages/BatchConfig.h"

BatchConfig::BatchConfig(EngineBatchConfig batchconfig):
    update_func_(reinterpret_cast<void(*)(Batch*)>(batchconfig.update_func_)),
    target_time_(batchconfig.target_time_),
    target_time2_(batchconfig.target_time2_),
    target_time3_(batchconfig.target_time3_)
{
    ;
}