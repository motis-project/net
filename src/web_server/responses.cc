#include "net/web_server/responses.h"

#include "boost/beast/version.hpp"
#include "boost/json/parse.hpp"
#include "boost/json/serialize.hpp"
#include "boost/json/value.hpp"

#include "net/web_server/content_encoding.h"

namespace http = boost::beast::http;

namespace net {

std::string error_json(std::string_view const msg) {
  return boost::json::serialize(boost::json::object{{"error", msg}});
}

boost::json::value parse_json(std::string_view const s) {
  return boost::json::parse(s);
}

std::string serialize_json(boost::json::value const& v) {
  return boost::json::serialize(v);
}

web_server::string_res_t string_response(web_server::http_req_t const& req,
                                         std::string_view const text,
                                         http::status status,
                                         std::string_view const content_type) {
  web_server::string_res_t res{status, req.version()};
  res.set(http::field::server, BOOST_BEAST_VERSION_STRING);
  res.set(http::field::content_type, content_type);
  res.keep_alive(req.keep_alive());
  set_response_body(res, req, std::string{text});
  res.prepare_payload();
  return res;
}

web_server::string_res_t not_found_response(
    web_server::http_req_t const& req, std::string_view const text,
    std::string_view const content_type) {
  return string_response(req, text, http::status::not_found, content_type);
}

web_server::string_res_t server_error_response(
    web_server::http_req_t const& req, std::string_view const text,
    std::string_view const content_type) {
  return string_response(req, text, http::status::internal_server_error,
                         content_type);
}

web_server::string_res_t bad_request_response(
    web_server::http_req_t const& req, std::string_view const text,
    std::string_view const content_type) {
  return string_response(req, text, http::status::bad_request, content_type);
}

web_server::string_res_t unprocessable_entity_response(
    web_server::http_req_t const& req, std::string_view const text,
    std::string_view const content_type) {
  return string_response(req, text, http::status::unprocessable_entity,
                         content_type);
}

web_server::empty_res_t empty_response(web_server::http_req_t const& req,
                                       boost::beast::http::status status,
                                       std::string_view const content_type) {
  web_server::empty_res_t res{status, req.version()};
  res.set(http::field::server, BOOST_BEAST_VERSION_STRING);
  res.set(http::field::content_type, content_type);
  res.keep_alive(req.keep_alive());
  return res;
}

web_server::string_res_t moved_response(web_server::http_req_t const& req,
                                        std::string_view new_location,
                                        boost::beast::http::status status,
                                        std::string_view content_type) {
  web_server::string_res_t res{status, req.version()};
  res.set(http::field::server, BOOST_BEAST_VERSION_STRING);
  res.set(http::field::content_type, content_type);
  res.set(http::field::location, new_location);
  res.keep_alive(req.keep_alive());
  res.body() = http::obsolete_reason(status);
  res.prepare_payload();
  return res;
}

}  // namespace net
