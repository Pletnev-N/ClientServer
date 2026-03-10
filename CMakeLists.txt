cmake_minimum_required(VERSION 3.10)
project(ClientServer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED)
find_package(Threads REQUIRED)

if (WIN32)
    add_compile_definitions(
        WINVER=0x0A00
        _WIN32_WINNT=0x0A00
    )
endif()

add_compile_definitions(
    BOOST_ASIO_STANDALONE
    BOOST_ASIO_HAS_STD_THREAD
    BOOST_ASIO_HAS_STD_SYSTEM_ERROR
)

add_subdirectory(server)
add_subdirectory(client)
