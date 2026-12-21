cmake_minimum_required(VERSION 3.16)
project(hilar LANGUAGES C CXX)

include(cmake/utils.cmake)

option(BUILD_TEST "Build additional tests and examples" OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/lib")

add_compile_options(
    -Wall -Werror -Wno-deprecated -Wno-unused-function
    -Wno-builtin-macro-redefined -Wno-deprecated-declarations
    "$<$<STREQUAL:$<CONFIG>,>:-O3;-ggdb>"
)

find_package(Boost REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Protobuf REQUIRED)
find_package(Threads REQUIRED)
find_package(ZLIB REQUIRED)
find_package(yaml-cpp CONFIG REQUIRED HINTS /apps/hilar)

find_program(RAGEL_EXECUTABLE NAMES ragel)
find_path(JSONCPP_INCLUDE_DIR json/json.h HINTS /apps/hilar/include PATH_SUFFIXES jsoncpp)
find_library(JSONCPP_LIBRARY jsoncpp HINTS /apps/hilar/lib /apps/hilar/lib64)
find_path(ZOOKEEPER_INCLUDE_DIR zookeeper/zookeeper.h HINTS /apps/hilar/include)
find_library(ZOOKEEPER_MT_LIBRARY zookeeper_mt HINTS /apps/hilar/lib /apps/hilar/lib64)
find_library(JEMALLOC_LIBRARY jemalloc HINTS /apps/hilar/lib /apps/hilar/lib64)

foreach(dependency IN ITEMS RAGEL_EXECUTABLE JSONCPP_INCLUDE_DIR JSONCPP_LIBRARY
                            ZOOKEEPER_INCLUDE_DIR ZOOKEEPER_MT_LIBRARY JEMALLOC_LIBRARY)
    if(NOT ${dependency})
        message(FATAL_ERROR "Required dependency not found: ${dependency}")
    endif()
endforeach()

if(TARGET yaml-cpp::yaml-cpp)
    set(YAML_CPP_TARGET yaml-cpp::yaml-cpp)
else()
    set(YAML_CPP_TARGET yaml-cpp)
endif()

set(HILAR_SOURCES
    hilar/address.cc
    hilar/bytearray.cc
    hilar/config.cc
    hilar/ds/bitmap.cc
    hilar/ds/roaring_bitmap.cc
    hilar/ds/roaring.c
    hilar/ds/util.cc
    hilar/env.cc
    hilar/daemon.cc
    hilar/fd_manager.cc
    hilar/fiber.cc
    hilar/http/http.cc
    hilar/http/http_connection.cc
    hilar/http/http_parser.cc
    hilar/http/http_session.cc
    hilar/http/http_server.cc
    hilar/http/servlet.cc
    hilar/http/servlets/config_servlet.cc
    hilar/http/servlets/status_servlet.cc
    hilar/http/session_data.cc
    hilar/hook.cc
    hilar/iomanager.cc
    hilar/library.cc
    hilar/log.cc
    hilar/module.cc
    hilar/mutex.cc
    hilar/protocol.cc
    hilar/scheduler.cc
    hilar/socket.cc
    hilar/stream.cc
    hilar/streams/async_socket_stream.cc
    hilar/streams/socket_stream.cc
    hilar/streams/load_balance.cc
    hilar/streams/service_discovery.cc
    hilar/streams/zlib_stream.cc
    hilar/tcp_server.cc
    hilar/timer.cc
    hilar/thread.cc
    hilar/util.cc
    hilar/util/crypto_util.cc
    hilar/util/json_util.cc
    hilar/util/hash_util.cc
    hilar/worker.cc
    hilar/application.cc
    hilar/zk_client.cc
)
set(RAGEL_SOURCES
    hilar/http/http11_parser.rl
    hilar/http/httpclient_parser.rl
    hilar/uri.rl
)
foreach(source IN LISTS RAGEL_SOURCES)
    set(input "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
    set(output "${CMAKE_CURRENT_BINARY_DIR}/generated/${source}.cc")
    get_filename_component(output_dir "${output}" DIRECTORY)
    add_custom_command(
        OUTPUT "${output}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${output_dir}"
        COMMAND "${RAGEL_EXECUTABLE}" -l -C -G2 "${input}" -o "${output}"
        DEPENDS "${input}"
        VERBATIM
    )
    list(APPEND HILAR_SOURCES "${output}")
endforeach()

add_library(hilar SHARED ${HILAR_SOURCES})
target_compile_features(hilar PUBLIC cxx_std_11)
target_include_directories(hilar
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${JSONCPP_INCLUDE_DIR}"
        "${ZOOKEEPER_INCLUDE_DIR}"
)
target_link_libraries(hilar
    PUBLIC
        Boost::boost
        OpenSSL::SSL
        OpenSSL::Crypto
        protobuf::libprotobuf
        Threads::Threads
        ZLIB::ZLIB
        ${YAML_CPP_TARGET}
        "${JSONCPP_LIBRARY}"
        "${ZOOKEEPER_MT_LIBRARY}"
        "${JEMALLOC_LIBRARY}"
    PRIVATE
        ${CMAKE_DL_LIBS}
)
force_redefine_file_macro_for_sources(hilar)

function(hilar_add_executable target source)
    add_executable(${target} "${source}")
    target_link_libraries(${target} PRIVATE hilar)
    set_target_properties(${target} PROPERTIES ENABLE_EXPORTS ON)
    force_redefine_file_macro_for_sources(${target})
endfunction()

hilar_add_executable(bin_hilar hilar/main.cc)
set_target_properties(bin_hilar PROPERTIES OUTPUT_NAME hilar)

add_library(test_module SHARED tests/test_module.cc)
target_link_libraries(test_module PRIVATE hilar)

foreach(test IN ITEMS test_util test_hashmultimap test_hashmap test_dict test_array
                      test_crypto test_bitmap test_service_discovery)
    hilar_add_executable(${test} "tests/${test}.cc")
endforeach()
hilar_add_executable(test_zkclient tests/test_zookeeper.cc)

if(BUILD_TEST)
    foreach(test IN ITEMS test_config test_thread test_fiber test_scheduler
                          test_iomanager test_hook test_address test_socket
                          test_socket_stream test_bytearray test_http test_http_parser
                          test_tcp_server test_http_server test_uri test_daemon test_env
                          test_application test_http_connection test_lru test_timed_cache
                          test_timed_lru_cache test_zlib_stream)
        hilar_add_executable(${test} "tests/${test}.cc")
    endforeach()
    hilar_add_executable(test1 tests/test.cc)

    foreach(example IN ITEMS echo_server echo_server_udp echo_udp_client)
        hilar_add_executable(${example} "examples/${example}.cc")
    endforeach()
    hilar_add_executable(my_http_server samples/my_http_server.cc)

    enable_testing()
    foreach(test IN ITEMS test_address test_bytearray test_socket_stream
                          test_http test_http_parser test_service_discovery)
        add_test(NAME ${test} COMMAND ${test})
        set_tests_properties(${test} PROPERTIES TIMEOUT 10)
    endforeach()
endif()
