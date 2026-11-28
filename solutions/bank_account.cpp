#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

void newline();

class BankAccount {
private:
  string AccountHolder;

private:
  float Balance = 0.0f;

public:
  void display_balance() {
    cout << "Account Holder: " << AccountHolder << "\n";
    cout << "Balance: " << Balance << "\n";
    newline();
  };

public:
  void deposit(float amount) {
    cout << "Current balance: " << Balance << "\n";
    cout << "Attempting to deposit " << amount << " ...\n";

    if (amount < 0) {
      cout << "Withdrawal declined: amount must be greater than 0.\n";
      newline();
      return;
    }

    Balance += amount;
    cout << "Deposit successful. New balance: " << Balance << "\n";
    newline();
  };

public:
  void setup_account(string name, float amount) {
    AccountHolder = name;
    Balance = amount;
  }

public:
  void withdraw(float amount) {
    cout << "Current balance: " << Balance << "\n";
    cout << "Attempting to withdraw " << amount << " ...\n";

    if (amount < 0) {
      cout << "Withdrawal declined: amount must be greater than 0.\n";
      newline();
      return;
    }

    if (amount > Balance) {
      cout << "Withdrawal declined: Insufficient funds. \n";
      newline();
      return;
    }

    Balance -= amount;
    cout << "Withdrawal successful. New balance: " << Balance << "\n";
    newline();
  };
};

int main() {
  // Set output stream to 2 decimal places
  cout << fixed << setprecision(2);

  BankAccount clintons_account;

  cout << "--- Initial State ---\n";
  clintons_account.setup_account("Clinton Bampoe", 0);
  clintons_account.display_balance();

  cout << "--- Test 1: Valid Deposit ---\n";
  clintons_account.deposit(50);

  cout << "--- Test 2: Invalid Deposit ---\n";
  clintons_account.deposit(-20);

  cout << "--- Test 3: Valid Withdrawal ---\n";
  clintons_account.withdraw(30);

  cout << "--- Test 4: Invalid Withdrawal ---\n";
  clintons_account.withdraw(-10);

  cout << "--- Test 5: Overdraft Attempt ---\n";
  clintons_account.withdraw(100);

  cout << "--- Final State --- \n";
  clintons_account.display_balance();
}

void newline() {
  cout << "\n";
  return;
}
