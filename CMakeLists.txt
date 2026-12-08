cmake_minimum_required(VERSION 3.20)
project(WebServer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically collect .cpp files as you add them
file(GLOB WS_SOCKET_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Networking/Sockets/*.cpp"
)

file(GLOB WS_SERVER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/Networking/Server/*.cpp"
)

# 1. Sockets target (can be used on its own)
add_library(ws_sockets STATIC ${WS_SOCKET_SOURCES}) # Create a static library named 'ws_sockets' using all files listed in WS_SOCKET_SOURCES.
add_library(WebServer::Sockets ALIAS ws_sockets) # Give 'ws_sockets' an alias name 'WebServer::Sockets' so linking is clean and typo-safe.
target_include_directories(ws_sockets
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include" # Let 'ws_sockets' and anything linking to it find headers under 'include/'.
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/Networking/Sockets" # Let only 'ws_sockets' itself look directly inside 'include/Networking/Sockets/'.
)

if(WIN32) # Run this only when building on Windows.
    target_link_libraries(ws_sockets PUBLIC ws2_32) # Link Windows socket library 'ws2_32' and pass it to targets that link 'ws_sockets'.
endif()

# 2. Server target (depends on Sockets)
add_library(ws_server STATIC ${WS_SERVER_SOURCES}) # Create a static library named 'ws_server' using all files listed in WS_SERVER_SOURCES.
add_library(WebServer::Server ALIAS ws_server) # Give 'ws_server' an alias name 'WebServer::Server' so linking is clean and typo-safe.
target_include_directories(ws_server
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include" # Let 'ws_server' and anything linking to it find headers under 'include/'.
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include/Networking/Server" # Let only 'ws_server' itself look directly inside 'include/Networking/Server/'.
)
target_link_libraries(ws_server PUBLIC WebServer::Sockets) # Connect 'ws_server' to 'WebServer::Sockets' so it can use socket classes and Winsock.

# 3. Main executable (at WebServer/main.cpp)
add_executable(webserver_app # Build a runnable program named 'webserver_app'.
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp" # Use 'main.cpp' in the project root as the entry point for 'webserver_app'.
)
target_link_libraries(webserver_app PRIVATE WebServer::Sockets) # Link 'WebServer::Sockets' to 'webserver_app' for internal use only.
target_link_libraries(webserver_app PRIVATE WebServer::Server) # Link 'WebServer::Server' to 'webserver_app' for internal use only.
