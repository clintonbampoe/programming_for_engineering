#include <iostream>
#include <string>

using namespace std;

void newline();

class Student {
private:
  string name;
  int index_number;
  int score;

public:
  Student() {
    cout << "Default constructor called.\n";
    name = "Unknown";
    index_number = 0;
    score = 0;
  }

  Student(string n, int idx) {
    cout << "Name and index constructor called.\n";
    name = n;
    score = 0;
    if (idx <= 0) {
      cout << "Index number rejected must be greater than 0.";
      index_number = 0;
    } else {
      index_number = idx;
    }
  }

  Student(string n, int idx, int s) {
    cout << "Full constructor called.\n";
    name = n;
    if (s < 0 || s > 100) {
      cout << "Score rejected: must be between 0 and 100. Score set to 0.\n";
      score = 0;
    } else {
      score = s;
    }

    if (idx <= 0) {
      cout << "Index number rejected must be greater than 0. Setting to 0.\n";
      index_number = 0;
    } else {
      index_number = idx;
    }
  }

public:
  void display() {
    cout << "Name: " << name << "\n";
    cout << "Index Number: " << index_number << "\n";
    cout << "Score :" << score << "\n";
    if (score >= 50) {
      cout << "Status: Pass\n";
    } else {
      cout << "Status: Fail\n";
    }
  }
};

int main() {
  cout << "--- Test 1: Default Constructor ---\n";
  Student s1;
  s1.display();
  newline();

  cout << "--- Test 2: Name and Index Constructor ---\n";
  Student s2("Ama", 1042);
  s2.display();
  newline();

  cout << "--- Test 3: Full Constructor (Valid) ---\n";
  Student s3("Kwame", 1043, 78);
  s3.display();
  newline();

  cout << "--- Test 4: Full Constructor (Invalid Score) ---\n";
  Student s4("Yaw", 1044, 150);
  s4.display();
  newline();

  cout << "--- Test 5: Full Constructor (Invalid Index) ---\n";
  Student s5("Efua", -5, 65);
  s5.display();

  return 0;
}

void newline() {
  cout << "\n";
  return;
}
