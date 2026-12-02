#include "exporter.hpp"
#include "report.hpp"

#include <iostream>

void export_to_console(
  const std::vector<Repository::ReleaseData>& report_data) {
  for (auto& i : report_data) {
    std::cout << "Release " << i.id << "\n";
  }
}

void Exporter::export_report(
  Report::Format fmt,
  const std::vector<Repository::ReleaseData>& report_data) {
  switch (fmt) {
    case Report::Format::Console:
      export_to_console(report_data);
      break;
  }
}
