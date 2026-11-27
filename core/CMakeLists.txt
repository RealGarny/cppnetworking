set(LIBRARY_NAME Networking)

if(NOT WIN32)
    message(FATAL_ERROR "The library is available for Windows users only.")
endif()

add_library(${LIBRARY_NAME} STATIC)

target_sources(${LIBRARY_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        src/networking.cppm
        src/tcp_socket.cppm
        src/tcp_listener.cppm
        src/winsock_session.cppm
)

target_link_libraries(${LIBRARY_NAME} PRIVATE ws2_32)