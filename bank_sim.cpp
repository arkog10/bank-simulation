#include <iostream>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>

void showBalance(double balance);
double deposit();
double withdraw(double balance);

namespace {

void trimInPlace(std::string& s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.front()))) {
        s.erase(0, 1);
    }
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) {
        s.pop_back();
    }
}

// Accepts e.g. "0.01", " $12.50 "
bool parseMoneyAmount(const std::string& raw, double& out) {
    std::string s = raw;
    trimInPlace(s);
    if (!s.empty() && s.front() == '$') {
        s.erase(0, 1);
        trimInPlace(s);
    }
    if (s.empty()) {
        return false;
    }
    std::istringstream iss(s);
    iss >> out;
    if (iss.fail()) {
        return false;
    }
    iss >> std::ws;
    return iss.eof();
}

void recoverStdinAfterBadRead() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

}  // namespace

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    // Start with a plausible balance in dollars (e.g. $100–$10,999.99)
    double balance = 100.0 + static_cast<double>(rand() % 1000000) / 100.0;
    int choice = 0;

    do{
        std::cout << "***Welcome to the bank!***" << std::endl;
        std::cout << "1. Show Balance" << std::endl;
        std::cout << "2. Deposit Money" << std::endl;
        std::cout << "3. Withdraw Money" << std::endl;
        std::cout << "4. Exit" << std::endl;
        if (!(std::cin >> choice)) {
            recoverStdinAfterBadRead();
            choice = -1;
        } else {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        switch(choice) {
            case 1: showBalance(balance); break;
            case 2:
                balance += deposit();
                showBalance(balance);
                break;
            case 3:
                balance -= withdraw(balance);
                showBalance(balance);
                break;
            case 4: std::cout << "Thank you for using the bank!" << std::endl; break;
            default: std::cout << "Invalid" << std::endl; break;
        }
    }while(choice != 4);

    return 0;
}

void showBalance(double balance) {
    std::cout << "Your balance is: $" << std::setprecision(2) << std::fixed << balance <<  "\n";
}

double deposit() {
    std::cout << "Enter the amount to deposit: ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 0;
    }
    double amount = 0;
    if (!parseMoneyAmount(line, amount) || amount <= 0) {
        std::cout << "Invalid amount" << std::endl;
        return 0;
    }
    return amount;
}

double withdraw(double balance) {
    std::cout << "Enter the amount to withdraw: ";
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 0;
    }
    double amount = 0;
    if (!parseMoneyAmount(line, amount)) {
        std::cout << "Invalid amount" << std::endl;
        return 0;
    }
    if (amount <= 0) {
        std::cout << "Invalid amount" << std::endl;
        return 0;
    }
    if (amount > balance) {
        std::cout << "Insufficient funds" << std::endl;
        return 0;
    }
    return amount;
}
