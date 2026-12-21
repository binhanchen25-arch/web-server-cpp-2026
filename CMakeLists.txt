cmake_minimum_required(VERSION 3.0)
project(hilar)

#add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdpart/yaml-cpp)
#add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/thirdpart/jsoncpp-1.8.4)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include (cmake/utils.cmake)

set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_CXX_FLAGS "$ENV{CXXFLAGS} -rdynamic -O3 -fPIC -ggdb -std=c++11 -Wall -Wno-deprecated -Werror -Wno-unused-function -Wno-builtin-macro-redefined -Wno-deprecated-declarations")
set(CMAKE_C_FLAGS "$ENV{CXXFLAGS} -rdynamic -O3 -fPIC -ggdb -std=c11 -Wall -Wno-deprecated -Werror -Wno-unused-function -Wno-builtin-macro-redefined -Wno-deprecated-declarations")

include_directories(.)
include_directories(/apps/hilar/include)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/thirdpart)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/thirdpart/yaml-cpp/include)
#include_directories(${CMAKE_CURRENT_SOURCE_DIR}/thirdpart/jsoncpp-1.8.4/include)
link_directories(/apps/hilar/lib)
link_directories(/apps/hilar/lib64)

option(BUILD_TEST "ON for complile test" OFF)

find_package(Boost REQUIRED)
if(Boost_FOUND)
    include_directories(${Boost_INCLUDE_DIRS})
endif()

find_path(JSONCPP_INCLUDE_DIR json/json.h HINTS /apps/hilar/include PATH_SUFFIXES jsoncpp)
find_path(ZOOKEEPER_INCLUDE_DIR zookeeper/zookeeper.h HINTS /apps/hilar/include)
find_library(ZOOKEEPER_MT_LIBRARY zookeeper_mt HINTS /apps/hilar/lib /apps/hilar/lib64)
include_directories(${JSONCPP_INCLUDE_DIR} ${ZOOKEEPER_INCLUDE_DIR})

find_package(Protobuf)
if(Protobuf_FOUND)
    include_directories(${Protobuf_INCLUDE_DIRS})
endif()
find_package(OpenSSL REQUIRED)
if(OPENSSL_FOUND)
    include_directories(${OPENSSL_INCLUDE_DIR})
endif()

find_package(ZLIB REQUIRED)
if(ZLIB_FOUND)
    include_directories(${ZLIB_INCLUDE_DIR})
endif()

