# C++ Laboratory Guide: Programming for Engineering Applications

**Scope:** Single-file C++ programs that bridge prior C knowledge with core C++ paradigms, basic object-oriented design, linear data structures, and file operations.

**Format:** Each session opens with a 15-minute recap and review of the previous project (not written here). The three written sections for each week are:

1. **Debug & Review** (15 min): a snippet that compiles but misbehaves, using a concept from the previous week.
2. **Guided Lab** (30 min): the week's concept as working code, led by the Teaching Assistant.
3. **Project** (remainder of class, finished at home): an independent single-file program that applies the week's concept.

Weekly projects build toward the capstone, which is issued in Week 10 and combines the concepts from all the projects. Assessment: projects 50%, debugging exercises 20%, capstone 30%.


## Contents

| Week | Topic | Debug & Review | Guided Lab | Project |
|------|-------|------------------|-----|------------|
| [3](#week-3-recap-on-c-concepts-input--output-and-data-types) | C recap, I/O, data types | C fundamentals | Types and Streams | Console Score Analyzer |
| [4](#week-4-functions-overloading-recursion-pass-by-reference) | Functions | C++ I/O & data types | Overloading, Recursion, References | Engineering Utility Calculator |
| [5](#week-5-pointers-references-and-dynamic-allocation) | Pointers & dynamic memory | Functions | Pointers, Heap Memory, and RAII | Dynamic Array Statistics Tracker |
| [6](#week-6-introduction-to-oop-objects-and-classes) | Objects & classes | Pointers & dynamic memory | First Class | Encapsulated Bank Account |
| [7](#week-7-constructors-destructors-and-object-lifetime) | Constructors & destructors | OOP basics | Watching Object Lifetime | Scope-Based Session Timer |
| [8](#week-8-inheritance-and-polymorphism) | Inheritance & polymorphism | Constructors & destructors | Inheritance and Virtual Dispatch | Employee Payroll Hierarchy |
| [9](#week-9-abstraction--object-oriented-design) | Abstraction | Inheritance & polymorphism | Programming to an Interface | Abstract Shape Renderer |
| [10](#week-10-introduction-to-data-structures-list-stack-queue) | Lists, stacks, queues | Abstraction & interfaces | Stack vs Queue | Array-Backed Task List Manager |
| [11](#week-11-file-io-errors--exceptions-input-validation) | File I/O & validation | Lists, stacks & queues | Files and Exceptions | Persistent Temperature Logger |

---

## Week 3: Recap on C Concepts, Input & Output, and Data Types

### 1. Debug & Review: C Fundamentals

**Problem:** This C-style program computes the total and average of 5 sensor readings stored in an array. It compiles cleanly, but the output is wrong. Find and fix the logic and semantic flaws.

```cpp
#include <cstdio>

int main() {
    int readings[5] = {12, 15, 14, 10, 19};
    int sum;

    for (int i = 0; i <= 5; i++) {
        sum += readings[i];
    }

    int average = sum / 5;

    printf("Total: %d\n", sum);
    printf("Average: %d\n", average);
    return 0;
}
```

**Diagnostic notes**

1. **Uninitialized accumulator (semantic):** `sum` has no initial value, so it accumulates on top of indeterminate stack memory. Initialize it to `0`.
2. **Out-of-bounds array access (logic):** `i <= 5` reads `readings[5]`, past the valid indices `0` to `4`. Use `i < 5`.
3. **Integer truncation (logic):** `sum / 5` discards the fractional part. Declare `average` as `double` and divide by `5.0`.

### 2. Guided Lab: Types and Streams

**Led by the Teaching Assistant.** Reads mixed input with `std::cin`, shows integer versus floating-point division, and uses `static_cast`. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>
#include <string>

int main() {
    std::string name;
    int count;
    double price;
    char grade;

    std::cout << "Name: ";
    std::getline(std::cin, name);
    std::cout << "Count, price, grade: ";
    std::cin >> count >> price >> grade;

    double total = count * price;
    std::cout << name << " owes " << total << " (grade " << grade << ")\n";

    std::cout << "7 / 2 = " << 7 / 2 << "\n";
    std::cout << "7 / 2.0 = " << 7 / 2.0 << "\n";
    std::cout << "cast: " << static_cast<double>(7) / 2 << "\n";
    std::cout << "'A' as int: " << static_cast<int>('A') << "\n";
    std::cout << "sizeof int/double/char: " << sizeof(int) << "/"
              << sizeof(double) << "/" << sizeof(char) << "\n";
    return 0;
}
```

### 3. Project: Console Score Analyzer

**Objective:** Move from C standard I/O (`printf`/`scanf`) to C++ streams (`std::cout`/`std::cin`) and apply explicit type casting.

**Requirements:** Write a single-file C++ program that prompts the user for 5 examination scores (integers from 0 to 100). After all scores are entered, the program must:

1. Compute the cumulative sum.
2. Compute the exact arithmetic mean, keeping decimal places with `static_cast<double>`.
3. Find and display the highest score.
4. Print the results with `std::cout` and clear prompts. Focus on type accuracy, not table formatting.

---

## Week 4: Functions (Overloading, Recursion, Pass-by-Reference)

### 1. Debug & Review: C++ I/O & Data Types (Week 3)

**Problem:** This program calculates a student's percentage score and displays their full name. It compiles, but it always prints `0%` and cuts off names that contain spaces. Fix both issues.

```cpp
#include <iostream>
#include <string>

int main() {
    int pointsEarned = 42;
    int totalPoints = 50;
    std::string studentName;

    std::cout << "Enter student full name: ";
    std::cin >> studentName;

    double percentage = (pointsEarned / totalPoints) * 100;

    std::cout << "Student: " << studentName << "\n";
    std::cout << "Score: " << percentage << "%\n";
    return 0;
}
```

**Diagnostic notes**

1. **Integer division (logic):** `pointsEarned / totalPoints` evaluates `42 / 50` as `0` before the multiplication. Use `static_cast<double>(pointsEarned) / totalPoints * 100`.
2. **Whitespace delimiting (semantic):** `std::cin >> studentName` stops at the first whitespace character, which truncates surnames. Use `std::getline(std::cin, studentName)`.

### 2. Guided Lab: Overloading, Recursion, References

**Led by the Teaching Assistant.** Shows two overloads, a recursive function, and the difference between pass-by-value and pass-by-reference. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>

int maxOf(int a, int b) { return a > b ? a : b; }
double maxOf(double a, double b) { return a > b ? a : b; }

int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

void addOneByValue(int x) { x++; }
void addOneByRef(int& x) { x++; }

int main() {
    std::cout << maxOf(3, 8) << " " << maxOf(2.5, 1.5) << "\n";
    std::cout << "5! = " << factorial(5) << "\n";

    int n = 10;
    addOneByValue(n);
    std::cout << "after by value: " << n << "\n";
    addOneByRef(n);
    std::cout << "after by ref: " << n << "\n";
    return 0;
}
```

### 3. Project: Engineering Utility Calculator

**Objective:** Use function overloading, recursion, and pass-by-reference.

**Requirements:** Write a single-file C++ program with these parts:

1. **Overloaded area functions.** Define three functions named `calculateArea`:
    * One taking a single `double radius`, returning the area of a circle (πr²).
    * One taking two `double` parameters (`length`, `width`), returning the area of a rectangle.
    * One taking two `double` parameters (`base`, `height`) plus an `int` or `char` discriminator, returning the area of a triangle (0.5 × base × height).
2. **Recursive power function.** Implement `int power(int base, int exp)` recursively, without `<cmath>`. Assume `exp >= 0`.
3. **Pass-by-reference swap.** Implement `void swapValues(double& a, double& b)`. In `main()`, read two values from the user, swap them, and print them before and after to show the originals changed.

---

## Week 5: Pointers, References, and Dynamic Allocation

### 1. Debug & Review: Functions (Week 4)

**Problem:** This program uses recursion to sum the integers from `n` down to `1`, and a helper to double a score. It crashes with a stack overflow, and the score never changes. Fix both defects.

```cpp
#include <iostream>

int sumDown(int n) {
    return n + sumDown(n - 1);
}

void doubleScore(int score) {
    score = score * 2;
}

int main() {
    int myScore = 15;
    doubleScore(myScore);
    std::cout << "Doubled score: " << myScore << "\n";
    std::cout << "Sum: " << sumDown(5) << "\n";
    return 0;
}
```

**Diagnostic notes**

1. **Missing base case (logic):** `sumDown` never stops, so the recursion exhausts the call stack. Start the function with `if (n <= 0) return 0;`.
2. **Unintended pass-by-value (semantic):** `doubleScore` modifies a local copy. Change the signature to `void doubleScore(int& score)`.

### 2. Guided Lab: Pointers, Heap Memory, and RAII

**Led by the Teaching Assistant.** Shows pointers and references, `new`/`delete`, and a small RAII class that owns a buffer and frees it automatically. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>

// RAII: the constructor acquires the buffer, the destructor always releases it
class Buffer {
    int* data;
    int size;

public:
    Buffer(int n) : data(new int[n]()), size(n) {}
    ~Buffer() {
        delete[] data;
        std::cout << "buffer freed\n";
    }
    Buffer(const Buffer&) = delete;
    Buffer& operator=(const Buffer&) = delete;

    int& at(int i) { return data[i]; }
    int length() const { return size; }
};

int main() {
    int x = 10;
    int* p = &x;
    int& r = x;
    *p = 20;
    r++;
    std::cout << "x=" << x << " via p=" << *p << " via r=" << r << "\n";

    int* single = new int(42);
    std::cout << *single << "\n";
    delete single;
    single = nullptr;

    int* arr = new int[3]{1, 2, 3};
    for (int i = 0; i < 3; i++) std::cout << *(arr + i) << " ";
    std::cout << "\n";
    delete[] arr;

    {
        Buffer buf(4);
        for (int i = 0; i < buf.length(); i++) buf.at(i) = i * i;
        std::cout << "buf[3]=" << buf.at(3) << "\n";
    }
    return 0;
}
```

### 3. Project: Dynamic Array Statistics Tracker

**Objective:** Manage heap memory with `new[]` and `delete[]` when the array size is only known at runtime.

**Requirements:** Write a single-file C++ program that processes a variable-length sensor dataset:

1. Ask the user how many readings they will enter. Reject values less than 1 and re-prompt.
2. Allocate a `double` array of exactly that size on the heap with `new[]`.
3. Fill the array with the user's measurements.
4. Loop over the array to compute and display the **minimum**, **maximum**, and **mean**.
5. Release the memory with `delete[]` before the program ends.

---

## Week 6: Introduction to OOP (Objects and Classes)

### 1. Debug & Review: Pointers & Dynamic Memory (Week 5)

**Problem:** This program allocates a dynamic array of 4 integers, fills it with multiples of 10, and prints them. It compiles, but it corrupts the heap and cleans up incorrectly. Fix the two errors.

```cpp
#include <iostream>

int main() {
    int size = 4;
    int* data = new int[size];

    for (int i = 0; i <= size; i++) {
        data[i] = (i + 1) * 10;
    }

    for (int i = 0; i < size; i++) {
        std::cout << data[i] << " ";
    }
    std::cout << "\n";

    delete data;
    return 0;
}
```

**Diagnostic notes**

1. **Heap buffer overflow (logic):** `i <= size` writes to `data[4]`, outside the allocated range `0` to `3`. Use `i < size`.
2. **Mismatched deallocation (semantic):** Memory from `new[]` must be freed with `delete[]`, not scalar `delete`.

### 2. Guided Lab: First Class

**Led by the Teaching Assistant.** Turns data plus behavior into a class with private members, validated setters, and `const` getters. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>
#include <string>

class Student {
private:
    std::string name;
    int grade;

public:
    void set(std::string n, int g) {
        name = n;
        grade = (g >= 0 && g <= 100) ? g : 0;
    }
    std::string getName() const { return name; }
    int getGrade() const { return grade; }
    bool passed() const { return grade >= 50; }
};

int main() {
    Student s;
    s.set("Ama", 72);
    std::cout << s.getName() << ": " << s.getGrade()
              << (s.passed() ? " pass\n" : " fail\n");

    s.set("Kofi", 150);  // rejected, grade becomes 0
    std::cout << s.getName() << ": " << s.getGrade() << "\n";
    return 0;
}
```

### 3. Project: Encapsulated Bank Account

**Objective:** Move from procedural C structs to encapsulated C++ classes with controlled state changes.

**Requirements:** Write a single-file C++ program with a `BankAccount` class:

1. **Private members:** `accountHolder` (`std::string`) and `balance` (`double`), both `private`.
2. **Public interface:**
    * `setupAccount(std::string name, double initialBalance)` sets the holder's name and starting balance. If `initialBalance` is negative, use `0.0`.
    * `deposit(double amount)` adds to `balance` only if `amount > 0`. Otherwise it prints a warning.
    * `withdraw(double amount)` subtracts `amount` only if `amount > 0` and `amount <= balance`. Otherwise it rejects the withdrawal and prints why.
    * `displayBalance()` prints the holder's name and current balance.
3. In `main()`, create an account and test a deposit, a valid withdrawal, and an overdraft attempt.

---

## Week 7: Constructors, Destructors, and Object Lifetime

### 1. Debug & Review: OOP Basics (Week 6)

**Problem:** This class tracks step counts. The counter starts at a garbage value, and removing steps increases the total instead. Fix the implementation.

```cpp
#include <iostream>

class StepCounter {
private:
    int steps;

public:
    void addSteps(int s) {
        if (s > 0) steps += s;
    }

    void reset() {
        steps = 0;
    }

    void removeSteps(int s) {
        if (s > 0) {
            steps = steps + s;
        }
    }

    int getSteps() {
        return steps;
    }
};

int main() {
    StepCounter tracker;
    tracker.addSteps(100);
    tracker.removeSteps(30);
    std::cout << "Current steps: " << tracker.getSteps() << "\n";
    return 0;
}
```

**Diagnostic notes**

1. **Uninitialized member (semantic):** `steps` has no value when the object is created, so `steps += s` starts from indeterminate memory. Write `int steps = 0;` in the class definition.
2. **Inverted operator (logic):** `removeSteps` uses `+` where it needs `-`.

### 2. Guided Lab: Watching Object Lifetime

**Led by the Teaching Assistant.** Prints a message on every construction, copy, and destruction so the order is visible. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>
#include <string>

class Tracer {
    std::string name;

public:
    Tracer() : name("default") { std::cout << name << " created\n"; }
    Tracer(std::string n) : name(n) { std::cout << name << " created\n"; }
    Tracer(const Tracer& o) : name(o.name + " (copy)") {
        std::cout << name << " created\n";
    }
    ~Tracer() { std::cout << name << " destroyed\n"; }
};

void byValue(Tracer t) { std::cout << "inside byValue\n"; }

int main() {
    Tracer a("A");
    {
        Tracer b("B");
        std::cout << "leaving block\n";
    }
    byValue(a);

    Tracer* c = new Tracer("C");
    delete c;  // without this, C's destructor never runs

    std::cout << "end of main\n";
    return 0;
}
```

### 3. Project: Scope-Based Session Timer

**Objective:** Observe deterministic object lifetimes, member initialization lists, and automatic cleanup in destructors.

**Requirements:** Write a single-file C++ program with a `SessionLogger` class that uses `<ctime>`:

1. **Constructor:** Takes a `std::string taskName` and stores it through a member initialization list. It records the start time with `std::time(nullptr)` and prints `"[Task Name] started."`
2. **`checkElapsed()`:** Computes `std::time(nullptr) - startTime` and prints the elapsed seconds.
3. **Destructor (`~SessionLogger`):** Runs automatically when the object leaves scope. It computes the total elapsed time and prints `"[Task Name] finished. Total duration: X seconds."`
4. In `main()`, create the logger inside a nested `{ ... }` block and pause (for example with `std::cin.get()`). Confirm that the destructor message appears when execution leaves the block.

---

## Week 8: Inheritance and Polymorphism

### 1. Debug & Review: Constructors & Destructors (Week 7)

**Problem:** This class sets a box's `width`, `height`, and computed `area` in its constructor initialization list. Even though the inputs are `5` and `4`, `area` prints a garbage value. Find the cause.

```cpp
#include <iostream>

class Box {
private:
    int area;
    int width;
    int height;

public:
    Box(int w, int h) : width(w), height(h), area(width * height) {}

    void print() {
        std::cout << width << "x" << height << " -> Area: " << area << "\n";
    }
};

int main() {
    Box b(5, 4);
    b.print();
    return 0;
}
```

**Diagnostic notes**

1. **Member initialization order (semantic):** Members are initialized in the order they are *declared* in the class (`area`, `width`, `height`), not the order in the initialization list. So `area(width * height)` runs before `width` and `height` have values. Declare `width` and `height` before `area`, or compute `area` in the constructor body. Compiling with `-Wall` shows a `-Wreorder` warning for this.

### 2. Guided Lab: Inheritance and Virtual Dispatch

**Led by the Teaching Assistant.** Shows protected members, constructor/destructor order, `virtual`/`override`, and calls through base pointers. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>
#include <string>

class Animal {
protected:
    std::string name;

public:
    Animal(std::string n) : name(n) { std::cout << "Animal ctor\n"; }
    virtual ~Animal() { std::cout << "Animal dtor\n"; }
    virtual void speak() const { std::cout << name << " makes a sound\n"; }
    void describe() const { std::cout << name << " is an animal\n"; }
};

class Dog : public Animal {
public:
    Dog(std::string n) : Animal(n) { std::cout << "Dog ctor\n"; }
    ~Dog() override { std::cout << "Dog dtor\n"; }
    void speak() const override { std::cout << name << " says Woof\n"; }
};

class Cat : public Animal {
public:
    Cat(std::string n) : Animal(n) {}
    void speak() const override { std::cout << name << " says Meow\n"; }
};

int main() {
    Animal* pets[2] = { new Dog("Rex"), new Cat("Tom") };
    for (Animal* p : pets) {
        p->speak();     // runtime dispatch: Woof, then Meow
        p->describe();  // not virtual: always the Animal version
    }
    for (Animal* p : pets) delete p;
    return 0;
}
```

### 3. Project: Employee Payroll Hierarchy

**Objective:** Remove duplicated code with inheritance and get runtime polymorphism from `virtual` methods and base class pointers.

**Requirements:** Write a single-file C++ payroll system:

1. **Base class `Employee`:** Protected `name` (`std::string`) and `id` (`int`), a constructor, a `virtual double calculatePay()` returning `0.0`, and a `virtual ~Employee()` destructor.
2. **Derived class `SalariedEmployee`:** Adds `monthlySalary` and overrides `calculatePay()` to return it.
3. **Derived class `HourlyEmployee`:** Adds `hourlyRate` and `hoursWorked` and overrides `calculatePay()` to return `hourlyRate * hoursWorked`.
4. **Polymorphic dispatch in `main()`:** Store pointers to a mix of `SalariedEmployee` and `HourlyEmployee` objects in an `Employee*` array. Loop over it, call `calculatePay()` on each element, and print the results. Then `delete` every element, which works correctly only because the base destructor is virtual.

---

## Week 9: Abstraction & Object-Oriented Design

### 1. Debug & Review: Inheritance & Polymorphism (Week 8)

**Problem:** This program activates a `SmartLight` through a base `Device` pointer. It compiles and runs, but prints `"Generic device powered on"` instead of the derived message. Fix it.

```cpp
#include <iostream>

class Device {
public:
    virtual void powerOn() {
        std::cout << "Generic device powered on\n";
    }
};

class SmartLight : public Device {
public:
    void poweron() {
        std::cout << "SmartLight is glowing bright\n";
    }
};

int main() {
    Device* d = new SmartLight();
    d->powerOn();
    delete d;
    return 0;
}
```

**Diagnostic notes**

1. **Method hiding from a signature mismatch (semantic):** `SmartLight` declares `poweron()` (lowercase `o`), not `powerOn()`. It does not match the base method, so it is a new function and not an override. Dynamic dispatch therefore calls `Device::powerOn()`. Rename it to `powerOn()` and mark it `override`, so a typo like this becomes a compile error.
2. **Missing virtual destructor (semantic):** `Device` has virtual functions but a non-virtual destructor, and the program deletes a `SmartLight` through a `Device*`. That is undefined behavior. Add `virtual ~Device() = default;`.

### 2. Guided Lab: Programming to an Interface

**Led by the Teaching Assistant.** Defines an abstract class, two implementations, and a function that works with any of them. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>
#include <string>

class Logger {
public:
    virtual ~Logger() = default;
    virtual void log(const std::string& msg) const = 0;
};

class ConsoleLogger : public Logger {
public:
    void log(const std::string& msg) const override { std::cout << msg << "\n"; }
};

class PrefixLogger : public Logger {
public:
    void log(const std::string& msg) const override {
        std::cout << "[LOG] " << msg << "\n";
    }
};

void run(const Logger& l) {
    l.log("starting");
    l.log("working");
    l.log("done");
}

int main() {
    // Logger l;  // error: cannot instantiate an abstract class
    ConsoleLogger c;
    PrefixLogger p;
    run(c);
    run(p);
    return 0;
}
```

### 3. Project: Abstract Shape Renderer

**Objective:** Enforce an interface contract with an abstract base class and pure virtual functions.

**Requirements:** Write a single-file C++ console shape renderer:

1. **Abstract base class `Shape`:** Declare `virtual void draw() const = 0;` and `virtual double area() const = 0;`, plus a `virtual ~Shape() = default;`.
2. **Concrete classes:**
    * `Rectangle` stores `width` and `height`. `area()` returns the area, and `draw()` prints a grid of `*` characters of that size.
    * `RightTriangle` stores `height`. `area()` returns the area, and `draw()` prints a stepped triangle of `*` characters, from row `1` up to `height`.
3. In `main()`, ask the user to pick a shape and enter its dimensions, create the matching object (through a `Shape*`), and call `draw()` and `area()`. Delete the object when finished.

---

## Week 10: Introduction to Data Structures (List, Stack, Queue)

### 1. Debug & Review: Abstraction & Interfaces (Week 9)

**Problem:** This program calculates shipping fees through an abstract `ShippingMethod` interface. For Express shipping on a 10.5 kg parcel it prints `$0` instead of `$52.5`. Find the defect.

```cpp
#include <iostream>

class ShippingMethod {
public:
    virtual double calculateCost(double weight) = 0;
};

class ExpressShipping : public ShippingMethod {
public:
    double calculateCost(int weight) {
        return weight * 5.0;
    }
    double calculateCost(double weight) override {
        return 0;
    }
};

int main() {
    ShippingMethod* ship = new ExpressShipping();
    std::cout << "Cost: $" << ship->calculateCost(10.5) << "\n";
    delete ship;
    return 0;
}
```

**Diagnostic notes**

1. **Overload vs. override mismatch (semantic/logic):** The real calculation sits in the overloaded `calculateCost(int)`, while the `double` override, which is the one called through the base pointer, returns `0`. Move `return weight * 5.0;` into `calculateCost(double weight)` and delete the `int` overload.
2. **Missing virtual destructor (semantic):** As in Week 9, `delete ship` goes through a base pointer, so `ShippingMethod` needs `virtual ~ShippingMethod() = default;`.

### 2. Guided Lab: Stack vs Queue

**Led by the Teaching Assistant.** Builds a stack and a circular queue on fixed arrays and feeds both the same input to show LIFO against FIFO. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>

class Stack {
    int items[5];
    int top = 0;

public:
    bool push(int v) {
        if (top == 5) return false;
        items[top++] = v;
        return true;
    }
    bool pop(int& out) {
        if (top == 0) return false;
        out = items[--top];
        return true;
    }
};

class Queue {
    int items[5];
    int head = 0, count = 0;

public:
    bool enqueue(int v) {
        if (count == 5) return false;
        items[(head + count) % 5] = v;
        count++;
        return true;
    }
    bool dequeue(int& out) {
        if (count == 0) return false;
        out = items[head];
        head = (head + 1) % 5;
        count--;
        return true;
    }
};

int main() {
    Stack s;
    Queue q;
    for (int i = 1; i <= 5; i++) {
        s.push(i);
        q.enqueue(i);
    }

    int v;
    std::cout << "Stack (LIFO): ";
    while (s.pop(v)) std::cout << v << " ";
    std::cout << "\nQueue (FIFO): ";
    while (q.dequeue(v)) std::cout << v << " ";
    std::cout << "\n";
    return 0;
}
```

### 3. Project: Array-Backed Task List Manager

**Objective:** Implement basic linear-container operations (insertion, traversal, removal) with a fixed-capacity array.

**Requirements:** Write a single-file, menu-driven C++ program that manages up to 10 tasks:

1. Keep an array `std::string tasks[10]` and an `int taskCount = 0`.
2. Offer a console menu with four options:
    * **1. Add Task:** If `taskCount < 10`, read a description with `std::getline` and append it to the array. Otherwise print `"List is full."`
    * **2. View Tasks:** Loop from `0` to `taskCount - 1` and print each task with a number.
    * **3. Remove Last Task (Pop):** If `taskCount > 0`, decrement `taskCount`. Otherwise print `"List is empty."`
    * **4. Exit.**
3. After reading the menu choice with `std::cin >> choice`, call `std::cin.ignore()` before any `std::getline`. Otherwise the leftover newline gives `getline` an empty task.

---

## Week 11: File I/O, Errors & Exceptions, Input Validation

### 1. Debug & Review: Lists, Stacks & Queues (Week 10)

**Problem:** This program implements an array-backed stack (LIFO). After pushing `10`, `20`, `30` and calling `pop()`, it prints garbage instead of `30`. Fix the stack indexing.

```cpp
#include <iostream>

class SimpleStack {
private:
    int items[5];
    int top = 0;

public:
    void push(int val) {
        if (top <= 5) {
            items[top] = val;
            top++;
        }
    }

    int pop() {
        if (top > 0) {
            return items[top];
            top--;
        }
        return -1;
    }
};

int main() {
    SimpleStack s;
    s.push(10);
    s.push(20);
    s.push(30);
    std::cout << "Popped: " << s.pop() << "\n";
    return 0;
}
```

**Diagnostic notes**

1. **Upper-bound check (logic):** `top <= 5` allows a write to `items[5]` when the stack is full, which is out of bounds. Use `top < 5`.
2. **Wrong index and unreachable code (logic/semantic):** `top` is the *next free slot*, so `items[top]` reads uninitialized memory, and `top--` after `return` never runs. Decrement first, then return: `top--; return items[top];`.

### 2. Guided Lab: Files and Exceptions

**Led by the Teaching Assistant.** Writes and reads a file, checks that it opened, and handles errors with `try`/`catch`. Type it in, run it, and predict the output of each line before it prints.

```cpp
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

double safeDivide(double a, double b) {
    if (b == 0) throw std::invalid_argument("division by zero");
    return a / b;
}

int main() {
    std::ofstream out("numbers.txt");
    for (int i = 1; i <= 5; i++) out << i * 10 << "\n";
    out.close();

    std::ifstream in("numbers.txt");
    if (!in.is_open()) {
        std::cerr << "could not open numbers.txt\n";
        return 1;
    }
    int x, sum = 0;
    while (in >> x) sum += x;
    std::cout << "sum = " << sum << "\n";

    try {
        std::cout << safeDivide(10, 0) << "\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "error: " << e.what() << "\n";
    }

    try {
        int n = std::stoi("abc");
        std::cout << n << "\n";
    } catch (const std::exception&) {
        std::cout << "bad number\n";
    }
    return 0;
}
```

### 3. Project: Persistent Temperature Logger

**Objective:** Save program data to disk with file streams, check stream state, and handle bad user input safely.

**Requirements:** Write a single-file C++ program that records temperature readings in `readings.txt`:

1. **Input validation.** Prompt for a numeric temperature (`double`). If non-numeric input sets `std::cin.fail()`, call `std::cin.clear()`, discard the bad input with `std::cin.ignore(...)`, and prompt again. The loop must not spin forever.
2. **File append.** Open `readings.txt` with `std::ofstream` in append mode (`std::ios::app`), write the validated reading on its own line, and close the stream.
3. **File read-back.** Open `readings.txt` with `std::ifstream` and check that it opened. Print every stored reading and the total number of readings logged.
