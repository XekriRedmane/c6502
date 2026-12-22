// The child processes that `c6502cpp fuzz` runs its seeds in
// (src/processes.h).
#include <chrono>
#include <cstdlib>
#include <string>
#include <thread>

#include "doctest.h"
#include "processes.h"

namespace processes = c6502::processes;

namespace {

constexpr const char* kSleepVar = "C6502_TEST_CHILD_SLEEPS";

bool child_sleeps() {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)
#endif
  const char* v = std::getenv(kSleepVar);
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  return v != nullptr && std::string(v) == "1";
}

void set_child_sleeps(bool on) {
#ifdef _WIN32
  _putenv_s(kSleepVar, on ? "1" : "");
#else
  if (on) {
    setenv(kSleepVar, "1", 1);
  } else {
    unsetenv(kSleepVar);
  }
#endif
}

}  // namespace

// The child that the next case starts: this test binary, running only
// this case, which sleeps when the parent asks it to through the
// environment.
TEST_CASE("processes: a child that sleeps for a minute when asked") {
  if (child_sleeps()) {
    std::this_thread::sleep_for(std::chrono::minutes(1));
  }
}

TEST_CASE("processes: wait_any stops a child that runs past the time limit") {
  const std::string self = processes::self_path("").string();
  set_child_sleeps(true);
  processes::Children children;
  const auto started = std::chrono::steady_clock::now();
  const std::size_t id =
      children.start({self, "-tc=processes: a child that sleeps for a minute when asked"});
  set_child_sleeps(false);
  const processes::Children::Exit e = children.wait_any(std::chrono::milliseconds(1500));
  CHECK(e.id == id);
  CHECK(e.timed_out);
  CHECK(e.status == 1);
  CHECK(std::chrono::steady_clock::now() - started < std::chrono::seconds(30));
  CHECK(children.running() == 0);
}

TEST_CASE("processes: wait_any returns a child that ends within the time limit") {
  const std::string self = processes::self_path("").string();
  set_child_sleeps(false);
  processes::Children children;
  children.start({self, "-tc=processes: a child that sleeps for a minute when asked"});
  const processes::Children::Exit e = children.wait_any(std::chrono::seconds(60));
  CHECK_FALSE(e.timed_out);
  CHECK(e.status == 0);
}

TEST_CASE("processes: the wait for a far deadline is the longest one Windows takes") {
  // `WaitForMultipleObjects` takes a 32-bit count of milliseconds, and
  // a limit past about 49.7 days once wrapped to a short wait.
  using std::chrono::hours;
  using std::chrono::milliseconds;
  CHECK(processes::wait_ms(milliseconds(-5)) == 0);
  CHECK(processes::wait_ms(milliseconds(1500)) == 1500);
  CHECK(processes::wait_ms(milliseconds(0xFFFFFFFE)) == 0xFFFFFFFEu);
  CHECK(processes::wait_ms(hours(24 * 100)) == 0xFFFFFFFEu);
}
