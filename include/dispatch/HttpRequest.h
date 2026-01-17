#include <string>
#pragma once

struct HttpRequest {
	std::unordered_map<std::string, std::string> headers;
	std::string body;
	std::string method;
	std::string url;
	std::string version;
};
