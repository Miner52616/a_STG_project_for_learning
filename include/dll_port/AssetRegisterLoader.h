#pragma once
#include <string>

class LuaManager;
class AssetsResource;

class AssetRegisterLoader
{
private:
    LuaManager& lua_;
    AssetsResource& assets_resource_;

public:
    AssetRegisterLoader(LuaManager& lua,AssetsResource& assets_resource);
    void loadAssets(const std::string& path);
};