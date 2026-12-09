cmake_minimum_required(VERSION 3.20)
project(WebServer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically collect .cpp files as you add them
file(GLOB WEBCORE_NET_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/net/*.cpp"
)

file(GLOB WEBCORE_SERVER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/server/*.cpp"
)

# 1. Net target (sockets; can be used on its own)
add_library(webcore_net  STATIC ${WEBCORE_NET_SOURCES}) # Create a static library named 'webcore_net' using all files listed in WEBCORE_NET_SOURCES.
add_library(webcore::net ALIAS webcore_net) # Give 'webcore_net' an alias name 'webcore::net' so linking is clean and typo-safe.
target_include_directories(webcore_net
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include" # Let 'webcore_net' and anything linking to it find headers under 'include/'.
    # PRIVATE
    #     "${CMAKE_CURRENT_SOURCE_DIR}/include/Networking/Sockets" # Let only 'ws_sockets' itself look directly inside 'include/Networking/Sockets/'.
)
    
if(WIN32) # Run this only when building on Windows.
    target_link_libraries(webcore_net PUBLIC ws2_32) # Link Windows socket library 'ws2_32' and pass it to targets that link 'webcore_net'.
endif()

# 2. Server target (depends on Sockets)
add_library(webcore_server STATIC ${WEBCORE_SERVER_SOURCES}) # Create a static library named 'webcore_server' using all files listed in WEBCORE_SERVER_SOURCES.
add_library(webcore::server ALIAS webcore_server) # Give 'webcore_server' an alias name 'webcore::server' so linking is clean and typo-safe.
target_include_directories(webcore_server
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include" # Let 'webcore_server' and anything linking to it find headers under 'include/'.
    # PRIVATE
    #     "${CMAKE_CURRENT_SOURCE_DIR}/include/Networking/Server" # Let only 'ws_server' itself look directly inside 'include/Networking/Server/'.
)
target_link_libraries(webcore_server PUBLIC webcore::net) # Connect 'webcore_server' to 'webcore::net' so it can use socket classes and Winsock.

# 3. Main executable (at WebServer/main.cpp)
add_executable(webserver_app # Build a runnable program named 'webserver_app'.
    "${CMAKE_CURRENT_SOURCE_DIR}/examples/hello_server/main.cpp" # Use 'main.cpp' in the project root as the entry point for 'webserver_app'.
)
target_link_libraries(webserver_app PRIVATE webcore::net) # Link 'webcore::net' to 'webserver_app' for internal use only.
target_link_libraries(webserver_app PRIVATE webcore::server) # Link 'webcore::server' to 'webserver_app' for internal use only.
