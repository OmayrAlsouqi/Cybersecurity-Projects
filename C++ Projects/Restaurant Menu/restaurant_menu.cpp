#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct MenuItem {
    std::string itemName;
    double itemPrice;
    int itemsOrdered;
};

constexpr double TAX_RATE = 0.075;

std::vector<MenuItem> loadMenuFromFile(const std::string& filename,
                                       const std::vector<MenuItem>& fallback);
void clearInvalidInput();
int getValidatedInt(const std::string& prompt, int minValue, int maxValue);
std::string trim(const std::string& str);
std::string toUpper(std::string str);
char enter();
void dineIn(std::vector<MenuItem>& tableMenu, std::vector<MenuItem>& coolerMenu, double& discountRate);
void order(std::vector<MenuItem>& menu);
void editOrder(std::vector<MenuItem>& tableMenu, std::vector<MenuItem>& coolerMenu);
double applyPromoCode();
std::string buildReceiptText(const std::vector<MenuItem>& tableMenu,
                             const std::vector<MenuItem>& coolerMenu,
                             double discountRate,
                             bool includeTotals);
double calculateSubtotal(const std::vector<MenuItem>& tableMenu,
                         const std::vector<MenuItem>& coolerMenu);
void showReceipt(const std::vector<MenuItem>& tableMenu,
                 const std::vector<MenuItem>& coolerMenu,
                 double discountRate);
void saveReceiptToFile(const std::string& receiptText);
void checkOut(const std::vector<MenuItem>& tableMenu,
              const std::vector<MenuItem>& coolerMenu,
              double discountRate);

int main() {
    const std::vector<MenuItem> defaultTableMenu = {
        {"Burger", 9.99, 0},
        {"Fries", 3.99, 0},
        {"Milkshake", 6.99, 0}
    };
    const std::vector<MenuItem> defaultCoolerMenu = {
        {"Water", 1.99, 0},
        {"Soda", 2.99, 0},
        {"Juice", 2.99, 0}
    };

    std::vector<MenuItem> tableMenu = loadMenuFromFile("table_menu.txt", defaultTableMenu);
    std::vector<MenuItem> coolerMenu = loadMenuFromFile("cooler_menu.txt", defaultCoolerMenu);

    char selection = enter();
    if (selection == 'N' || selection == 'n') {
        return 0;
    }

    double discountRate = 0.0;
    dineIn(tableMenu, coolerMenu, discountRate);
    checkOut(tableMenu, coolerMenu, discountRate);
    return 0;
}

std::string trim(const std::string& str) {
    const size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    const size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::string toUpper(std::string str) {
    std::transform(str.begin(), str.end(), str.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::toupper(ch)); });
    return str;
}

std::vector<MenuItem> loadMenuFromFile(const std::string& filename,
                                       const std::vector<MenuItem>& fallback) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return fallback;
    }

    std::vector<MenuItem> items;
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }

        size_t commaPos = line.find(',');
        if (commaPos == std::string::npos) {
            continue;
        }

        std::string name = trim(line.substr(0, commaPos));
        std::string priceStr = trim(line.substr(commaPos + 1));

        try {
            double price = std::stod(priceStr);
            if (!name.empty() && price >= 0.0) {
                items.push_back({name, price, 0});
            }
        } catch (const std::exception&) {
            // Skip malformed lines
            continue;
        }
    }

    return items.empty() ? fallback : items;
}

void clearInvalidInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int getValidatedInt(const std::string& prompt, int minValue, int maxValue) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minValue && value <= maxValue) {
            clearInvalidInput();
            return value;
        }
        std::cout << "Invalid input. Please enter a number between "
                  << minValue << " and " << maxValue << ".\n";
        clearInvalidInput();
    }
}

char enter() {
    char selection = '\0';
    std::cout << "Welcome!\n";

    do {
        std::cout << "Will you be eating here tonight? Y/y (Yes), N/n (No): ";
        std::cin >> selection;
        clearInvalidInput();
    } while (selection != 'Y' && selection != 'y' &&
             selection != 'N' && selection != 'n');

    std::cout << "Thank you. ";
    if (selection == 'Y' || selection == 'y') {
        std::cout << "Please have a seat.\n\n";
    } else {
        std::cout << "Have a great day!\n";
    }
    return selection;
}

