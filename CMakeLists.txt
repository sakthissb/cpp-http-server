cmake_minimum_required(VERSION 3.15)
project(HttpServer)

set(CMAKE_CXX_STANDARD 17)

add_executable(server
    src/main.cpp
    src/http_parser.cpp
    src/response.cpp
    src/threadpool.cpp
    src/file_handler.cpp
    src/logger.cpp
    src/config.cpp
)

# Link Winsock only on Windows
if(WIN32)
    target_link_libraries(server ws2_32)
endif()

# Copy www/ folder next to executable
add_custom_command(TARGET server POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/www
    $<TARGET_FILE_DIR:server>/www
)