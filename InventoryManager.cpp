#include "InventoryManager.h"
#include "TaxableProduct.h"
#include "DiscountedProduct.h"
#include "TaxableDiscountedProduct.h"
#include <iomanip>

#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream> // for file reading & writing/ saving
#include <sstream> // for splitting each line
#include <thread>

const std::string RESET = "\033[0m";
const std::string GREEN = "\033[32m";
const std::string RED   = "\033[31m";

InventoryManager::InventoryManager()
{
    // Constructor
}

InventoryManager::~InventoryManager()
{
    // Destructor
}

void InventoryManager::loadProductsFromFile(const std::string &filename) {
    std::lock_guard<std::mutex> lock(inventoryMutex);

    std::ifstream inFile(filename); // opens the file for reading

    if (!inFile.is_open())
    {
        std::cout << "Could not open file: " << filename << std::endl;
        return;
    }

    products.clear(); // clears current inventory before loading from file

    std::string type, idStr, name, priceStr, quantityStr, discountStr, line;

    while (std::getline(inFile, line)) // reads the file one line at a time
    {
        if (line.empty())
        {
            continue;
        }

        std::stringstream ss(line); // treats the line like input and splits it up

        std::getline(ss, type, ','); // reads from the line until it reaches the comma
        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, priceStr, ',');
        std::getline(ss, quantityStr, ',');
        std::getline(ss, discountStr, ',');

        int id = std::stoi(idStr); // converts string to integer
        double price = std::stod(priceStr); // converts string to double
        int quantity = std::stoi(quantityStr);
        double discount = std::stod(discountStr);

        if (type == "Taxable")
        {
            products[id] = std::make_unique<TaxableProduct>(id, name, price, quantity); // creates the product object and stores it in the map
        }
        else if (type == "Discounted")
        {
            products[id] = std::make_unique<DiscountedProduct>(id, name, price, quantity, discount);
        }
        else if (type == "TaxableDiscounted")
        {
            products[id] = std::make_unique<TaxableDiscountedProduct>(id, name, price, quantity, discount);
        }
        else
        {
            std::cout << "Invalid product type in file: " << type << std::endl;
        }
    }

    inFile.close();
}

void InventoryManager::saveProductsToFile(const std::string &filename)
{
    std::lock_guard<std::mutex> lock(inventoryMutex); // protects inventory while saving

    std::ofstream outFile(filename); // opens the text file for writing - rewrites from the beginning

    if (!outFile.is_open())
    {
        std::cout << "Could not open file for writing: " << filename << std::endl;
        return;
    }

    for (auto &pair : products) // loops through every product in the inventory map
    {
        Product* product = pair.second.get(); // gets the raw pointer from the unique_ptr so we can access the product object.

        std::string type;
        double discount = 0.0;

        // determine the actual product type
        if (dynamic_cast<TaxableDiscountedProduct*>(product) != nullptr) // checks what the actual derived type the product is so that the correct type name can be written to the file
        {
            type = "TaxableDiscounted";
            discount = dynamic_cast<TaxableDiscountedProduct*>(product)->getDiscountRate();
        }
        else if (dynamic_cast<DiscountedProduct*>(product) != nullptr)
        {
            type = "Discounted";
            discount = dynamic_cast<DiscountedProduct*>(product)->getDiscountRate();
        }
        else if (dynamic_cast<TaxableProduct*>(product) != nullptr)
        {
            type = "Taxable";
            discount = 0.0;
        }

        // writes one line into the file
        outFile << type << "," << product->getProductID() << "," << product->getName() << "," << product->getPrice() << "," << product->getQuantityInStock() << "," << discount << std::endl;
    }

    outFile.close(); // closes the file
}

int InventoryManager::getHighestProductID() const
{
    if (products.empty())
    {
        return 0;
    }

    return products.rbegin()->first; // gives the highest product ID
}

