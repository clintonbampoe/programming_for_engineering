#include <string>
#include <iostream>
using namespace std;

class Wallet {
  string AccountHolder;
  float Balance = 0.0f;
  
  public:
    float Deposit(float amount) {
      std::cout << "Current balance: " << Balance << "\n";

      Balance = Balance + amount;

      std::cout << "New balance: " << Balance << "\n";
      return Balance;
    };

  public:
    float Withdraw(float amount) {
      std::cout << "Current balance: " << Balance << "\n";

      Balance = Balance - amount;

      std::cout << "New balance: " << Balance << "\n";
      return Balance;
    }
};

int main() {
  Wallet kofisWallet;
  kofisWallet.Deposit(10);
}
