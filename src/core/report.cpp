#include "report.hpp"

namespace Report {

std::ostream& operator<<(std::ostream& os, Report::Format format) noexcept {
  switch (format) {
    case Format::Console: os << "Console"; break;
    default: os << "Unknown";
  }
  return os;
}

void generate(
  std::stop_token st,
  std::promise<Result> &promise,
  Format fmt,
  const Repository::IDataProvider* const data_provider) {
  promise.set_value(Result::Undetermined);
  /*if (!st.stop_requested()) {
    auto url {cfg->get_url()};
    std::unique_ptr<Repository::IDataProvider> data_fetcher {nullptr};
    if (url.contains("github")) {
      data_fetcher = std::make_unique<GitHub::DataProvider>();
    }

    promise.set_value(Result::Undetermined);
  }*/
}

}
