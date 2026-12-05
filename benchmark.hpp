#include <chrono>
#include <functional>
#include <utility>

template <typename Func, typename... Args>
auto measureTime(Func &&func, Args &&...args) {
  auto start{std::chrono::steady_clock::now()};
  std::invoke(std::forward<Func>(func), std::forward<Args>(args)...);
  auto end{std::chrono::steady_clock::now()};
  return std::chrono::duration<double, std::milli>(end - start).count();
}
