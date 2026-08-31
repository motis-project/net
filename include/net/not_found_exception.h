#pragma once

#include <stdexcept>
#include <string>

#include "boost/json/object.hpp"

namespace net {
struct not_found_exception : public std::runtime_error {
  using std::runtime_error::runtime_error;

  not_found_exception(std::string const& msg, boost::json::object payload)
      : std::runtime_error{msg}, payload_{std::move(payload)} {}

  // merged into the JSON error response body next to the "error" message
  boost::json::object payload_;
};
}  // namespace net
