/**
 * @file http_session.h
 * @brief HTTP 服务端会话
 * @copyright Copyright (c) 2019年 sylar.yin All rights reserved (www.sylar.top)
 */

#ifndef __HILAR_HTTP_SESSION_H__
#define __HILAR_HTTP_SESSION_H__

#include "hilar/streams/socket_stream.h"
#include "http.h"

namespace hilar {
namespace http {

/**
 * @brief 在套接字连接上接收 HTTP 请求并发送响应
 */
class HttpSession : public SocketStream {
public:
    /// 智能指针类型定义
    typedef std::shared_ptr<HttpSession> ptr;

    /**
     * @brief 构造函数
     * @param[in] sock 会话使用的套接字
     * @param[in] owner 是否在会话析构时关闭套接字
     */
    HttpSession(Socket::ptr sock, bool owner = true);

    /**
     * @brief 接收HTTP请求
     */
    HttpRequest::ptr recvRequest();

    /**
     * @brief 发送HTTP响应
     * @param[in] rsp HTTP响应
     * @return >0 发送成功
     *         =0 对方关闭
     *         <0 Socket异常
     */
    int sendResponse(HttpResponse::ptr rsp);
};

}
}

#endif
