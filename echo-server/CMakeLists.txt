set(CLIENT_EXECUTABLE_NAME echo-server-client)
set(SERVER_EXECUTABLE_NAME echo-server-server)

add_executable(${CLIENT_EXECUTABLE_NAME})
set(CLIENT_SOURCES src/client/main.cpp)
target_sources(${CLIENT_EXECUTABLE_NAME} PRIVATE ${CLIENT_SOURCES})

target_link_libraries(${CLIENT_EXECUTABLE_NAME} PUBLIC asio)

add_executable(${SERVER_EXECUTABLE_NAME})
set(SERVER_SOURCES src/server/main.cpp)
target_sources(${SERVER_EXECUTABLE_NAME} PRIVATE ${SERVER_SOURCES})

target_link_libraries(${SERVER_EXECUTABLE_NAME} PUBLIC asio)