#include <chrono>
#include <iostream>
#include <thread>

using namespace std;

class Stopwatch {
private:
  int seconds = 0;

public:
  Stopwatch(int sec) {
    cout << "Stopwatch started. \n";
    count(sec);
  }

  ~Stopwatch() {
    cout << "Stopwatch ended. \n";
    return;
  }

public:
  void count(int count_to) {
    for (int i = 0; i < count_to; i++) {
      seconds++;
      cout << seconds << " second(s) \n";
      this_thread::sleep_for(chrono::seconds(1));
    }
  }
};

int main() {
  Stopwatch timer(5);
  return 0;
}
