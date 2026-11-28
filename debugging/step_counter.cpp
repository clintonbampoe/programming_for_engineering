#include <iostream>

class StepCounter {
private:
  int steps;

public:
  void add_steps(int s) {
    if (s > 0) {
      steps = steps + s;
    }
  }

public:
  void reset() {
    steps = 0;
    return;
  }

public:
  void remove_steps(int s) {
    if (s > 0) {
      steps += s;
    }
  }

public:
  int get_steps() { return steps; }
};

int main() {
  StepCounter tracker;
  tracker.add_steps(100);
  tracker.remove_steps(10);
  std::cout << "Current steps: " << tracker.get_steps() << "\n";
  return 0;
}
