#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "Product.h"
#include "Order.h"

/*
 InventoryManager Class

 This class manages all products stored in the system inventory.
 It is responsible for:

 - Adding new products
 - Removing products
 - Searching for products
 - Displaying products
 - Processing customer orders

 The class is thread-safe because multiple worker threads may
 attempt to process orders at the same time.
*/

class InventoryManager
{
private:

    // Map storing all products in the inventory.
    // Key = Product ID
    // Value = Unique pointer to Product object
    std::map<int, std::unique_ptr<Product>> products;

    // Mutex used to protect inventory from race conditions
    // when multiple threads access the product map
    std::mutex inventoryMutex;

    std::vector<Order> completedOrders;
public:

    InventoryManager();
    virtual ~InventoryManager();

    void loadProductsFromFile(const std::string& filename);
    void saveProductsToFile(const std::string& filename);
    int getHighestProductID() const;
    int getRandomProductID();

    // Adds a new product into the inventory
    bool addProduct(std::unique_ptr<Product> product);

    // Removes a product from inventory using product ID
    bool removeProduct(int productID);

    // Searches for a product by ID
    Product* searchProduct(int productID);

    // Displays all products currently in inventory
    void displayAllProducts();

    // Displays all products sorted by final price
    void displayProductsSortedByPrice();

    // Displays all products sorted by quantity in stock
    void displayProductsSortedByQuantity();

    // Processes a customer order
    // Updates stock and order status
    void processOrder(std::unique_ptr<Order> order);
};

#endif
