cmake_minimum_required(VERSION 3.25)

project(proxy_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
find_package(Boost CONFIG REQUIRED)
find_package(spdlog REQUIRED)

set(NETWORK_MODULES
    server
    inbound
    outbound
    session
    relay
)
set(MODULES app logger ${NETWORK_MODULES})

foreach(MODULE IN LISTS MODULES)
    file(GLOB_RECURSE MODULE_SRC CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/${MODULE}/*.cpp"
    )

    add_library(${MODULE} STATIC ${MODULE_SRC})

    target_include_directories(${MODULE} PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    )
endforeach()

target_link_libraries(logger PUBLIC spdlog::spdlog)

foreach(MODULE IN LISTS NETWORK_MODULES)
    target_link_libraries(${MODULE}
        PUBLIC Boost::headers Threads::Threads
        PRIVATE logger
    )
endforeach()

target_link_libraries(server PUBLIC inbound)
target_link_libraries(inbound PRIVATE session)
target_link_libraries(session PRIVATE outbound relay)

target_link_libraries(app
    PUBLIC server
    PRIVATE logger
)

add_executable(run src/main.cpp)
target_link_libraries(run PRIVATE app)
