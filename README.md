# Hilar

这是一个面向 Linux 的 C++ 网络服务框架，提供协程调度、epoll 事件管理、TCP 和 UDP Socket，以及 HTTP 客户端与服务端。SocketStream 支持连续缓冲区和分块的 ByteArray，可以通过 `iovec` 分散读取和聚集写入。

## 构建

使用支持 C++11 的编译器、CMake 3.16 或更新版本，以及 Ragel。构建依赖包括 Boost、yaml-cpp、JsonCpp、OpenSSL、zlib、Protobuf 开发库、ZooKeeper 多线程 C 客户端和 jemalloc。

现有 `hilar/util/` 代码使用 OpenSSL 1.0 系列接口。若该版本装在独立目录，可在配置 CMake 时通过 `-DOPENSSL_ROOT_DIR=/path/to/openssl` 选择它。ZooKeeper 客户端需要提供 `zookeeper_init2` 接口，本项目已用 3.8.0 构建验证。

```bash
cmake -S . -B build -DBUILD_TEST=ON
cmake --build build --target my_http_server -j2
```

## 运行 HTTP 示例

```bash
./bin/my_http_server
curl -i http://127.0.0.1:8020/
```

示例监听 TCP 8020 端口。根路径没有注册处理器，默认返回 HTTP 404。可以在 `samples/my_http_server.cc` 中通过服务端的 Servlet 调度器注册路由。

主程序 `./bin/hilar -s` 从 `bin/conf/server.yml` 读取监听配置，服务类型为 `http`。HTTPS 使用相同的服务类型，另行设置 `ssl`、`cert_file` 和 `key_file`。

C++ 代码使用 `hilar` 命名空间和 `#include "hilar/hilar.h"`，CMake 链接目标为 `hilar`。已有扩展模块需要用新的头文件和命名空间重新编译。使用 ZooKeeper 服务发现的部署需要同步更新各实例，服务注册路径的根节点已改为 `/hilar`。

## 本地测试

以下测试覆盖地址解析、ByteArray 序列化、SocketStream 分块收发、HTTP 报文和服务发现配置。收发测试使用本地套接字对，服务发现测试无需启动 ZooKeeper。

```bash
cmake --build build -j2 --target test_address test_bytearray test_socket_stream test_http test_http_parser test_service_discovery
(cd build && ctest --output-on-failure)
```

## 代码目录

| 路径 | 内容 |
| --- | --- |
| `hilar/` | 调度、网络、配置和日志等框架代码 |
| `hilar/http/` | HTTP 客户端、服务端和 Servlet 路由 |
| `hilar/streams/` | Socket 流、压缩流、负载均衡和服务发现 |
| `examples/`、`samples/` | TCP、UDP 和 HTTP 示例 |
| `bin/conf/` | 完整服务的 YAML 配置示例 |
| `tests/` | 各模块的独立测试程序 |


