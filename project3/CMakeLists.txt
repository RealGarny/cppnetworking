set(PROJECT_NAME project3)
set(SERVER_NAME ${PROJECT_NAME}_server)
set(CLIENT_NAME ${PROJECT_NAME}_client)

add_executable(${SERVER_NAME} server.cpp)
add_executable(${CLIENT_NAME} client.cpp)

target_sources(${SERVER_NAME}
    PUBLIC FILE_SET CXX_MODULES FILES
        student_repository.cppm
        student.cppm
)


target_link_libraries(${SERVER_NAME} PRIVATE Networking)
target_link_libraries(${CLIENT_NAME} PRIVATE Networking)