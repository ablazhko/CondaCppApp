cmake_minimum_required(VERSION 3.8)
project(SystemInfoApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SystemInfoApp src/main.cpp)

if (WIN32)
    target_compile_definitions(SystemInfoApp PRIVATE NOMINMAX)
elseif(UNIX)
    message(STATUS "Configuring for Unix-like target")
endif()

install(TARGETS SystemInfoApp
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)