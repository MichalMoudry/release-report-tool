#include "repository.hpp"
#include "github.hpp"

#include <stdexcept>

namespace Repository {

std::unique_ptr<IDataProvider> init_data_provider(std::string_view url) {
  if (url.contains("github")) {
    return std::make_unique<GitHub::DataProvider>();
  }
  throw std::domain_error("Wasn't able to initialise a data provider");
}

}
