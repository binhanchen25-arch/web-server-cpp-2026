# Hilar

Hilar 是面向 Linux 的 C++ 网络服务框架，提供协程调度、基于 epoll 的事件管理、TCP 和 UDP 套接字，以及 HTTP 客户端和服务端。`SocketStream` 可读写连续缓冲区，也可通过 `iovec` 对分块的 `ByteArray` 执行分散读取和聚集写入。

## 构建

使用支持 C++11 的编译器、CMake 3.16 或更新版本，以及 Ragel。构建依赖包括 Boost、yaml-cpp、JsonCpp、OpenSSL、zlib、Protobuf 开发库、ZooKeeper 多线程 C 客户端和 jemalloc。

- OpenSSL 需要提供 `hilar/util/` 使用的 1.0 系列接口。如果装在独立目录，可在配置 CMake 时用 `-DOPENSSL_ROOT_DIR=/path/to/openssl` 指定位置。
- ZooKeeper 多线程 C 客户端需要提供 `zookeeper_init2` 接口。本项目已用 3.8.0 验证构建。

在仓库根目录执行以下命令，启用测试和示例目标并构建 HTTP 示例。

```bash
cmake -S . -B build -DBUILD_TEST=ON
cmake --build build --target my_http_server -j2
```

## 运行 HTTP 示例

在一个终端启动服务。

```bash
./bin/my_http_server
```

在另一个终端请求本机的 8020 端口。

```bash
curl -i http://127.0.0.1:8020/
```

根路径默认返回 HTTP 404。可在 `samples/my_http_server.cc` 中通过 Servlet 调度器注册处理器。

主程序 `./bin/hilar -s` 从 `bin/conf/server.yml` 读取监听配置，服务类型为 `http`。HTTPS 使用相同的服务类型，另行设置 `ssl`、`cert_file` 和 `key_file`。

## 集成到 C++ 项目

包含 `hilar/hilar.h`，通过 `hilar` 命名空间访问框架 API，并链接 CMake 目标 `hilar`。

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

## 致谢与版权声明

Hilar 的开发参考了 Sylar C++ 服务器框架，感谢原作者及贡献者。原始头文件的版权声明见 [NOTICE](NOTICE)。
