#ifndef _EXPORTER_H_
#define _EXPORTER_H_

#include "report.hpp"
#include "repository.hpp"
#include <vector>

namespace Exporter {

void export_report(
  Report::Format fmt,
  const std::vector<Repository::ReleaseData>& report_data
);

}

#endif
