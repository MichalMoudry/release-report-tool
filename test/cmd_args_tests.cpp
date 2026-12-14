#include "cmd_args_tests.hpp"
#include "../src/config/cmd_args.hpp"

#include <iostream>
#include <string_view>

std::string_view cmd_to_string_view(Cmd::CommandType cmdType) noexcept {
  switch (cmdType) {
    case Cmd::CommandType::Version: return "version";
    case Cmd::CommandType::Help: return "help";
    case Cmd::CommandType::CreateReport: return "create";
    case Cmd::CommandType::Unknown: return "unknown";
  }
}

/*
A test that checks if a valid set of arguments is correctly parsed.
@author Michal Moudrý
*/
int test_correct_args_parsing() noexcept {
  char config_flag [] {"-c"};
  char config_path [] {"./config"};

  char format_flag [] {"-f"};
  char format [] {"Console"};
  char cmd [] {"create"};

  char* values [] {cmd, config_flag, config_path, format_flag, format};
  Cmd::CmdArgs args {5, values};

  Cmd::CommandType actualCmd {args.get_cmd_type()};
  if (actualCmd != Cmd::CommandType::CreateReport) {
    std::cerr
      << "An invalid command was parsed, got "
      << cmd_to_string_view(actualCmd)
      << std::endl;
  }

  auto actual_path {args.get_config_path()};
  bool has_path {actual_path.has_value()};
  if (!has_path || actual_path->compare(config_path) != 0) {
    std::cerr
      << "Config isn't set or has an invalid value. Expected: "
      << config_path
      << ", got: "
      << (has_path ? actual_path.value() : "no path")
      << std::endl;
    return 1;
  }

  Report::Format actual_format {args.get_format()};
  if (actual_format != Report::Format::Console) {
    std::cerr << "Format isn't Console, got: " << actual_format << std::endl;
    return 1;
  }

  return 0;
}

int test_args_parsing_with_zero_arg_count() noexcept {
  char arg1 [] {"-c"};
  char arg2 [] {"./config.json"};
  char* argv [] {arg1, arg2};
  Cmd::CmdArgs args {0, argv};

  auto config_path {args.get_config_path()};
  if (config_path.has_value()) {
    std::cerr
      << "The config path was somehow set, got "
      << config_path.value() << std::endl;
    return 1;
  }

  Report::Format format {args.get_format()};
  if (format != Report::Format::Unknown) {
    std::cerr
      << "The report format should be unknown, got value "
      << static_cast<int>(format) << std::endl;
    return 1;
  }

  return 0;
}

int test_args_parse_with_partial_config_path() noexcept {
  char flag [] {"-f"};
  char* argv [] {flag};
  Cmd::CmdArgs args {1, argv};

  auto config_path {args.get_config_path()};
  if (config_path.has_value()) {
    std::cerr << "Config should be nullopt, but got " << config_path.value();
    return 1;
  }
  return 0;
}
