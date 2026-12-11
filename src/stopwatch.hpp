#ifndef _STOPWATCH_H_
#define _STOPWATCH_H_

#include <chrono>
#include <optional>

// A class that keeps a track of time between two time points.
class Stopwatch final {
private:
  std::optional<std::chrono::time_point<std::chrono::steady_clock>> m_end;
  std::optional<std::chrono::time_point<std::chrono::steady_clock>> m_start;

public:
  Stopwatch(bool shouldRun = false);

  // Starts the stopwatch.
  void Start() noexcept;
  // Stops stopwatch's time measuring.
  void Stop() noexcept;
  // A span of time that's elapsed between start and stop operations.
  std::chrono::duration<double> Elapsed();
};

#endif
