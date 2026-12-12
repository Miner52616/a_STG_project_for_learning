#include "engine/dll_port/DllRegisterLoader.h"
#include "sdk/ContentAPI.h"
#include "engine/core/LuaManager.h"
#include <windows.h>

DllRegisterLoader::DllRegisterLoader(LuaManager& lua,std::vector<ContentAPI>& dll_content_list):
    lua_(lua),dll_content_list_(dll_content_list)
{
    ;
}

void DllRegisterLoader::loadDll(const std::string& path)
{
    lua_.loadScript(path);
    std::cout<<"-------------------------------------"<<std::endl;
    std::cout<<"Dll Loading"<<std::endl;

    sol::table dll_table=lua_.lua()["dll"];
    int dll_tablesize=dll_table.size();
    std::cout<<"Dll num "<<dll_tablesize<<std::endl;
    for(int i=1;i<=dll_tablesize;i++)
    {
        std::cout<<"Load Dll "<<i<<std::endl;
        std::string dll_path=dll_table[i];
        HMODULE dll_handle=LoadLibraryA(dll_path.c_str());
        if(!dll_handle)
        {
            std::cerr<<"Failed to load Dll: "<<dll_path<<std::endl;
        }
        else
        {
            auto dll_register_func=reinterpret_cast<const ContentAPI*(*)()>(GetProcAddress(dll_handle,"getContentAPI"));
            if(!dll_register_func)
            {
                std::cerr<<"Failed to get register function from Dll: "<<dll_path<<std::endl;
            }
            else
            {
                const ContentAPI* content_api=dll_register_func();
                if(content_api)
                {
                    dll_content_list_.push_back(*content_api);
                }
            }
        }
    }
    std::cout<<"Dll Successfully Loaded"<<std::endl;
    std::cout<<"-------------------------------------"<<std::endl;
}