set(LIB_SRC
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

ragelmaker(hilar/http/http11_parser.rl LIB_SRC ${CMAKE_CURRENT_SOURCE_DIR}/hilar/http)
ragelmaker(hilar/http/httpclient_parser.rl LIB_SRC ${CMAKE_CURRENT_SOURCE_DIR}/hilar/http)
ragelmaker(hilar/uri.rl LIB_SRC ${CMAKE_CURRENT_SOURCE_DIR}/hilar)

add_library(hilar SHARED ${LIB_SRC})
target_include_directories(hilar PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${Boost_INCLUDE_DIRS}
    ${JSONCPP_INCLUDE_DIR}
    ${ZOOKEEPER_INCLUDE_DIR}
    ${Protobuf_INCLUDE_DIRS}
    ${OPENSSL_INCLUDE_DIR}
    )
force_redefine_file_macro_for_sources(hilar)
#add_library(hilar_static STATIC ${LIB_SRC})
#SET_TARGET_PROPERTIES (hilar_static PROPERTIES OUTPUT_NAME "hilar")

#find_library(YAMLCPP yaml-cpp)
find_library(PTHREAD pthread)
#set(LIBS ${LIBS} hilar)
#set(LIBS ${LIBS} dl)
#set(LIBS ${LIBS} ${YAMLCPP})
#set(LIBS ${LIBS} ${PTHREAD})

target_link_libraries(hilar PUBLIC
        dl
        pthread
        yaml-cpp
        jsoncpp
        ${ZLIB_LIBRARIES}
        ${OPENSSL_LIBRARIES}
        ${PROTOBUF_LIBRARIES}
        ${ZOOKEEPER_MT_LIBRARY}
        jemalloc
        )
set(LIBS hilar)
hilar_add_executable(test_util "tests/test_util.cc" hilar "${LIBS}")
hilar_add_executable(test_hashmultimap "tests/test_hashmultimap.cc" hilar "${LIBS}")
hilar_add_executable(test_hashmap "tests/test_hashmap.cc" hilar "${LIBS}")
hilar_add_executable(test_dict "tests/test_dict.cc" hilar "${LIBS}")
hilar_add_executable(test_array "tests/test_array.cc" hilar "${LIBS}")
if(BUILD_TEST)
hilar_add_executable(test1 "tests/test.cc" hilar "${LIBS}")
hilar_add_executable(test_config "tests/test_config.cc" hilar "${LIBS}")
hilar_add_executable(test_thread "tests/test_thread.cc" hilar "${LIBS}")
hilar_add_executable(test_fiber "tests/test_fiber.cc" hilar "${LIBS}")
hilar_add_executable(test_scheduler "tests/test_scheduler.cc" hilar "${LIBS}")
hilar_add_executable(test_iomanager "tests/test_iomanager.cc" hilar "${LIBS}")
hilar_add_executable(test_hook "tests/test_hook.cc" hilar "${LIBS}")
hilar_add_executable(test_address "tests/test_address.cc" hilar "${LIBS}")
hilar_add_executable(test_socket "tests/test_socket.cc" hilar "${LIBS}")
hilar_add_executable(test_socket_stream "tests/test_socket_stream.cc" hilar "${LIBS}")
hilar_add_executable(test_bytearray "tests/test_bytearray.cc" hilar "${LIBS}")
hilar_add_executable(test_http "tests/test_http.cc" hilar "${LIBS}")
hilar_add_executable(test_http_parser "tests/test_http_parser.cc" hilar "${LIBS}")
hilar_add_executable(test_tcp_server "tests/test_tcp_server.cc" hilar "${LIBS}")
hilar_add_executable(echo_server "examples/echo_server.cc" hilar "${LIBS}")
hilar_add_executable(test_http_server "tests/test_http_server.cc" hilar "${LIBS}")
hilar_add_executable(test_uri "tests/test_uri.cc" hilar "${LIBS}")
hilar_add_executable(my_http_server "samples/my_http_server.cc" hilar "${LIBS}")

hilar_add_executable(echo_server_udp "examples/echo_server_udp.cc" hilar "${LIBS}")
hilar_add_executable(echo_udp_client "examples/echo_udp_client.cc" hilar "${LIBS}")

hilar_add_executable(test_daemon "tests/test_daemon.cc" hilar "${LIBS}")
hilar_add_executable(test_env "tests/test_env.cc" hilar "${LIBS}")
hilar_add_executable(test_application "tests/test_application.cc" hilar "${LIBS}")

hilar_add_executable(test_http_connection "tests/test_http_connection.cc" hilar "${LIBS}")
hilar_add_executable(test_lru "tests/test_lru.cc" hilar "${LIBS}")
hilar_add_executable(test_timed_cache "tests/test_timed_cache.cc" hilar "${LIBS}")
hilar_add_executable(test_timed_lru_cache "tests/test_timed_lru_cache.cc" hilar "${LIBS}")
hilar_add_executable(test_zlib_stream "tests/test_zlib_stream.cc" hilar "${LIBS}")

endif()
hilar_add_executable(test_crypto "tests/test_crypto.cc" hilar "${LIBS}")
hilar_add_executable(test_bitmap "tests/test_bitmap.cc" hilar "${LIBS}")
hilar_add_executable(test_zkclient "tests/test_zookeeper.cc" hilar "${LIBS}")
hilar_add_executable(test_service_discovery "tests/test_service_discovery.cc" hilar "${LIBS}")

if(BUILD_TEST)
    enable_testing()
    foreach(test IN ITEMS test_address test_bytearray test_socket_stream
                          test_http test_http_parser test_service_discovery)
        add_test(NAME ${test} COMMAND ${test})
        set_tests_properties(${test} PROPERTIES TIMEOUT 10)
    endforeach()
endif()

add_library(test_module SHARED tests/test_module.cc)
target_link_libraries(test_module PRIVATE hilar)

hilar_add_executable(bin_hilar "hilar/main.cc" hilar "${LIBS}")
set_target_properties(bin_hilar PROPERTIES OUTPUT_NAME "hilar")

SET(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
SET(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)
