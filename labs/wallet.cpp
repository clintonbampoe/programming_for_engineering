#include <iostream>
#include <string>

class Wallet {
  std::string AccountHolder;
  float Balance = 0.0f;

public:
  float Deposit(float amount) {
    std::cout << "Current balance: " << Balance << "\n";
    std::cout << "Deposit amount: " << amount << "\n";

    // Balance = Balance + amount
    Balance += amount;

    std::cout << "Updated balance: " << Balance << "\n";
    std::cout << "\n";
    return Balance;
  };

public:
  float Withdraw(float amount) {
    std::cout << "Current balance: " << Balance << "\n";
    std::cout << "Withdraw amount: " << amount << "\n";

    if (amount > Balance) {
      std::cout << "Insufficient funds" << "\n";
      return Balance;
    }

    if (amount < 0) {
      std::cout << "Invalid amount" << "\n";
      return Balance;
    }

    // Balance = Balance - amount
    Balance -= amount;

    std::cout << "Update balance: " << Balance << "\n";
    std::cout << "\n";
    return Balance;
  };
};

int main() {
  Wallet clinton;
  clinton.Deposit(-100);
}
