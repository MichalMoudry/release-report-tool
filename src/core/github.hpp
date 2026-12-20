#ifndef _GITHUB_H_
#define _GITHUB_H_

#include "repository.hpp"
#include <vector>

namespace GitHub {

class DataProvider final : public Repository::IDataProvider {
public:
  std::vector<Repository::ReleaseData> get_release_data(
    const Config::Config& cfg
  ) override;
};

}

#endif
