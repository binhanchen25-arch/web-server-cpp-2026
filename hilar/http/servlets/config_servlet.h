#ifndef __HILAR_HTTP_SERVLETS_CONFIG_SERVLET_H__
#define __HILAR_HTTP_SERVLETS_CONFIG_SERVLET_H__

#include "hilar/http/servlet.h"

namespace hilar {
namespace http {

class ConfigServlet : public Servlet {
public:
    ConfigServlet();
    virtual int32_t handle(hilar::http::HttpRequest::ptr request
                   , hilar::http::HttpResponse::ptr response
                   , hilar::http::HttpSession::ptr session) override;
};

}
}

#endif
