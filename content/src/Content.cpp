#include "sdk/ContentAPI.h"
#include "DLLSpells.h"

void registerBehavior(const EngineRegisterAPI* engineAPI)
{
    DLLNonSpell2::registerBehavior(engineAPI);
}

extern "C"
{
    __declspec(dllexport)
    const ContentAPI* getContentAPI()
    {
        static ContentAPI contentAPI;
        contentAPI.registerBehavior_=registerBehavior;
        return &contentAPI;
    }
}