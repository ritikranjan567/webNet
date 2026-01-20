#include <list>
#include <webNet/actionMap.h>

#pragma once

class WebNetServer {
    std::list<ActionMap> configuredMap;
    static WebNetServer* instance;
private:
    WebNetServer() = default;
public:
    WebNetServer(const WebNetServer&) = delete;
    WebNetServer& operator=(const WebNetServer& other) = delete;

    static WebNetServer* getInstance();
    void build();
};