int InventoryManager::getRandomProductID()
{
    std::lock_guard<std::mutex> lock(inventoryMutex);
    if (products.empty())
    {
        return 0;
    }

    // collects all product IDs into a vector
    std::vector<int> ids;
    for (const auto &pair : products)
    {
        ids.push_back(pair.first);
    }

    // picks a random index using rand()
    int randomIndex = rand() % ids.size();
    return ids[randomIndex];
}
/*
 Adds a new product to the inventory.

 The function uses a mutex lock to prevent multiple
 threads from modifying the inventory at the same time.
*/
bool InventoryManager::addProduct(std::unique_ptr<Product> product)
{
    std::lock_guard<std::mutex> lock(inventoryMutex);

    for (auto& pair : products)
    {
        if (pair.second->getName() == product->getName() &&
            pair.second->getProductType() == product->getProductType())
        {
            pair.second->addStock(product->getQuantityInStock());
            pair.second->setPrice(product->getPrice());

            std::cout << GREEN<< "Product already exists. Stock and price updated successfully.\n" << RESET << std::endl;
            return false;
        }
    }

    int id = product->getProductID();
    products[id] = std::move(product);

    std::cout << GREEN << "Product added successfully. ID: " << id << RESET << std::endl;
    return true;
}

/*
 Removes a product from the inventory.

 Returns true if the product existed and was removed.
 Returns false if the product was not found.
*/
bool InventoryManager::removeProduct(int productID)
{
    std::lock_guard<std::mutex> lock(inventoryMutex);

    auto it = products.find(productID);

    if (it != products.end())
    {
        products.erase(it);

        std::cout << GREEN << "Product Removed successfully.\n" << RESET ;

        return true;
    }

    return false;
}


/*
 Searches for a product by its ID.

 Returns a raw pointer to the product if found.
 Returns nullptr if the product does not exist.
*/
Product* InventoryManager::searchProduct(int productID)
{
    std::lock_guard<std::mutex> lock(inventoryMutex);

    auto it = products.find(productID);

    if (it != products.end())
        return it->second.get();

    return nullptr;
}


/*
 Displays all products currently stored in inventory.
*/
void InventoryManager::displayAllProducts()
{
    std::lock_guard<std::mutex> lock(inventoryMutex);

    if (products.empty())
    {
        std::cout << RED << "Inventory is empty.\n" <<RESET;
        return;
    }

    std::cout << GREEN<< "\n===============================================================================================================" <<RESET<<std::endl;
    std::cout << "DISPLAY ALL PRODUCTS" << std::endl;
    std::cout << GREEN<< "===============================================================================================================" <<RESET<< std::endl;

    std::cout << std::left
              << std::setw(5)  << "ID"
              << std::setw(28) << "Type"
              << std::setw(18) << "Name"
              << std::setw(15) << "Price"
              << std::setw(10) << "Qty"
              << std::setw(12) << "Tax"
              << std::setw(12) << "Discount"
              << "Final Price" << std::endl;

    std::cout << "---------------------------------------------------------------------------------------------------------------" << std::endl;

    for (auto &pair : products)
    {
        pair.second->display();
    }
}

void InventoryManager::displayProductsSortedByPrice()
{
    std::lock_guard<std::mutex> lock(inventoryMutex); // locks the mutex to ensure thread-safe access to the inventory

    if (products.empty()) // checks if the inventory is empty
    {
        std::cout << "Inventory is empty.\n";
        return;
    }

    std::vector<Product*> temp;

    for (auto &pair : products) // copies all product pointers from the map into a temporary vector i.e. 'temp'
    {
        temp.push_back(pair.second.get()); // pair.second is a unique_ptr<Product>, so .get() gives the raw Product pointer. push_back then adds the actual product pointer to the end of the vector
    }

    // sorts the vector by final price in ascending order
    // temp.begin() = start of the vector
    // temp.end() = end of the vector
    std::sort(temp.begin(), temp.end(),
        [](Product* a, Product* b) // comparison function
        {
            return a->calculateFinalPrice() < b->calculateFinalPrice(); // for any two products 'a' and 'b', return true if 'a' should come before 'b'
        });

     std::cout <<GREEN<< "\n=============================================================================================================" <<RESET<< std::endl;
     std::cout << "PRODUCTS SORTED BY PRICE" << std::endl;
     std::cout <<GREEN<< "=============================================================================================================" <<RESET<< std::endl;
     std::cout << std::endl;

     std::cout << std::left
          << std::setw(5)  << "ID"
          << std::setw(28) << "Type"
          << std::setw(18) << "Name"
          << std::setw(15) << "Price"
          << std::setw(10) << "Qty"
          << std::setw(12) << "Tax"
          << std::setw(12) << "Discount"
          << "Final Price" << std::endl;

     std::cout << "-------------------------------------------------------------------------------------------------------------" << std::endl;
    // displays the sorted products
    for (Product* product : temp)
    {
        product->display();
    }
}

