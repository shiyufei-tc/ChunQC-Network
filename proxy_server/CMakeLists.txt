cmake_minimum_required(VERSION 3.25)

project(proxy_server LANGUAGES CXX)

# C++ 标准配置
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 第三方依赖
find_package(spdlog REQUIRED)

# 项目模块
set(MODULES
    app
    inbound
    outbound
    relay
    session
    server
    logger
)

# 批量创建静态库
foreach(MODULE IN LISTS MODULES)

    file(GLOB_RECURSE MODULE_SRC CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/${MODULE}/*.cpp"
    )

    add_library(${MODULE} STATIC ${MODULE_SRC})

    target_include_directories(${MODULE} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )

endforeach()

# 模块的第三方依赖
target_link_libraries(logger PRIVATE
    spdlog::spdlog
)

# 主程序
add_executable(run src/main.cpp)

# 链接项目模块
target_link_libraries(run PRIVATE
    ${MODULES}
)

