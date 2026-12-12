#include "engine/dll_port/AssetRegisterLoader.h"
#include "engine/core/LuaManager.h"
#include "engine/packages/AssetsResource.h"
#include <iostream>

AssetRegisterLoader::AssetRegisterLoader(LuaManager& lua,AssetsResource& assets_resource):
    lua_(lua),
    assets_resource_(assets_resource)
{
    ;
}

void AssetRegisterLoader::loadAssets(const std::string& path)
{
    lua_.loadScript(path);
    std::cout<<"-------------------------------------"<<std::endl;
    std::cout<<"Asset Loading"<<std::endl;

    sol::table assettable=lua_.lua()["assettable"];
    int assettablesize=assettable.size();
    std::cout<<"asset num "<<assettablesize<<std::endl;
    for(int i=1;i<=assettablesize;i++)
    {
        std::cout<<"Load Asset "<<i<<std::endl;
        sol::table assetscript=assettable[i];
        std::string name=assetscript["name"];
        std::string path=assetscript["path"];

        assets_resource_.registerTexture(name,path);
    }
    std::cout<<"Asset Successfully Loaded"<<std::endl;
    std::cout<<"-------------------------------------"<<std::endl;
}