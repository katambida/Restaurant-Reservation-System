#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm> // for std::sort

class Item {
public:
    std::string name;
    double price;

    Item(std::string n, double p) : name(n), price(p) {}
};

class POS {
private:
    int transactionCount;
    std::vector<Item> sizzlingMenu; // Changed from mainMenu to sizzlingMenu
    std::vector<Item> lutongPinoyMenu;
    std::vector<Item> cart;
    std::string chosenMenu; // Added member variable to store chosen menu

public:
    POS() : transactionCount(0) {
        sizzlingMenu = {
            {"Tofu Sisig", 149}, {"Hungarian Sausage", 149}, {"Calamari Katsu", 149},
            {"Chicken Fillet Katsu", 179}, {"Fish Fillet Katsu", 179}, {"Chicken Teriyaki", 179},
            {"Grilled Tuna", 189}, {"Pork Katsu", 189}, {"2pc Pork Barbeque", 149},
            {"Pork Sisig", 199}, {"Tuna Sisig", 199}, {"Pork Chop", 199},
            {"Grilled Liempo", 199}, {"Pork Ribs", 199}, {"Half Roasted Chicken", 199},
            {"Beef Pepper Steak", 239}, {"Rib-eye", 229}, {"Porterhouse", 239},
            {"Beef Tenderloin", 249}, {"Spicy Hungarian Sausage", 149}
        };

        lutongPinoyMenu = {
            {"Pansit Bihon", 199}, {"Pansit Canton", 199}, {"Laing", 239},
            {"Ginataang Sitaw", 239}, {"Pinakbet", 239}, {"Monggo with Crispy Galunggong", 249},
            {"Adobo", 249}, {"Bicol Express", 249}, {"Dinuguan", 249},
            {"Bangus Sinigang", 279}, {"Pork Sinigang", 279}, {"Chicken Afritada", 289},
            {"Beef Kare-Kare", 289}, {"Beef Kaldereta", 289}, {"Tuna Escabetche", 289},
            {"Pork Piccata", 289}, {"Beef Salpicao", 289}, {"Lechon Kawali", 299},
            {"Bulalo", 299}, {"Pininyahang Manok", 249}
        };

        // Sort sizzlingMenu and lutongPinoyMenu based on price (ascending order)
        std::sort(sizzlingMenu.begin(), sizzlingMenu.end(), [](const Item& a, const Item& b) {
            return a.price < b.price;
        });

        std::sort(lutongPinoyMenu.begin(), lutongPinoyMenu.end(), [](const Item& a, const Item& b) {
            return a.price < b.price;
        });
    }

    void showMenu(const std::vector<Item>& menu, bool displayTitle = true, bool showPrices = true) {
        if (displayTitle)
            std::cout << "\nAvailable for today:\n";
        for (size_t i = 0; i < menu.size(); ++i) {
            std::cout << i + 1 << ". " << menu[i].name;
            if (showPrices)
                std::cout << " - PhP" << std::fixed << std::setprecision(2) << menu[i].price;
            std::cout << "\n";
        }
    }

    void addToCart(int itemIndex, const std::vector<Item>& menu) {
        if (itemIndex >= 1 && itemIndex <= menu.size()) {
            cart.push_back(menu[itemIndex - 1]);
        } else {
            std::cout << "Invalid selection. Please try again.\n";
        }
    }

    void processTransaction() {
        transactionCount++; // Increment transaction count after each transaction
        double total = 0.0;

        std::cout << "\n\nOrder Number: # " << transactionCount << "\n";
        std::cout << "-------------------------------\n";
        std::cout << std::left << std::setw(20) << "Item/s"
                  << std::right << std::setw(10) << "Price" << "\n";
        std::cout << "-------------------------------\n";

        for (const auto& item : cart) {
            total += item.price;

            std::cout << std::left << std::setw(20) << item.name
                      << std::right << std::setw(10) << item.price << "\n";
        }

        std::cout << "-------------------------------\n";
        std::cout << std::left << std::setw(20) << "Total"
                  << std::right << std::setw(10) << total << "\n";
        std::cout << "-------------------------------\n";

        std::string dineIn;
        std::cout << "\n\nFor Dine-In? (Yes/No): ";
        std::cin >> dineIn;

        if (dineIn == "Yes" || dineIn == "yes") {
            std::cout << "\n\nThank you for ordering. PROCEED TO COUNTER FOR PAYMENT. Please give us 10 minutes to prepare it for you.\n\n";
            std::cout << "\n\nDon't hesitate to ask a personnel if you need more assistance.";
            std::cout << "\n--------------------------------------------------------------------------END OF TRANSACTION--------------------------------------------------------------------------\n\n\n";
        } else {
            std::cout << "\n\nThank you for ordering! PLEASE PROCEED TO COUNTER FOR PAYMENT. Then we will prepare it right away. \n\n";
            std::cout << "\n\nDon't hesitate to ask a personnel if you need more assistance.";
            std::cout << "\n--------------------------------------------------------------------------END OF TRANSACTION--------------------------------------------------------------------------\n\n\n";
        }
        cart.clear(); // Clear the cart after every transaction
    }

