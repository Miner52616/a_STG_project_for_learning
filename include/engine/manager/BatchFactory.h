#pragma once
#include "engine/packages/BatchConfig.h"
#include <memory>

class BatchFactory
{
public:
    std::unique_ptr<Batch> create(BatchConfig* batchconfig);
};