void dineIn(std::vector<MenuItem>& tableMenu,
            std::vector<MenuItem>& coolerMenu,
            double& discountRate) {
    int selection = 0;
    int activeMenu = 1; // 1 = Table, 2 = Cooler

    do {
        std::cout << (activeMenu == 1 ? "Table" : "Cooler") << "\n";
        std::cout << "--------------------\n";
        std::cout << "0: Check Out\n";
        std::cout << "1: Make an order\n";
        std::cout << "2: Go to the " << (activeMenu == 1 ? "cooler" : "table") << "\n";
        std::cout << "3: Check the receipt\n";
        std::cout << "4: Edit/remove ordered items\n";
        std::cout << "5: Apply promo code\n";

        selection = getValidatedInt("What would you like to do: ", 0, 5);

        switch (selection) {
            case 0:
                break;
            case 1:
                std::cout << "\n";
                order(activeMenu == 1 ? tableMenu : coolerMenu);
                break;
            case 2:
                activeMenu = (activeMenu == 1 ? 2 : 1);
                break;
            case 3:
                std::cout << "\n";
                showReceipt(tableMenu, coolerMenu, discountRate);
                break;
            case 4:
                std::cout << "\n";
                editOrder(tableMenu, coolerMenu);
                break;
            case 5:
                std::cout << "\n";
                discountRate = applyPromoCode();
                break;
        }

        std::cout << "\n";
    } while (selection != 0);
}

void order(std::vector<MenuItem>& menu) {
    std::cout << "Menu\n";
    std::cout << "--------------------\n";
    std::cout << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < menu.size(); ++i) {
        std::cout << i << ": " << std::left << std::setw(12) << menu[i].itemName
                  << "$" << std::right << std::setw(6) << menu[i].itemPrice << "\n";
    }

    std::cout << "--------------------\n";
    int selection = getValidatedInt(
        "What would you like to order: ", 0, static_cast<int>(menu.size()) - 1);
    int quantity = getValidatedInt("How many do you want to order: ", 1, 100);

    menu[selection].itemsOrdered += quantity;
    std::cout << "Added " << quantity << "x " << menu[selection].itemName << ". Thank you!\n";
}

void editOrder(std::vector<MenuItem>& tableMenu, std::vector<MenuItem>& coolerMenu) {
    std::vector<MenuItem*> orderedItems;
    for (auto& item : tableMenu) {
        if (item.itemsOrdered > 0) {
            orderedItems.push_back(&item);
        }
    }
    for (auto& item : coolerMenu) {
        if (item.itemsOrdered > 0) {
            orderedItems.push_back(&item);
        }
    }

    if (orderedItems.empty()) {
        std::cout << "Your order is currently empty.\n";
        return;
    }

    std::cout << "Current Order\n";
    std::cout << "--------------------\n";
    for (size_t i = 0; i < orderedItems.size(); ++i) {
        std::cout << i << ": x" << orderedItems[i]->itemsOrdered << " "
                  << orderedItems[i]->itemName << "\n";
    }
    std::cout << "--------------------\n";

    int selection = getValidatedInt(
        "Select item index to edit: ", 0, static_cast<int>(orderedItems.size()) - 1);
    int newQty = getValidatedInt("Enter new quantity (0 to remove): ", 0, 100);

    if (newQty == 0) {
        std::cout << "Removed " << orderedItems[selection]->itemName << " from order.\n";
    } else {
        std::cout << "Updated " << orderedItems[selection]->itemName
                  << " quantity to " << newQty << ".\n";
    }
    orderedItems[selection]->itemsOrdered = newQty;
}

double applyPromoCode() {
    std::string code;
    std::cout << "Enter promo code (SAVE10, SAVE20, or NONE to clear): ";
    std::getline(std::cin, code);
    code = toUpper(trim(code));

    if (code == "SAVE10") {
        std::cout << "Promo code SAVE10 applied (10% off).\n";
        return 0.10;
    }
    if (code == "SAVE20") {
        std::cout << "Promo code SAVE20 applied (20% off).\n";
        return 0.20;
    }
    if (code == "NONE" || code.empty()) {
        std::cout << "Promo code cleared.\n";
        return 0.0;
    }

    std::cout << "Unrecognized promo code. No discount applied.\n";
    return 0.0;
}

