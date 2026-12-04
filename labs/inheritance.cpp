#include <iostream>

using namespace std;

void newline();

class Shape {
public:
  float area = 0;
  float perimeter = 0;
};

class Circle : public Shape {
public:
  const float pi = 3.14;

public:
  void calc_area(int radius) {
    cout << "Calcuting area of a circle. \n";
    area = pi * (radius * radius);
    cout << "Area: " << area << "\n";
  }

public:
  void calc_perimeter(int radius) {
    cout << "Calculating perimeter of a circle. \n";
    perimeter = 2 * pi * radius;
    cout << "Perimeter: " << perimeter << "\n";
  }
};

class Triangle : public Shape {
public:
  void calc_area(int base, int height) {
    cout << "Calculating area of a circle. \n";
    area = 0.5 * base * height;
    cout << "Area: " << area << "\n";
  }

  void calc_perimeter(int side) {
    cout << "Calculating perimeter of a circle. \n";
    perimeter = (3 * side);
    cout << "Perimeter: " << perimeter << "\n";
  }
};

int main() {
  Circle my_circle;
  my_circle.calc_area(3);
  my_circle.calc_perimeter(3);
  newline();

  Triangle my_triangle;
  my_triangle.calc_area(3, 3);
  my_triangle.calc_perimeter(3);
  newline();
}

void newline() {
  cout << "\n";
  return;
}
