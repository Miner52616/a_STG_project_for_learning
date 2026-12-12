
cmake_minimum_required(VERSION 3.21)

project(SFMLGame)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_PREFIX_PATH "C:/msys64/mingw64")

# ======================
# ccache
# ======================

find_program(CCACHE_PROGRAM ccache HINTS "${CMAKE_PREFIX_PATH}/bin")

if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER
        ${CMAKE_COMMAND} -E env CCACHE_SLOPPINESS=time_macros ${CCACHE_PROGRAM})
endif()

# ======================
# 路径
# ======================

set(ENGINE_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")
set(SDK_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")
set(CONTENT_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/content/include")

set(ENGINE_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/engine")
set(SDK_SOURCE_DIR "${CMAKE_SOURCE_DIR}/src/sdk")
set(CONTENT_SOURCE_DIR "${CMAKE_SOURCE_DIR}/content/src")

# ======================
# 收集源文件
# ======================

file(GLOB_RECURSE ENGINE_SOURCES
    "${ENGINE_SOURCE_DIR}/*.cpp"
)

file(GLOB_RECURSE SDK_SOURCES
    "${SDK_SOURCE_DIR}/*.cpp"
)

file(GLOB_RECURSE CONTENT_SOURCES
    "${CONTENT_SOURCE_DIR}/*.cpp"
)

# ======================
# 第三方依赖
# ======================

set(SFML_DIR "C:/msys64/mingw64/lib/cmake/SFML")

find_package(SFML 3 REQUIRED COMPONENTS
    Graphics Window System
)

set(LUA_INCLUDE_DIR "C:/msys64/mingw64/include")
set(LUA_LIBRARY "C:/msys64/mingw64/lib/liblua.dll.a")

# ======================
# Engine.exe
# ======================

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
    "${CMAKE_SOURCE_DIR}"
)

add_executable(main
    ${ENGINE_SOURCES}
    ${SDK_SOURCES}
)

target_include_directories(main PRIVATE
    "${ENGINE_INCLUDE_DIR}"
    "${SDK_INCLUDE_DIR}"
    "${LUA_INCLUDE_DIR}"
    "${CONTENT_INCLUDE_DIR}"
)

target_link_libraries(main PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ${LUA_LIBRARY}
)

# ======================
# Content.dll
# ======================

add_library(Content SHARED
    ${CONTENT_SOURCES}
    ${SDK_SOURCES}
)

target_include_directories(Content PRIVATE
    "${SDK_INCLUDE_DIR}"
    "${LUA_INCLUDE_DIR}"
    "${CONTENT_INCLUDE_DIR}"
)

target_link_libraries(Content PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    ${LUA_LIBRARY}
)

# 去掉 MinGW 默认的 lib 前缀
set_target_properties(Content PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Content"
)

# ======================
# MinGW 大对象支持
# ======================

if(MINGW)
    target_compile_options(main PRIVATE -Wa,-mbig-obj)
    target_compile_options(Content PRIVATE -Wa,-mbig-obj)
endif()

# ======================
# 输出路径
# ======================

set_target_properties(Content PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/content/bin"
)

add_dependencies(main Content)