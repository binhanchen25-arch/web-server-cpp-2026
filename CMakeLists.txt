cmake_minimum_required(VERSION 3.13)
project(sylar LANGUAGES CXX)

option(BUILD_TEST "Build the HTTP server tests" OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/lib")

find_package(Boost REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)
find_package(yaml-cpp REQUIRED)
if(TARGET yaml-cpp::yaml-cpp)
    set(YAML_CPP_TARGET yaml-cpp::yaml-cpp)
else()
    set(YAML_CPP_TARGET yaml-cpp)
endif()

find_program(RAGEL_EXECUTABLE ragel)
if(NOT RAGEL_EXECUTABLE)
    message(FATAL_ERROR "Ragel is required to generate the HTTP request parser")
endif()

set(HTTP_PARSER "${CMAKE_CURRENT_BINARY_DIR}/http11_parser.rl.cc")
add_custom_command(
    OUTPUT "${HTTP_PARSER}"
    COMMAND "${RAGEL_EXECUTABLE}" -l -C -G2
            "${CMAKE_CURRENT_SOURCE_DIR}/sylar/http/http11_parser.rl" -o "${HTTP_PARSER}"
    DEPENDS sylar/http/http11_parser.rl
    VERBATIM
)

add_library(sylar SHARED
    sylar/address.cc
    sylar/application.cc
    sylar/config.cc
    sylar/env.cc
    sylar/fd_manager.cc
    sylar/fiber.cc
    sylar/hook.cc
    sylar/http/http.cc
    sylar/http/http_parser.cc
    sylar/http/http_server.cc
    sylar/http/http_session.cc
    sylar/http/servlet.cc
    sylar/iomanager.cc
    sylar/log.cc
    sylar/mutex.cc
    sylar/scheduler.cc
    sylar/socket.cc
    sylar/stream.cc
    sylar/streams/socket_stream.cc
    sylar/tcp_server.cc
    sylar/thread.cc
    sylar/timer.cc
    sylar/util.cc
    sylar/worker.cc
    "${HTTP_PARSER}"
)
target_compile_features(sylar PUBLIC cxx_std_11)
target_compile_options(sylar PRIVATE -Wall)
target_include_directories(sylar PUBLIC "${PROJECT_SOURCE_DIR}" PRIVATE sylar/http)
target_link_libraries(sylar PUBLIC Boost::boost OpenSSL::SSL Threads::Threads ${YAML_CPP_TARGET}
                            PRIVATE ${CMAKE_DL_LIBS})

add_executable(bin_sylar sylar/main.cc)
set_target_properties(bin_sylar PROPERTIES OUTPUT_NAME sylar)
target_link_libraries(bin_sylar PRIVATE sylar)

add_executable(my_http_server samples/my_http_server.cc)
target_link_libraries(my_http_server PRIVATE sylar)

if(BUILD_TEST)
    enable_testing()
    foreach(test IN ITEMS test_address test_http test_http_parser test_http_server)
        add_executable(${test} tests/${test}.cc)
        target_link_libraries(${test} PRIVATE sylar)
        add_test(NAME ${test} COMMAND ${test})
        set_tests_properties(${test} PROPERTIES TIMEOUT 10)
    endforeach()
endif()
