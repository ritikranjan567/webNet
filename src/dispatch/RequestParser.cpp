#include <dispatch/RequestParser.h>

RequestParser::RequestParser()
{
	llhttp_settings_init(&settings);

	settings.on_url = on_url;
	settings.on_version = on_version;
	settings.on_header_field = on_header_field;
	settings.on_header_value = on_header_value;
	settings.on_body = on_body;
	settings.on_message_complete = on_message_complete;

	llhttp_init(&parser, HTTP_REQUEST, &settings);
	parser.data = &parseContext;
}

int RequestParser::on_url(llhttp_t* parser, const char* at, std::size_t length)
{
	ParserContext* context = static_cast<ParserContext*>(parser->data);
	context->request.url.append(at, length);

	return 0;
}

int RequestParser::on_version(llhttp_t* parser, const char* at, std::size_t length)
{
	ParserContext* context = static_cast<ParserContext*>(parser->data);
	context->request.version.append(at, length);

	return 0;
}

int RequestParser::on_header_field(llhttp_t* parser, const char* at, std::size_t length)
{
	ParserContext* context = static_cast<ParserContext*>(parser->data);

	if (!context->current_header_value.empty()) {
		context->request.headers[context->current_header_field] = context->current_header_value;
		context->current_header_field.clear();
		context->current_header_value.clear();
	}
	context->current_header_field.append(at, length);
	return 0;
}

int RequestParser::on_header_value(llhttp_t* parser, const char* at, std::size_t length)
{
	ParserContext* context = static_cast<ParserContext*>(parser->data);
	context->current_header_value.append(at, length);
	return 0;
}

int RequestParser::on_body(llhttp_t* parser, const char* at, std::size_t length)
{
	ParserContext* context = static_cast<ParserContext*>(parser->data);
	context->request.body.append(at, length);
	return 0;
}

int RequestParser::on_message_complete(llhttp_t* parser)
{
	ParserContext* context = static_cast<ParserContext*>(parser->data);

	context->request.method = llhttp_method_name(static_cast<llhttp_method_t>(parser->method));

	if (!context->current_header_field.empty()) {
		context->request.headers[context->current_header_field] = context->current_header_value;
	}
	return 0;
}

const HttpRequest& RequestParser::request() const noexcept
{
	return parseContext.request;
}

llhttp_errno_t RequestParser::parse(const char* data, std::size_t length)
{
	return llhttp_execute(&parser, data, length);
}

void RequestParser::reset() {
	parseContext = ParserContext{};
	llhttp_reset(&parser);
	parser.data = &parseContext;
}