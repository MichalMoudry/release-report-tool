#ifndef _REPOSITORY_H_
#define _REPOSITORY_H_

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "../config/config.hpp"

namespace Repository {

/*
An enum containing supported repositories for the release report.
@author Michal Moudrý
*/
enum struct Type { GitHub = 0 };

struct ReleaseData final {
  long long int id;
  std::vector<std::string> approved_by;
  std::string created_at;
  std::string updated_at;
};

class IDataProvider {
public:
  virtual ~IDataProvider() {};
//  virtual std::unordered_map<std::string, std::string> get_request_headers()
//    = 0;
  virtual std::vector<ReleaseData> get_release_data(const Config::Config& cfg)
    = 0;
};

/*
A function for initialising a data provider for release data.
@author Michal Moudrý
*/
std::unique_ptr<IDataProvider> init_data_provider(std::string_view url);

}

#endif
