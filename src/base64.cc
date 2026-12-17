#include "net/base64.h"

#include <algorithm>
#include <iterator>

#include "boost/archive/iterators/base64_from_binary.hpp"
#include "boost/archive/iterators/binary_from_base64.hpp"
#include "boost/archive/iterators/ostream_iterator.hpp"
#include "boost/archive/iterators/remove_whitespace.hpp"
#include "boost/archive/iterators/transform_width.hpp"

using namespace boost::archive::iterators;

using it_binary_t = transform_width<
    binary_from_base64<remove_whitespace<std::string::const_iterator>>, 8, 6>;
using base64_text = base64_from_binary<transform_width<const char*, 6, 8>>;

namespace net {

// From http://stackoverflow.com/a/10973348
std::string decode_base64(std::string base64) {
  auto const padding = static_cast<std::size_t>(
      count(base64.begin(), base64.end(), '='));

  // replace '=' by base64 encoding of '\0'
  std::replace(base64.begin(), base64.end(), '=', 'A');

  // decode
  std::string result(it_binary_t(base64.begin()), it_binary_t(base64.end()));

  // erase padding '\0' characters
  result.erase(result.end() - std::min(padding, result.size()), result.end());

  return result;
}

// From http://stackoverflow.com/a/7053808
std::string encode_base64(std::string const& plain) {
  auto encoded = std::string{};
  encoded.reserve(((plain.size() + 2U) / 3U) * 4U);
  std::copy(base64_text(plain.c_str()),
            base64_text(plain.c_str() + plain.size()),
            std::back_inserter(encoded));
  encoded.append((3U - (plain.size() % 3U)) % 3U, '=');
  return encoded;
}

}  // namespace net