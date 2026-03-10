file(GLOB SOURCES CONFIGURE_DEPENDS
    "src/*.cpp"
    "include/*.h"
)

add_executable(client ${SOURCES})

target_include_directories(client
    PRIVATE
    include
)

target_link_libraries(client PRIVATE 
    Boost::headers 
    Threads::Threads
)