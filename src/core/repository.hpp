#ifndef _REPOSITORY_H_
#define _REPOSITORY_H_

#include <string>
#include <vector>

namespace Repository {

/*
An enum containing supported repositories for the release report.
@author Michal Moudrý
*/
enum Type { Unknown = 0, GitHub = 1 };

struct ReleaseData final {
  long long int id;
  std::vector<std::string> approvers;
  std::string created_at;
  std::string updated_at;
};

}

#endif
