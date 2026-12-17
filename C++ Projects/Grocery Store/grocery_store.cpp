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

struct StoreItem {
    std::string itemName;
    double itemPrice;
    int aisleNumber;
    int amountInStock;
    int amountInCart;
};

constexpr double TAX_RATE = 0.05;
const std::vector<std::string> AISLE_NAMES = {
    "Aisle 1 - Produce",
    "Aisle 2 - Meats",
    "Aisle 3 - Dairy"
};

std::vector<StoreItem> loadInventoryFromFile(const std::string& filename,
                                             const std::vector<StoreItem>& fallback);
std::string trim(const std::string& str);
void clearInvalidInput();
int getValidatedInt(const std::string& prompt, int minValue, int maxValue);
std::string welcome();
void showMap(const std::vector<StoreItem>& inventory);
void printAisleItems(const std::vector<StoreItem>& inventory, int aisle);
int startAisle(const std::vector<StoreItem>& inventory);
void shop(std::vector<StoreItem>& inventory, const std::string& userName);
int loadMenu(std::vector<StoreItem>& inventory, const std::string& userName, int currentLocation);
int switchAisle(int currentLocation);
void purchaseItem(std::vector<StoreItem>& inventory, int itemIndex);
int returnItem(std::vector<StoreItem>& inventory, int currentAisle, const std::string& userName);
std::string buildCartReceipt(const std::vector<StoreItem>& inventory, const std::string& userName);
void showCart(const std::vector<StoreItem>& inventory, const std::string& userName);
void saveReceiptToFile(const std::string& receiptText);
int checkOut(const std::vector<StoreItem>& inventory, const std::string& userName, int currentLocation);

int main() {
    const std::vector<StoreItem> defaultInventory = {
        {"Apples", 1.99, 1, 10, 0},
        {"Bananas", 0.79, 1, 10, 0},
        {"Chicken", 7.99, 2, 10, 0},
        {"Steak", 14.99, 2, 10, 0},
        {"Milk", 3.99, 3, 10, 0},
        {"Eggs", 5.99, 3, 10, 0}
    };

    std::vector<StoreItem> inventory = loadInventoryFromFile("inventory.txt", defaultInventory);
    std::string userName = welcome();
    shop(inventory, userName);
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

std::vector<StoreItem> loadInventoryFromFile(const std::string& filename,
                                             const std::vector<StoreItem>& fallback) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        return fallback;
    }

    std::vector<StoreItem> items;
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }

        // Format: Name, Price, AisleNumber, Stock
        std::stringstream ss(line);
        std::string name, priceStr, aisleStr, stockStr;
        if (!std::getline(ss, name, ',') ||
            !std::getline(ss, priceStr, ',') ||
            !std::getline(ss, aisleStr, ',') ||
            !std::getline(ss, stockStr, ',')) {
            continue;
        }

        name = trim(name);
        try {
            double price = std::stod(trim(priceStr));
            int aisle = std::stoi(trim(aisleStr));
            int stock = std::stoi(trim(stockStr));
            if (!name.empty() && price >= 0.0 && aisle >= 1 &&
                aisle <= static_cast<int>(AISLE_NAMES.size()) && stock >= 0) {
                items.push_back({name, price, aisle, stock, 0});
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

std::string welcome() {
    std::string userName;
    std::cout << "Welcome to Omayr's Grocery Store!\n\n";
    std::cout << "What is your name: ";
    std::getline(std::cin, userName);
    userName = trim(userName);
    if (userName.empty()) {
        userName = "Guest";
    }
    std::cout << "Hello " << userName << "!\n";
    return userName;
}

void printAisleItems(const std::vector<StoreItem>& inventory, int aisle) {
    std::cout << AISLE_NAMES[aisle - 1] << "\n";
    std::cout << std::left << std::setw(15) << "Item Name"
              << std::left << std::setw(15) << "Item Price"
              << std::left << std::setw(15) << "Amount In Stock\n";
    std::cout << std::fixed << std::setprecision(2);

    bool hasItems = false;
    for (const auto& item : inventory) {
        if (item.aisleNumber != aisle) {
            continue;
        }
        hasItems = true;
        std::cout << std::left << std::setw(15) << item.itemName
                  << "$" << std::left << std::setw(14) << item.itemPrice
                  << "x" << item.amountInStock << "\n";
    }

    if (!hasItems) {
        std::cout << "(No items stocked in this aisle)\n";
    }
    std::cout << "---------------------------------------------\n";
}

void showMap(const std::vector<StoreItem>& inventory) {
    std::cout << "\nHere's a map of Omayr's Grocery Store:\n";
    std::cout << "---------------------------------------------\n";
    for (size_t i = 1; i <= AISLE_NAMES.size(); ++i) {
        printAisleItems(inventory, static_cast<int>(i));
    }
    std::cout << "\n";
}

int startAisle(const std::vector<StoreItem>& inventory) {
    showMap(inventory);
    int selection = getValidatedInt(
        "Select the aisle to begin shopping at (1-" +
            std::to_string(AISLE_NAMES.size()) + "), or 0 to exit: ",
        0,
        static_cast<int>(AISLE_NAMES.size()));

    if (selection == 0) {
        std::cout << "Have a nice day!\n";
    } else {
        std::cout << "Thank you, now going to " << AISLE_NAMES[selection - 1] << "!\n\n";
    }
    return selection;
}

void shop(std::vector<StoreItem>& inventory, const std::string& userName) {
    int currentLocation = startAisle(inventory);
    while (currentLocation > 0) {
        currentLocation = loadMenu(inventory, userName, currentLocation);
    }
}

int loadMenu(std::vector<StoreItem>& inventory, const std::string& userName, int currentLocation) {
    std::cout << "Current Location: " << AISLE_NAMES[currentLocation - 1] << "\n";
    std::cout << "0: Go to check out\n";
    std::cout << "1: See the store layout\n";
    std::cout << "2: Check your cart\n";
    std::cout << "3: Go to an aisle\n";
    std::cout << "4: Return an item\n";

    std::vector<int> aisleItemIndices;
    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].aisleNumber == currentLocation) {
            int optionNum = 5 + static_cast<int>(aisleItemIndices.size());
            std::cout << optionNum << ": Buy " << inventory[i].itemName
                      << " ($" << inventory[i].itemPrice
                      << ", " << inventory[i].amountInStock << " in stock)\n";
            aisleItemIndices.push_back(static_cast<int>(i));
        }
    }

    int maxOption = 4 + static_cast<int>(aisleItemIndices.size());
    int selection = getValidatedInt("What would you like to do: ", 0, maxOption);

    switch (selection) {
        case 0:
            return checkOut(inventory, userName, currentLocation);
        case 1:
            showMap(inventory);
            break;
        case 2:
            showCart(inventory, userName);
            break;
        case 3:
            return switchAisle(currentLocation);
        case 4:
            return returnItem(inventory, currentLocation, userName);
        default: {
            int itemIndex = aisleItemIndices[selection - 5];
            purchaseItem(inventory, itemIndex);
            break;
        }
    }

    return currentLocation;
}