double calculateSubtotal(const std::vector<MenuItem>& tableMenu,
                         const std::vector<MenuItem>& coolerMenu) {
    double subtotal = 0.0;
    for (const auto& item : tableMenu) {
        subtotal += item.itemPrice * item.itemsOrdered;
    }
    for (const auto& item : coolerMenu) {
        subtotal += item.itemPrice * item.itemsOrdered;
    }
    return subtotal;
}

std::string buildReceiptText(const std::vector<MenuItem>& tableMenu,
                             const std::vector<MenuItem>& coolerMenu,
                             double discountRate,
                             bool includeTotals) {
    std::ostringstream out;
    out << "Receipt\n";
    out << "--------------------\n";
    out << std::fixed << std::setprecision(2);

    auto appendSection = [&out](const std::vector<MenuItem>& menu) {
        for (const auto& item : menu) {
            if (item.itemsOrdered == 0) {
                continue;
            }
            double lineTotal = item.itemPrice * item.itemsOrdered;
            std::string label = "x" + std::to_string(item.itemsOrdered) + " " + item.itemName;
            out << std::left << std::setw(14) << label
                << "$" << std::right << std::setw(6) << lineTotal << "\n";
        }
    };

    appendSection(tableMenu);
    appendSection(coolerMenu);

    double subtotal = calculateSubtotal(tableMenu, coolerMenu);
    double discount = subtotal * discountRate;
    double discountedSubtotal = subtotal - discount;

    if (subtotal > 0.0) {
        out << "--------------------\n";
    }
    out << std::left << std::setw(14) << "Subtotal"
        << "$" << std::right << std::setw(6) << subtotal << "\n";

    if (discount > 0.0) {
        out << std::left << std::setw(14) << "Discount"
            << "-$" << std::right << std::setw(5) << discount << "\n";
    }

    if (includeTotals) {
        double tax = discountedSubtotal * TAX_RATE;
        double total = discountedSubtotal + tax;
        out << std::left << std::setw(14) << "Tax (7.5%)"
            << "$" << std::right << std::setw(6) << tax << "\n";
        out << std::left << std::setw(14) << "Total"
            << "$" << std::right << std::setw(6) << total << "\n";
    }

    return out.str();
}

void showReceipt(const std::vector<MenuItem>& tableMenu,
                 const std::vector<MenuItem>& coolerMenu,
                 double discountRate) {
    std::cout << buildReceiptText(tableMenu, coolerMenu, discountRate, false);
}

void saveReceiptToFile(const std::string& receiptText) {
    auto now = std::chrono::system_clock::now();
    std::time_t nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm localTm{};
#if defined(_WIN32)
    localtime_s(&localTm, &nowTime);
#else
    localtime_r(&nowTime, &localTm);
#endif

    std::ostringstream filename;
    filename << "receipt_" << std::put_time(&localTm, "%Y%m%d_%H%M%S") << ".txt";

    std::ofstream outFile(filename.str());
    if (!outFile.is_open()) {
        std::cout << "Could not save receipt to file.\n";
        return;
    }

    outFile << receiptText;
    std::cout << "Receipt saved to " << filename.str() << "\n";
}

void checkOut(const std::vector<MenuItem>& tableMenu,
              const std::vector<MenuItem>& coolerMenu,
              double discountRate) {
    std::string finalReceipt = buildReceiptText(tableMenu, coolerMenu, discountRate, true);
    std::cout << finalReceipt << "\n";

    char saveChoice = '\0';
    std::cout << "Would you like to save this receipt to a file? (Y/N): ";
    std::cin >> saveChoice;
    clearInvalidInput();

    if (saveChoice == 'Y' || saveChoice == 'y') {
        saveReceiptToFile(finalReceipt);
    }

    std::cout << "\nThank you for coming! Have a great day!\n";
}
