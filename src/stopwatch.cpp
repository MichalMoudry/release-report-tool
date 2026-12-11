#include "stopwatch.hpp"

#include <chrono>

Stopwatch::Stopwatch(bool shouldRun) {
  if (shouldRun) {
    Start();
  }
}

void Stopwatch::Start() noexcept {
  m_start = std::chrono::steady_clock::now();
}

void Stopwatch::Stop() noexcept {
  m_end = std::chrono::steady_clock::now();
}

std::chrono::duration<double> Stopwatch::Elapsed() {
  return m_end.has_value() && m_start.has_value()
    ? m_end.value() - m_start.value()
    : std::chrono::duration<double>::zero();
}
