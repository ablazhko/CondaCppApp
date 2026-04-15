cmake_minimum_required(VERSION 3.8)
project(SystemInfoApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

find_package(libzip REQUIRED)

if(NOT libzip_FOUND)
    message(STATUS "Download libzip if the app it being built without Conda recipe which provides libzip as a dependency")
    FetchContent_Declare(
      libzip
      GIT_REPOSITORY https://github.com/nih-at/libzip.git
      GIT_TAG        v1.10.1
    )
    FetchContent_MakeAvailable(libzip)
endif()

add_executable(SystemInfoApp src/main.cpp)

target_link_libraries(SystemInfoApp PRIVATE libzip::zip)

if (WIN32)
    target_compile_definitions(SystemInfoApp PRIVATE NOMINMAX)
elseif(UNIX)
    message(STATUS "Configuring for Unix-like target")
endif()

install(TARGETS SystemInfoApp
        RUNTIME DESTINATION bin
        LIBRARY DESTINATION lib
        ARCHIVE DESTINATION lib)