int switchAisle(int currentLocation) {
    std::cout << "\nHere are your options:\n";
    std::cout << "0: Return to the menu\n";
    for (size_t i = 1; i <= AISLE_NAMES.size(); ++i) {
        if (static_cast<int>(i) == currentLocation) {
            continue;
        }
        std::cout << i << ": " << AISLE_NAMES[i - 1] << "\n";
    }

    int newAisle = 0;
    while (true) {
        newAisle = getValidatedInt("Which aisle would you like to go to: ",
                                   0, static_cast<int>(AISLE_NAMES.size()));
        if (newAisle != currentLocation) {
            break;
        }
        std::cout << "You are already in that aisle. Please choose a different option.\n";
    }

    std::cout << "\n";
    if (newAisle == 0) {
        std::cout << "Returning to the menu.\n\n";
        return currentLocation;
    }

    std::cout << "Now going to " << AISLE_NAMES[newAisle - 1] << ".\n\n";
    return newAisle;
}

void purchaseItem(std::vector<StoreItem>& inventory, int itemIndex) {
    StoreItem& item = inventory[itemIndex];
    std::cout << "\n";

    if (item.amountInStock == 0) {
        std::cout << item.itemName << " is out of stock. Returning to the menu.\n\n";
        return;
    }

    std::cout << "You have chosen to add " << item.itemName << " to your cart.\n";
    int desiredAmount = getValidatedInt(
        "Press 0 to cancel or enter the amount to add (" +
            std::to_string(item.amountInStock) + " in stock): ",
        0,
        item.amountInStock);

    if (desiredAmount == 0) {
        std::cout << "Purchase cancelled. Returning to the menu.\n\n";
        return;
    }

    item.amountInCart += desiredAmount;
    item.amountInStock -= desiredAmount;
    std::cout << "Added " << desiredAmount << "x " << item.itemName
              << " to your cart. Returning to the menu.\n\n";
}

