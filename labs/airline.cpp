#include <iostream>
#include <string>
#define LINE_BREAK "\n"

using namespace std;

class Ticket {
protected:
  string passenger;
  string location;
  string destination;
  bool checked_in;
  bool cancelled;
  int max_bags;
  int bags;

public:
  Ticket(string p, string loc, string dest) {
    passenger = p;
    location = loc;
    destination = dest;
    checked_in = false;
    cancelled = false;
    max_bags = 0;
    bags = 0;

    cout << "--- CREATING TICKET ---" << LINE_BREAK;
    cout << "Passenger name: " << passenger << LINE_BREAK;
    cout << "Location: " << location << LINE_BREAK;
    cout << "Destination: " << destination << LINE_BREAK;
  }

  ~Ticket() {
    cout << "Passenger name: " << passenger << LINE_BREAK;
    cout << "Location: " << location << LINE_BREAK;
    cout << "Destination: " << destination << LINE_BREAK;
    cout << "Ticket checked in: " << checked_in << LINE_BREAK;
    cout << "Ticket cancelled: " << cancelled << LINE_BREAK;
    cout << "Bags checked in: " << bags << LINE_BREAK;
  }

  void check_in() {
    cout << "--- CHECKING IN ---" << LINE_BREAK;
    if (cancelled) {
      cout << "Cannot check in: ticket is cancelled." << LINE_BREAK;
      return;
    }
    if (checked_in) {
      cout << "Cannot check in: " << passenger << " is already checked in."
           << LINE_BREAK;
      return;
    }
    checked_in = true;
    cout << "Checking in " << passenger << "..." << LINE_BREAK;
    cout << "Check-in complete." << LINE_BREAK;
  }

  void add_bags(int count) {
    cout << "--- ADDING BAGS ---" << LINE_BREAK;
    if (cancelled) {
      cout << "Cannot add bags: ticket is cancelled." << LINE_BREAK;
      return;
    }
    if (checked_in) {
      cout << "Cannot add bags: passenger is already checked in." << LINE_BREAK;
      return;
    }
    if (count <= 0 || bags + count > max_bags) {
      cout << "Cannot add bags: invalid count (" << count
           << ") or bag limit exceeded (current: " << bags
           << ", max: " << max_bags << ")." << LINE_BREAK;
      return;
    }

    bags += count;
    cout << "Added " << count << " bag(s). Total bags: " << bags << LINE_BREAK;
  }

  void cancel() {
    cout << "--- CANCELLING TICKET ---" << LINE_BREAK;
    if (cancelled) {
      cout << "Ticket for " << passenger << " is already cancelled."
           << LINE_BREAK;
      return;
    }
    if (checked_in) {
      cout << "Removing check-in status for " << passenger
           << " due to cancellation." << LINE_BREAK;
      checked_in = false;
    }
    cancelled = true;
    cout << "Ticket cancelled for " << passenger << "." << LINE_BREAK;
  }
};

class EconomyTicket : public Ticket {
private:
  const float price = 300.0f;

public:
  EconomyTicket(string pass, string loc, string dest)
      : Ticket(pass, loc, dest) {
    max_bags = 3;
    cout << "Type: ECONOMY" << LINE_BREAK;
    cout << "Price: " << price << LINE_BREAK;
  }

  ~EconomyTicket() {
    cout << "--- DESTROYING TICKET ---" << LINE_BREAK;
    cout << "Type: ECONOMY" << LINE_BREAK;
    cout << "Price: " << price << LINE_BREAK;
  }
};

class FirstClassTicket : public Ticket {
private:
  const float price = 1000.0f;
  int lounge_visits = 0;
  bool priority_boarding_used = false;

public:
  FirstClassTicket(string pass, string loc, string dest)
      : Ticket(pass, loc, dest) {
    max_bags = 10;
    cout << "Type: FIRST CLASS" << LINE_BREAK;
    cout << "Price: " << price << LINE_BREAK;
  }

  ~FirstClassTicket() {
    cout << "--- DESTROYING TICKET ---" << LINE_BREAK;
    cout << "Type: FIRST CLASS" << LINE_BREAK;
    cout << "Price: " << price << LINE_BREAK;
    cout << "Lounge visits: " << lounge_visits << LINE_BREAK;
    cout << "Priority boarding used: " << priority_boarding_used << LINE_BREAK;
  }

  void use_lounge() {
    cout << "--- LOUNGE ACCESS ---" << LINE_BREAK;
    if (cancelled) {
      cout << "Cannot enter lounge: ticket is cancelled." << LINE_BREAK;
      return;
    }
    lounge_visits++;
    cout << passenger << " entered the lounge (total visits: " << lounge_visits
         << ")." << LINE_BREAK;
  }

  void use_priority_boarding() {
    cout << "--- PRIORITY BOARDING ---" << LINE_BREAK;
    if (cancelled) {
      cout << "Cannot use priority boarding: ticket is cancelled."
           << LINE_BREAK;
      return;
    }
    if (priority_boarding_used) {
      cout << "Cannot use priority boarding: already used." << LINE_BREAK;
      return;
    }
    priority_boarding_used = true;
    cout << "Priority boarding activated for " << passenger << "."
         << LINE_BREAK;
  }
};

int main() { return 0; }
