#pragma once
#include <string>
#include <vector>

class ContentAPI;

class LuaManager;

class DllRegisterLoader
{
private:
    LuaManager& lua_;
    std::vector<ContentAPI>& dll_content_list_;

public:
    DllRegisterLoader(LuaManager& lua,std::vector<ContentAPI>& dll_content_list);
    void loadDll(const std::string& path);
};