#include "config.hpp"

#include <iomanip>
#include <ios>
#include <iostream>
#include <locale>
#include <sstream>

#define CONFIG_ITEM_HEADER_LEN  21
#define CONFIG_ITEM_DEFAULT_LEN 55

namespace Config {

Config::Config(
  std::string&& url,
  std::string&& access_token,
  std::string&& env,
  std::string&& start_date,
  u_int64_t number_of_months
) : m_url{url},
    m_access_token{access_token},
    m_env{env},
    m_number_of_months{number_of_months} {
  std::tm t {};
  std::istringstream iss {start_date};
  iss.imbue(std::locale());
  iss >> std::get_time(&t, "%Y-%m-%d");
  m_start_date = std::chrono::system_clock::from_time_t(std::mktime(&t));
}

/*
A getter method for obtaining a target URL.
@author Michal Moudrý
*/
std::string_view Config::get_url() const noexcept { return m_url; }

std::string_view Config::get_env() const noexcept { return m_env; }

std::chrono::time_point<std::chrono::system_clock> Config::get_start_date() const noexcept {
  return m_start_date;
}

u_int64_t Config::get_month_count() const noexcept {
  return m_number_of_months;
}

// Prints a configuration line, and truncates it if needed.
void print_config_line(
  const std::string_view header,
  const std::string_view data) noexcept {
  std::cout
    << "| " << std::setw(CONFIG_ITEM_HEADER_LEN) << header;

  if (data.length() > CONFIG_ITEM_DEFAULT_LEN) {
    std::cout << std::setw(52) << data.substr(0, 52) << "...";
  } else {
    std::cout << std::setw(CONFIG_ITEM_DEFAULT_LEN) << data;
  }

  std::cout << " |\n";
}

void Config::pretty_print() const noexcept {
  std::string separator = std::string(80, '-');

  std::cout << separator << '\n';
  std::cout << "| " << std::setw(76) << std::left << "Configuration" << " |\n";
  std::cout << separator << '\n';

  // Print tool version
  std::cout
    << "| " << std::setw(CONFIG_ITEM_HEADER_LEN) << "Tool version:"
    << std::setw(CONFIG_ITEM_DEFAULT_LEN) << Version << " |\n";
  // Print repository URL
  print_config_line("URL:", m_url);
  // TODO: switch to std::boolalpha
  const char* is_access_token_set {m_access_token.empty() ? "false" : "true"};
  std::cout
    << "| " << std::setw(CONFIG_ITEM_HEADER_LEN) << "Is access token set:"
    << std::setw(CONFIG_ITEM_DEFAULT_LEN) << is_access_token_set  << " |\n";
  // Print target environment
  print_config_line("Environment:", m_env);
  // Print report's start date
  std::cout
    << "| " << std::setw(CONFIG_ITEM_HEADER_LEN) << "Start date:"
    << std::setw(CONFIG_ITEM_DEFAULT_LEN) << m_start_date << " |\n";
  // Print a number of months that the report should span
  std::cout
    << "| " << std::setw(CONFIG_ITEM_HEADER_LEN) << "Number of months:"
    << std::setw(CONFIG_ITEM_DEFAULT_LEN) << m_number_of_months << " |\n";

  std::cout << separator << std::endl;
}

}
