#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <type_traits>

enum class Phase { kWork, kShortRest, kLongRest };

struct State {
  std::string mode = "pomodoro";
  std::chrono::minutes work_time = std::chrono::minutes{25};
  std::chrono::minutes short_rest = std::chrono::minutes{5};
  std::chrono::minutes long_rest = std::chrono::minutes{10};
};

std::string RequireValue(int argc, char* argv[], int& i,
                         const std::string& option) {
  if (i + 1 >= argc) {
    throw std::runtime_error("Expected value after " + option);
  }

  return argv[++i];
}

State ParseArgs(int argc, char* argv[]) {
  State config;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];

    if (arg == "--mode" || arg == "-m") {
      config.mode = RequireValue(argc, argv, i, arg);
    } else if (arg == "--work_time" || arg == "-w") {
      int value = std::stoi(RequireValue(argc, argv, i, arg));
      config.work_time = std::chrono::minutes(value);
    } else if (arg == "--short_rest" || arg == "-s") {
      int value = std::stoi(RequireValue(argc, argv, i, arg));
      config.short_rest = std::chrono::minutes(value);
    } else if (arg == "--long_rest" || arg == "-l") {
      int value = std::stoi(RequireValue(argc, argv, i, arg));
      config.long_rest = std::chrono::minutes(value);
    } else {
      throw std::runtime_error("Unknown argument: " + arg);
    }
  }

  return config;
}

void RunTimer(std::chrono::minutes time, const std::string& phase) {
  auto start = std::chrono::steady_clock::now();
  auto end = std::chrono::steady_clock::now();
  while (end - start < time) {
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    auto secs =
        std::chrono::duration_cast<std::chrono::seconds>(time - (end - start));
    std::cout << "\r\033[KCurrent phase: " << phase
              << ". Elapsed: " << (secs.count() / 3600) << "H"
              << ((secs.count() % 3600) / 60) << "M" << (secs.count() % 60)
              << "S" << std::flush;
    end = std::chrono::steady_clock::now();
    std::flush(std::cout);
  }
}

int main(int argc, char* argv[]) {
  State config;
  config = ParseArgs(argc, argv);

  Phase curr_phase = Phase::kWork;
  std::size_t epochs = 0;
  while (true) {
    switch (curr_phase) {
      case Phase::kWork:
        RunTimer(config.work_time, "Work");
        ++epochs;
        if (epochs % 4 == 0) {
          curr_phase = Phase::kLongRest;
        } else {
          curr_phase = Phase::kShortRest;
        }
        break;
      case Phase::kShortRest:
        RunTimer(config.short_rest, "Short Rest");
        curr_phase = Phase::kWork;
        break;
      case Phase::kLongRest:
        RunTimer(config.long_rest, "Long Rest");
        curr_phase = Phase::kWork;
        break;
    }
  }

  return 0;
}
