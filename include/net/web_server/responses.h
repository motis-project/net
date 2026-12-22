#pragma once

#include <string>
#include <string_view>

#include "boost/beast/http/status.hpp"
#include "boost/json/fwd.hpp"

#include "net/web_server/web_server.h"

namespace net {

std::string error_json(std::string_view msg);
boost::json::value parse_json(std::string_view);
std::string serialize_json(boost::json::value const&);

web_server::string_res_t string_response(
    web_server::http_req_t const& req, std::string_view text,
    boost::beast::http::status status = boost::beast::http::status::ok,
    std::string_view content_type = "application/json");

web_server::string_res_t not_found_response(
    web_server::http_req_t const& req, std::string_view text = "Not found",
    std::string_view content_type = "application/json");

web_server::string_res_t server_error_response(
    web_server::http_req_t const& req,
    std::string_view text = "Internal server error",
    std::string_view content_type = "application/json");

web_server::string_res_t bad_request_response(
    web_server::http_req_t const& req, std::string_view text = "Bad request",
    std::string_view content_type = "application/json");

web_server::string_res_t unprocessable_entity_response(
    web_server::http_req_t const& req,
    std::string_view text = "Unprocessable entity",
    std::string_view content_type = "application/json");

web_server::empty_res_t empty_response(
    web_server::http_req_t const& req,
    boost::beast::http::status status = boost::beast::http::status::ok,
    std::string_view content_type = "application/json");

web_server::string_res_t moved_response(
    web_server::http_req_t const& req, std::string_view new_location,
    boost::beast::http::status status =
        boost::beast::http::status::moved_permanently,
    std::string_view content_type = "application/json");

}  // namespace net
