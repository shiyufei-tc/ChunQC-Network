cmake_minimum_required(VERSION 3.25)
project(proxy_server LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE app_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/app/*.cpp")
add_library(app STATIC ${app_SRC})
target_include_directories(app PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

file(GLOB_RECURSE inbound_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/inbound/*.cpp")
add_library(inbound STATIC ${inbound_SRC})
target_include_directories(inbound PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

file(GLOB_RECURSE outbound_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/outbound/*.cpp")
add_library(outbound STATIC ${outbound_SRC})
target_include_directories(outbound PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

file(GLOB_RECURSE relay_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/relay/*.cpp")
add_library(relay STATIC ${relay_SRC})
target_include_directories(relay PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

file(GLOB_RECURSE session_SRC CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/session/*.cpp")
add_library(session STATIC ${session_SRC})
target_include_directories(session PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(run "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

target_link_libraries(run PRIVATE app)
target_link_libraries(run PRIVATE inbound)
target_link_libraries(run PRIVATE outbound)
target_link_libraries(run PRIVATE relay)
target_link_libraries(run PRIVATE session)