    void addItemToCart(const std::vector<Item>& menu) {
        bool addingItems = true;
        while (addingItems) {
            std::cout << "\nChoose an item number you want to order: ";
            int choice;
            std::cin >> choice;
            addToCart(choice, menu);

            std::string addMore;
            std::cout << "Do you want to add more? (Yes/No): ";
            std::cin >> addMore;
            if (addMore == "No" || addMore == "no") {
                addingItems = false;
            }
        }
    }

    void makeOrder() {
        std::cout << "\nMenu Options:\n";
        std::cout << "1. Sizzling\n"; // Changed "Food Menu" to "Sizzling"
        std::cout << "2. Lutong Pinoy\n";
        std::cout << "\nChoose a menu to order from: ";
        int menuChoice;
        std::cin >> menuChoice;
        
        const std::vector<Item>* menu = nullptr;
        if (menuChoice == 1) {
            menu = &sizzlingMenu;
            chosenMenu = "Sizzling"; // Set chosen menu
        } else if (menuChoice == 2) {
            menu = &lutongPinoyMenu;
            chosenMenu = "Lutong Pinoy"; // Set chosen menu
        } else {
            std::cout << "Invalid selection. Please try again.\n";
            return;
        }

        std::cout << "\nChosen Menu: " << chosenMenu << "\n"; // Display chosen menu

        showMenu(*menu, false, true); // Display items in the chosen menu with prices

        addItemToCart(*menu); // Call function to add items to cart

        processTransaction();
    }

    void showCalendar() {
        std::cout << "\nSeptember 2024\n";
        std::cout << "Su Mo Tu We Th Fr Sa\n";
        std::cout << " 1  2  3  4  5  6  7\n";
        std::cout << " 8  9 10 11 12 13 14\n";
        std::cout << "15 16 17 18 19 20 21\n";
        std::cout << "22 23 24 25 26 27 28\n";
        std::cout << "29 30\n";
    }

    void makeReservation() {
        std::cout << "\nGroup Options:\n";
        std::cout << "1. Small Group (10 PAX)\n";
        std::cout << "2. Big Group (20 PAX)\n";
        std::cout << "\nChoose the size of your group: ";
        int groupChoice;
        std::cin >> groupChoice;

        if (groupChoice != 1 && groupChoice != 2) {
            std::cout << "Invalid selection. Please try again.\n";
            return;
        }

        showCalendar();

        std::cout << "\nChoose the day of your reservation (1-30): ";
        int dayChoice;
        std::cin >> dayChoice;

        if (dayChoice < 1 || dayChoice > 30) {
            std::cout << "Invalid day selection. Please try again.\n";
            return;
        }

        std::cout << "\nReservation confirmed for ";
        if (groupChoice == 1) {
            std::cout << "a Small Group (10 PAX) ";
        } else {
            std::cout << "a Big Group (20 PAX) ";
        }
        std::cout << "on September " << dayChoice << ", 2024.\n";
        std::cout << "\nPLEASE PROCEED TO COUNTER TO FINALIZE THE MEALS FOR YOUR EVENT AND SETTLE YOUR 50% DOWNPAYMENT.\n";
        std::cout << "\n--------------------------------------------------------------------------END OF TRANSACTION--------------------------------------------------------------------------\n\n\n";
    }

    void displayOptions() {
        while (true) {
            std::cout << "\nWelcome to ACE's Restaurant!\n";
            std::cout << "1. Make an Order\n";
            std::cout << "2. Check Availability\n";
            std::cout << "3. Make a Reservation (for September 2024)\n";
            std::cout << "\nWhat do you want to do?: ";
            int option;
            std::cin >> option;

            if (option == 1) {
                makeOrder();
            } else if (option == 2) {
                std::cout << "\nMenu Options:\n";
                std::cout << "1. Sizzling\n"; // Changed "Food Menu" to "Sizzling"
                std::cout << "2. Lutong Pinoy\n";
                std::cout << "\nChoose a menu to check availability: ";
                int menuChoice;
                std::cin >> menuChoice;

                const std::vector<Item>* menu = nullptr;
                if (menuChoice == 1) {
                    menu = &sizzlingMenu;
                    chosenMenu = "Sizzling"; // Set chosen menu
                } else if (menuChoice == 2) {
                    menu = &lutongPinoyMenu;
                    chosenMenu = "Lutong Pinoy"; // Set chosen menu
                } else {
                    std::cout << "Invalid selection. Please try again.\n";
                    continue;
                }

                std::cout << "\nChosen Menu: " << chosenMenu << "\n"; // Display chosen menu
                showMenu(*menu, false, false); // Display items in the chosen menu without prices

                std::string readyToOrder;
                std::cout << "\nReady to order? (Yes/No): ";
                std::cin >> readyToOrder;
                if (readyToOrder == "Yes" || readyToOrder == "yes") {
                    showMenu(*menu, false, true); // Display items in the chosen menu with prices
                    addItemToCart(*menu); // Call function to add items to cart
                    processTransaction();
                } else {
                    std::cout << "\nOKAY GOT IT!\n\n";
                    std::cout << "\n--------------------------------------------------------------------------END OF TRANSACTION--------------------------------------------------------------------------\n\n\n\n";
                }
            } else if (option == 3) {
                makeReservation();
            } else {
                std::cout << "Invalid option. Please choose again.\n";
            }
        }
    }
};

int main() {
    POS pos;
    pos.displayOptions();
    return 0;
}
