#include <functional>
#include <string>
#pragma once

struct ActionMap {
    static enum { GET, POST, PUT, PATCH, DELETE } Method;

    std::function<int()> action;
    std::string urlPattern;
};