#ifndef _CMD_ARGS_H_
#define _CMD_ARGS_H_

#include <optional>
#include <string>

#include "../core/report.hpp"

namespace Cmd {

/*
An enum containg a set of commands that this app can execute.
*/
enum struct CommandType {
  Unknown = 0,
  Help = 1,
  Version = 2,
  CreateReport = 3
};

/*
A class that holds required command-line arguments.
@author Michal Moudrý
*/
class CmdArgs final {
private:
  std::optional<std::string> m_config_path;
  Report::Format m_format;
  CommandType m_cmd_type;

public:
  // A constructor for initialising the class from program's own arguments.
  CmdArgs(int argc, char* argv[]);

  // Returns a path to config file that a user specified.
  std::optional<std::string> get_config_path() const noexcept;

  /*
  Returns a format of the release report. This is specified by the user, and
  can be unknown.
  */
  Report::Format get_format() const noexcept;

  CommandType get_cmd_type() const noexcept;
};

}

#endif
