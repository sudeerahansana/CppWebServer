cmake_minimum_required(VERSION 3.20)
project(WebServer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically collect .cpp files as you add them
file(GLOB WS_SOCKET_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Networking/Sockets/*.cpp"
)

# file(GLOB WS_SERVER_SOURCES CONFIGURE_DEPENDS
#     "${CMAKE_CURRENT_SOURCE_DIR}/src/Networking/Server/*.cpp"
# )

# 1. Sockets target (can be used on its own)
add_library(ws_sockets STATIC ${WS_SOCKET_SOURCES})
add_library(WebServer::Sockets ALIAS ws_sockets)
target_include_directories(ws_sockets
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/Networking/Sockets"
)

if(WIN32)
    target_link_libraries(ws_sockets PUBLIC ws2_32)
endif()

# # 2. Server target (depends on Sockets)
# if(WS_SERVER_SOURCES)
#     add_library(ws_server STATIC ${WS_SERVER_SOURCES})
#     add_library(WebServer::Server ALIAS ws_server)
#     target_link_libraries(ws_server PUBLIC WebServer::Sockets)
# endif()

# 3. Main executable (at WebServer/main.cpp)
add_executable(webserver_app
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
)
target_link_libraries(webserver_app PRIVATE WebServer::Sockets)
# if(TARGET WebServer::Server)
#     target_link_libraries(webserver_app PRIVATE WebServer::Server)
# endif()