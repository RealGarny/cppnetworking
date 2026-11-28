set(LIBRARY_NAME Networking)

if(NOT WIN32)
    message(FATAL_ERROR "The library is available for Windows users only.")
endif()

add_library(${LIBRARY_NAME} STATIC)

target_sources(${LIBRARY_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        src/networking.cppm
        src/winsock_session.cppm
        src/endpoint.cppm
        src/base_socket.cppm
        src/udp_socket.cppm
        src/tcp_socket.cppm
        src/tcp_listener.cppm
)

target_link_libraries(${LIBRARY_NAME} PRIVATE ws2_32)