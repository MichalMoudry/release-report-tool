#ifndef _JSON_H_
#define _JSON_H_

#include <fstream>
#include <memory>

#include "config/config.hpp"

namespace Json {

// Uses JSON values as config values from a provided parsed JSON object.
std::unique_ptr<Config::Config> config_from_json(
  std::ifstream& stream
) noexcept;

}

#endif
