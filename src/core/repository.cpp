#include "repository.hpp"

namespace Repository {

std::string_view url_to_string(Type type) noexcept {
  switch (type) {
  case GitHub:
    return "GitHub";
  case Unknown:
    return "Unknown";
  }
}

}
