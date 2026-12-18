# Web Server C++ 2026

基于 [Sylar](https://github.com/sylar-yin/sylar) 的 Linux HTTP 服务端。它接收浏览器发来的 HTTP/1.0 和 HTTP/1.1 请求，通过 Servlet 匹配路径并返回响应，支持长连接、查询参数、表单、Cookie 和可选的 HTTPS。

## 构建

需要支持 C++11 的编译器、CMake 3.13 或更高版本、Ragel、Boost 头文件、yaml-cpp 和 OpenSSL。在 Debian 或 Ubuntu 上可用以下命令安装依赖并构建。

```bash
sudo apt install build-essential cmake ragel libboost-dev libyaml-cpp-dev libssl-dev
cmake -S . -B build
cmake --build build -j2
```

## 从浏览器访问示例

```bash
./bin/my_http_server
```

打开 [http://127.0.0.1:8020/hello](http://127.0.0.1:8020/hello) 可以看到 `Hello, Sylar!`。也可以在另一个终端执行以下命令查看响应头。

```bash
curl -i http://127.0.0.1:8020/hello
```

示例监听 `0.0.0.0:8020`。在 `samples/my_http_server.cc` 中调用 `addServlet` 注册精确路径，或调用 `addGlobServlet` 注册通配路径。根路径 `/` 和其他未注册的路径默认返回 404。

## 使用配置启动服务

```bash
./bin/sylar -s
```

主程序在前台运行，默认读取 `bin/conf/` 中的 YAML 文件。可用 `-c` 指定配置目录，相对路径以可执行文件所在目录为准。

- `server.yml` 默认监听 `0.0.0.0:8090` 和 `127.0.0.1:8091`。服务类型为 `http`。启用 HTTPS 时，在对应监听项中设置 `ssl: 1`，并用 `cert_file` 和 `key_file` 指定证书链和私钥文件。
- `worker.yml` 设置接收连接和处理 HTTP 请求的线程数。
- `log.yml` 设置日志级别和输出位置。

可以在 `sylar/application.cc` 的 `Application::startServers()` 中为主程序注册路由。默认没有业务路由，访问时返回 404。`/hello` 仅在示例程序中注册。

## 测试

```bash
cmake -S . -B build -DBUILD_TEST=ON
cmake --build build -j2
(cd build && ctest --output-on-failure)
```

测试覆盖监听地址解析、HTTP 请求解析、响应生成、路由匹配和长连接。服务端测试通过本地套接字对传输报文，无需占用 TCP 端口。
