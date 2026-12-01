# Web Server C++ 2026

基于 [Sylar](https://github.com/sylar-yin/sylar) 的 Linux C++ 网络服务框架。项目包含协程和线程调度、基于 epoll 的 I/O 管理、Socket 封装，以及 HTTP/1.1 和 WebSocket 的客户端与服务端实现。

## 构建

使用支持 C++11 的编译器、CMake、Ragel 和 Protocol Buffers 编译器。构建依赖包括 Boost、yaml-cpp、JsonCpp、OpenSSL、zlib、libevent、hiredis-vip、MySQL 客户端库、ZooKeeper、SQLite、TinyXML2 和 jemalloc。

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

## 代码目录

| 路径 | 内容 |
| --- | --- |
| `sylar/` | 调度、网络、配置和日志等框架代码 |
| `sylar/http/` | HTTP、WebSocket 和 Servlet 路由 |
| `examples/`、`samples/` | TCP、UDP 和 HTTP 示例 |
| `bin/conf/` | 完整服务的 YAML 配置示例 |
| `tests/` | 各模块的独立测试程序 |

Sylar 由 sylar-yin 开发，原项目附有[服务器框架教程](https://www.bilibili.com/video/av53602631/)。
