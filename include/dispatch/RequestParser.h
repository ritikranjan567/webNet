#include <unordered_map>
#include <llhttp.h>
#include <dispatch/HttpRequest.h>

#pragma once

class RequestParser {
	struct ParserContext {
		HttpRequest request;
		std::string current_header_field;
		std::string current_header_value;
	} parseContext;

	llhttp_settings_t settings;
	llhttp_t parser;

public:
	RequestParser();
	~RequestParser() = default;
	RequestParser(const RequestParser& other) = delete;
	RequestParser& operator=(const RequestParser& rhs) = delete;

	llhttp_errno_t parse(const char* data, std::size_t length);
	void reset();

	const HttpRequest& request() const noexcept;

private:
	static int on_url(llhttp_t* parser, const char* at, std::size_t length);
	static int on_version(llhttp_t* parser, const char* at, std::size_t length);
	static int on_header_field(llhttp_t* parser, const char* at, std::size_t length);
	static int on_header_value(llhttp_t* parser, const char* at, std::size_t length);
	static int on_body(llhttp_t* parser, const char* at, std::size_t length);
	static int on_message_complete(llhttp_t* parser);
};

