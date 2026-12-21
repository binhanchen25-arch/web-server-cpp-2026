#ifndef __HILAR_HTTP_SERVLETS_STATUS_SERVLET_H__
#define __HILAR_HTTP_SERVLETS_STATUS_SERVLET_H__

#include "hilar/http/servlet.h"

namespace hilar {
namespace http {

class StatusServlet : public Servlet {
public:
    StatusServlet();
    virtual int32_t handle(hilar::http::HttpRequest::ptr request
                   , hilar::http::HttpResponse::ptr response
                   , hilar::http::HttpSession::ptr session) override;
};

}
}

#endif
