#include <exception>
#include <fstream>
#include <functional>
#include <future>
#include <memory>
#include <print>
#include <nlohmann/json.hpp>
#include <thread>

#include "config/cmd_args.hpp"
#include "config/config.hpp"
#include "core/report.hpp"
#include "json.hpp"
#include "repository.hpp"
#include "stopwatch.hpp"

int help();
int version();
int create_report(const Cmd::CmdArgs& args);

int main(int argc, char* argv[]) {
  Cmd::CmdArgs args {argc, argv};

  switch (args.get_cmd_type()) {
    case Cmd::CommandType::Help:
      return help();
    case Cmd::CommandType::Version:
      return version();
    case Cmd::CommandType::CreateReport:
      return create_report(args);
    default:
      std::println("[Error] Unknown command");
      return 1;
  }
}

int help() {
  const char* help {
    "Usage: rrt [command] [options]\n"
    "Commands:\n"
    "  create           \n"
    "  help             Prints\n"
    "  version          \n"
    "General options:\n"
    "  --help           Print command specific usage"
  };
  std::println("{}", help);
  return 0;
}

int version() {
  std::println("{}", Config::Version);
  return 0;
}

int create_report(const Cmd::CmdArgs& args) {
  auto config_file_path {args.get_config_path()};
  // TODO: add config file path length validation
  if (!config_file_path.has_value()) {
    std::println("[Error] Path to a config file is missing");
    return 1;
  }

  Report::Format report_format {args.get_format()};
  if (report_format == Report::Format::Unknown) {
    std::println("[Error] Unknown format");
    return 1;
  }

  std::ifstream file_input {config_file_path.value()};
  if (!file_input.is_open()) {
    std::println("[Error] The config file couldn't be opened");
    return 1;
  }

  std::unique_ptr<Config::Config> config = nullptr;
  try {
    config = Json::config_from_json(nlohmann::json::parse(file_input));
  } catch (const std::exception& e) {
    std::println("[Error] Failed to parse config, reason:\n{}", e.what());
    file_input.close();
    return 1;
  }
  if (config == nullptr) { // || !config->is_valid()
    std::println("[Error] The configuration is null or isn't valid");
    file_input.close();
    return 1;
  }

  file_input.close();
  config->pretty_print();

  std::promise<Report::Result> report_result_promise;
  std::future<Report::Result> rr_future {report_result_promise.get_future()};
  Stopwatch sw {true};

  std::println("Creating the report...");
  std::jthread report_thread {
    Report::generate,
    std::ref(report_result_promise),
    report_format,
    Repository::init_data_provider(config->get_url()).get()
  };

  rr_future.get();
  sw.Stop();
  std::println("Report finished, took: {}", sw.Elapsed());

  return 0;
}