int returnItem(std::vector<StoreItem>& inventory, int currentAisle, const std::string& userName) {
    std::vector<int> cartIndices;
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].amountInCart > 0) {
            cartIndices.push_back(static_cast<int>(i));
        }
    }

    std::cout << "\n";
    if (cartIndices.empty()) {
        std::cout << "Your cart is empty; there is nothing to return.\n\n";
        return currentAisle;
    }

    std::cout << "Here are your options, " << userName
              << " (Returning an item takes you to its aisle):\n";
    std::cout << "0: Return to the menu\n";
    for (size_t i = 0; i < cartIndices.size(); ++i) {
        const StoreItem& item = inventory[cartIndices[i]];
        std::cout << (i + 1) << ": " << item.itemName
                  << " x" << item.amountInCart << "\n";
    }

    int selection = getValidatedInt("Select the item you wish to return: ",
                                    0, static_cast<int>(cartIndices.size()));
    if (selection == 0) {
        std::cout << "Returning to the menu.\n\n";
        return currentAisle;
    }

    StoreItem& item = inventory[cartIndices[selection - 1]];
    std::cout << "\nYou have selected " << item.itemName << ".\n";
    int desiredAmount = getValidatedInt(
        "Press 0 to cancel or enter amount to return (" +
            std::to_string(item.amountInCart) + " in cart): ",
        0,
        item.amountInCart);

    if (desiredAmount == 0) {
        std::cout << "Cancelled return. Returning to the menu.\n\n";
        return currentAisle;
    }

    item.amountInCart -= desiredAmount;
    item.amountInStock += desiredAmount;

    std::cout << "Return completed. ";
    if (item.amountInCart == 0) {
        std::cout << item.itemName << " has been removed from your cart. ";
    } else {
        std::cout << "You now have " << item.amountInCart << " of "
                  << item.itemName << " in your cart. ";
    }
    std::cout << "Returning to " << AISLE_NAMES[item.aisleNumber - 1] << ".\n\n";
    return item.aisleNumber;
}

std::string buildCartReceipt(const std::vector<StoreItem>& inventory, const std::string& userName) {
    std::ostringstream out;
    double subtotal = 0.0;
    int itemCount = 0;

    for (const auto& item : inventory) {
        if (item.amountInCart > 0) {
            itemCount++;
        }
    }

    if (itemCount == 0) {
        return "";
    }

    out << "Receipt for " << userName << " - Omayr's Grocery Store\n";
    out << "------------------------------------\n";
    out << std::fixed << std::setprecision(2);

    for (const auto& item : inventory) {
        if (item.amountInCart == 0) {
            continue;
        }
        double lineTotal = item.itemPrice * item.amountInCart;
        subtotal += lineTotal;

        out << std::left << std::setw(18) << item.itemName
            << "$" << std::right << std::setw(7) << lineTotal << "\n";
        out << "   " << item.amountInCart << " @ $" << item.itemPrice << "\n";
    }

    double tax = subtotal * TAX_RATE;
    double total = subtotal + tax;

    out << "------------------------------------\n";
    out << std::left << std::setw(18) << "Subtotal:"
        << "$" << std::right << std::setw(7) << subtotal << "\n";
    out << std::left << std::setw(18) << "Sales tax (5%):"
        << "$" << std::right << std::setw(7) << tax << "\n";
    out << std::left << std::setw(18) << "Total:"
        << "$" << std::right << std::setw(7) << total << "\n";
    return out.str();
}

void showCart(const std::vector<StoreItem>& inventory, const std::string& userName) {
    std::string receipt = buildCartReceipt(inventory, userName);
    std::cout << "\n";
    if (receipt.empty()) {
        std::cout << "Your cart is currently empty.\n\n";
        return;
    }
    std::cout << receipt << "\n";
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
    filename << "grocery_receipt_" << std::put_time(&localTm, "%Y%m%d_%H%M%S") << ".txt";

    std::ofstream outFile(filename.str());
    if (!outFile.is_open()) {
        std::cout << "Could not save receipt to file.\n";
        return;
    }

    outFile << receiptText;
    std::cout << "Receipt saved to " << filename.str() << "\n";
}

int checkOut(const std::vector<StoreItem>& inventory, const std::string& userName, int currentLocation) {
    std::string receipt = buildCartReceipt(inventory, userName);
    showCart(inventory, userName);

    int confirmation = getValidatedInt(
        "Press 0 to check out or press 1 to continue shopping: ", 0, 1);

    if (confirmation == 1) {
        return currentLocation;
    }

    if (!receipt.empty()) {
        char saveChoice = '\0';
        std::cout << "Would you like to save your receipt to a file? (Y/N): ";
        std::cin >> saveChoice;
        clearInvalidInput();
        if (saveChoice == 'Y' || saveChoice == 'y') {
            saveReceiptToFile(receipt);
        }
    }

    std::cout << "\nThank you for shopping at Omayr's Grocery Store, " << userName
              << ". We hope you have a nice day!\n";
    return 0;
}
