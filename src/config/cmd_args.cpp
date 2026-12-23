#include "cmd_args.hpp"

#include <optional>
#include <stdexcept>

namespace Cmd {

CmdArgs::CmdArgs(int argc, char* argv []) :
  m_config_path{std::nullopt},
  m_format{Report::Format::Unknown},
  m_cmd_type{CommandType::Unknown} {
  if (argc <= 1) {
    throw std::domain_error {"Invalid number of arguments"};
  }

  // Parse which command is specified by the user
  std::string cmd_arg {argv[1]};
  if (cmd_arg == "help") {
    m_cmd_type = CommandType::Help;
  } else if (cmd_arg == "version") {
    m_cmd_type = CommandType::Version;
  } else if (cmd_arg == "create") {
    m_cmd_type = CommandType::CreateReport;
    // If the create report command is specified, then try to parse additional
    // arguments
    for (int i = 0; i < argc; i++) {
      std::string current {argv[i]};
      bool is_not_last {i != argc - 1};

      if (current == "-c" && is_not_last) {
        m_config_path = std::make_optional(argv[i + 1]);
      } else if (current == "-f" && is_not_last) {
        std::string input {argv[i + 1]};
        if (input == "Console") {
          m_format = Report::Format::Console;
        }
      }
    }
  }
}

Report::Format CmdArgs::get_format() const noexcept { return m_format; }

std::optional<std::string> CmdArgs::get_config_path() const noexcept {
  return m_config_path;
}

CommandType CmdArgs::get_cmd_type() const noexcept {
  return m_cmd_type;
}

}
