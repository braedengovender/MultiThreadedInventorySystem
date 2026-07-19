#ifndef CLI_H_INCLUDED
#define CLI_H_INCLUDED

#include "InventoryManager.h"
#include "Order.h"

#include <vector>

class CLI {
private:
    InventoryManager inventoryManager;
    std::vector<Order> orders;

    int nextProductID = 1;
    int nextOrderID = 1;

    void addNewProductMenu();
    void removeProductMenu();
    void displayProductsMenu();
    void searchProductsMenu();
    void sortProductsMenu();
    void processOrdersMenu();

    void handleChoice(int choice);
    void printBanner();

public:
    CLI();
    void showMenu();
};
#endif // CLI_H_INCLUDED
