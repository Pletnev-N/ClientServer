file(GLOB SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "include/*.h"
)

add_executable(server ${SOURCES})

target_include_directories(server
    PRIVATE
    include
)

target_link_libraries(server PRIVATE 
    Boost::headers 
    Threads::Threads
)