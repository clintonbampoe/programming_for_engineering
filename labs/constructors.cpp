#include <iostream>
#include <string>
using namespace std;
class BankAccount {
public:
  std::string acc_holder;
  float balance;

public:
  BankAccount(string name, float amt) {
    acc_holder = name;
    balance = amt;
  }

public:
  BankAccount(string name) {
    acc_holder = name;
    balance = 0;
  }

public:
  BankAccount(float amt) {
    acc_holder = "Unknown";
    balance = amt;
  }

public:
  BankAccount() {
    acc_holder = "Unknown";
    balance = 0;
  }
};

int main() {

  // BankAccount account();
  BankAccount account;

  cout << "name: " << account.acc_holder << "\n";
  cout << "balance: " << account.balance;
}