void InventoryManager::displayProductsSortedByQuantity()
{
    std::lock_guard<std::mutex> lock(inventoryMutex); // locks the mutex to ensure thread-safe access to the inventory

    if (products.empty()) // checks if the inventory is empty
    {
        std::cout << "Inventory is empty.\n";
        return;
    }

    std::vector<Product*> temp;

    for (auto &pair : products) // copies all product pointers from the map into a temporary vector i.e. 'temp'
    {
        temp.push_back(pair.second.get()); // pair.second is a unique_ptr<Product>, so .get() gives the raw Product pointer. push_back then adds the actual product pointer to the end of the vector
    }

    // sorts the vector by quantity in ascending order
    // temp.begin() = start of the vector
    // temp.end() = end of the vector
    std::sort(temp.begin(), temp.end(),
        [](Product* a, Product* b) // comparison function
        {
            return a->getQuantityInStock() < b->getQuantityInStock(); // for any two products 'a' and 'b', return true if 'a' should come before 'b'
        });

    std::cout <<GREEN<< "\n=============================================================================================================" <<RESET<< std::endl;
    std::cout << "PRODUCTS SORTED BY QUANTITY" << std::endl;
    std::cout <<GREEN<< "=============================================================================================================" <<RESET<<std::endl;
    std::cout << std::endl;

    std::cout << std::left
          << std::setw(5)  << "ID"
          << std::setw(28) << "Type"
          << std::setw(18) << "Name"
          << std::setw(15) << "Price"
          << std::setw(10) << "Qty"
          << std::setw(12) << "Tax"
          << std::setw(12) << "Discount"
          << "Final Price" << std::endl;

    std::cout << "-------------------------------------------------------------------------------------------------------------" << std::endl;
    // displays the sorted products
    for (Product* product : temp)
    {
        product->display();
    }
}

/*
 Processes a customer order.

 Steps:
 1. Find the requested product
 2. Check if enough stock is available
 3. Reduce stock
 4. Mark order success or failure
*/
void InventoryManager::processOrder(std::unique_ptr<Order> order)
{
    std::lock_guard<std::mutex> lock(inventoryMutex);

    int productID = order->getProductID();
    int quantityRequested = order->getQuantityRequested();

    auto it = products.find(productID);

    // If product does not exist
    if (it == products.end())
    {
        order->markFail();
        std::cout << "Thread " << std::this_thread::get_id()
                  << " | Order #" << order->getOrderID()
                  << " | FAILED"
                  << " | Product ID: " << productID
                  << " not found" << std::endl;
        return;
    }

    Product* product = it->second.get();
    int oldStock = product->getQuantityInStock();

    // Check if enough stock is available
    if (oldStock < quantityRequested)
    {
        order->markFail();
        std::cout << std::left
                  << std::setw(10) << ("Thread " + std::to_string(std::hash<std::thread::id>{}(std::this_thread::get_id()) % 100))
                  << std::setw(12) << ("| Order #" + std::to_string(order->getOrderID()))
                  << std::setw(10) << "| FAILED"
                  << std::setw(25) << ("| " + product->getName() + " (ID: " + std::to_string(productID) + ")")
                  << std::setw(15) << ("| Requested: " + std::to_string(quantityRequested))
                  << ("| Available: " + std::to_string(oldStock))
                  << std::endl;
        return;
    }

    // Reduce product stock if enough is available
    product->reduceStock(quantityRequested);

    int newStock = product->getQuantityInStock();
    double finalPrice = product->calculateFinalPrice();

    // Mark order as successful
    order->markSuccess(finalPrice);

    // Store the order once
    completedOrders.push_back(*order);

    std::cout << std::left
              << std::setw(10) << ("Thread " + std::to_string(std::hash<std::thread::id>{}(std::this_thread::get_id()) % 100))
              << std::setw(12) << ("| Order #" + std::to_string(order->getOrderID()))
              << std::setw(10) << "| SUCCESS"
              << std::setw(25) << ("| " + product->getName() + " (ID: " + std::to_string(productID) + ")")
              << std::setw(15) << ("| Quantity: " + std::to_string(quantityRequested))
              << ("| Stock: " + std::to_string(oldStock) + " -> " + std::to_string(newStock))
              << std::endl;
}


