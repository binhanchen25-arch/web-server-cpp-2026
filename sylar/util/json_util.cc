#include "json_util.h"
#include "sylar/util.h"

namespace sylar {

bool JsonUtil::NeedEscape(const std::string& value) {
    for(unsigned char ch : value) {
        if(ch < 0x20 || ch == '"' || ch == '\\') {
            return true;
        }
    }
    return false;
}

std::string JsonUtil::Escape(const std::string& value) {
    if(!NeedEscape(value)) {
        return value;
    }

    static const char hex[] = "0123456789abcdef";
    std::string result;
    result.reserve(value.size());
    for(unsigned char ch : value) {
        switch(ch) {
            case '\f': result += "\\f"; break;
            case '\t': result += "\\t"; break;
            case '\r': result += "\\r"; break;
            case '\n': result += "\\n"; break;
            case '\b': result += "\\b"; break;
            case '"':  result += "\\\""; break;
            case '\\': result += "\\\\"; break;
            default:
                if(ch < 0x20) {
                    result += "\\u00";
                    result += hex[ch >> 4];
                    result += hex[ch & 0x0f];
                } else {
                    result += static_cast<char>(ch);
                }
                break;
        }
    }
    return result;
}

std::string JsonUtil::GetString(const Json::Value& json
                      ,const std::string& name
                      ,const std::string& default_value) {
    if(!json.isMember(name)) {
        return default_value;
    }
    auto& v = json[name];
    if(v.isString()) {
        return v.asString();
    }
    return default_value;
}

double JsonUtil::GetDouble(const Json::Value& json
                 ,const std::string& name
                 ,double default_value) {
    if(!json.isMember(name)) {
        return default_value;
    }
    auto& v = json[name];
    if(v.isDouble()) {
        return v.asDouble();
    } else if(v.isString()) {
        return TypeUtil::Atof(v.asString());
    }
    return default_value;
}

int32_t JsonUtil::GetInt32(const Json::Value& json
                 ,const std::string& name
                 ,int32_t default_value) {
    if(!json.isMember(name)) {
        return default_value;
    }
    auto& v = json[name];
    if(v.isInt()) {
        return v.asInt();
    } else if(v.isString()) {
        return TypeUtil::Atoi(v.asString());
    }
    return default_value;
}

uint32_t JsonUtil::GetUint32(const Json::Value& json
                   ,const std::string& name
                   ,uint32_t default_value) {
    if(!json.isMember(name)) {
        return default_value;
    }
    auto& v = json[name];
    if(v.isUInt()) {
        return v.asUInt();
    } else if(v.isString()) {
        return TypeUtil::Atoi(v.asString());
    }
    return default_value;
}

int64_t JsonUtil::GetInt64(const Json::Value& json
                 ,const std::string& name
                 ,int64_t default_value) {
    if(!json.isMember(name)) {
        return default_value;
    }
    auto& v = json[name];
    if(v.isInt64()) {
        return v.asInt64();
    } else if(v.isString()) {
        return TypeUtil::Atoi(v.asString());
    }
    return default_value;
}

uint64_t JsonUtil::GetUint64(const Json::Value& json
                   ,const std::string& name
                   ,uint64_t default_value) {
    if(!json.isMember(name)) {
        return default_value;
    }
    auto& v = json[name];
    if(v.isUInt64()) {
        return v.asUInt64();
    } else if(v.isString()) {
        return TypeUtil::Atoi(v.asString());
    }
    return default_value;
}

bool JsonUtil::FromString(Json::Value& json, const std::string& v) {
    Json::Reader reader;
    return reader.parse(v, json);
}

std::string JsonUtil::ToString(const Json::Value& json) {
    Json::FastWriter w;
    return w.write(json);
}

}
