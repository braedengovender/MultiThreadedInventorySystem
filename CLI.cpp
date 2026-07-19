#include "CLI.h"
#include "Product.h"
#include "TaxableProduct.h"
#include "DiscountedProduct.h"
#include "TaxableDiscountedProduct.h"
#include "OrderProcessing.h"
#include "OrderQueue.h"

#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <vector>
#include <chrono>
#include <iomanip>

using namespace std;

const std::string RESET = "\033[0m";
const std::string GREEN = "\033[32m";
const std::string RED   = "\033[31m";
const string CYAN = "\033[36m";
const string YELLOW = "\033[33m";
const string BLUE  = "\033[34m";



CLI::CLI() {
    inventoryManager.loadProductsFromFile("products.txt");
    nextProductID = inventoryManager.getHighestProductID() + 1;
}


void CLI::printBanner()
{
    const string GREEN = "\033[32m";
    const string RESET = "\033[0m";


    cout << GREEN;
    //cout << "=====================================================================\n";
    cout << " _   _ ________   ___   _ _____   _      ____   ____ ___ ____ _____ \n";
    cout << "| \\ | | ____\\ \\ / / | | / ___| | |    / ___| / ___|_ _/ ___|_   _|\n";
    cout << "|  \\| |  _|  \\ V /| | | \\___ \\ | |   | |  _  \\___ \\| | |     | |  \n";
    cout << "| |\\  | |___ / . \\| |_| |___) || |___| |_| |  ___) | | |___  | |  \n";
    cout << "|_| \\_|_____/_/ \\_\\\\___/|____/ |_____|\\____| |____/___\\____| |_|  \n";
    //cout << "=====================================================================\n";
    cout << "                       NEXUS LOGISTICS\n";
    cout << "             Real-Time Inventory & Trading System\n";
    //cout << "=====================================================================\n";
    cout<< endl;
    cout << RESET;
}





void CLI::showMenu() {
    int choice;
    system("cls");
        printBanner();

    do {
        cout << "\n|=================================================================|" << endl;
        cout << CYAN << "|                           MAIN MENU                             |" << RESET << endl;
        cout << "|=================================================================|"<< endl;

        cout << "|  1. Add a new product to inventory.                             |\n";
        cout << "|  2. Remove a product.                                           |\n";
        cout << "|  3. Display all products.                                       |\n";
        cout << "|  4. Search for a product by ID.                                 |\n";
        cout << "|  5. Sort products by price or quantity.                         |\n";
        cout << "|  6. Process customer orders.                                    |\n";
        cout << "|  7. Exit.                                                       |\n";
        cout << "===================================================================" <<endl;

        //cout << endl;
        cout << "Enter your choice: ";
        cin >> choice;



        if (cin.fail()) { // Checks if the last input operation failed
            cin.clear(); // Resets the error
            cin.ignore(1000, '\n'); // Removed the invalid input so it does not get read again
            cout << RED << "Invalid input. Please enter a number." << RESET<< endl;
            continue; // Jumps back to the start of the loop - giving the user another chance to enter the correct data
        }

        if (choice < 1 || choice > 7) {
            cout <<RED<< "Invalid choice. Please select a number from 1 to 7." <<RESET<< endl;
            continue;
        }

        cout << endl;
        handleChoice(choice);
    } while (choice != 7);
}


void CLI::handleChoice(int choice)
{
    switch(choice)
    {
        case 1:
            addNewProductMenu();
            cout << endl;
            break;
        case 2:
            removeProductMenu();
            cout << endl;
            break;
        case 3:
            displayProductsMenu();
            cout << endl;
            break;
        case 4:
            searchProductsMenu();
            cout << endl;
            break;
        case 5:
            sortProductsMenu();
            cout << endl;
            break;
        case 6:
            processOrdersMenu();
            cout << endl;
            break;
        case 7:
            cout << "Exiting....";
            cout << endl;
            break;
        default:
            cout <<RED<< "Invalid choice. Please re-enter a valid number." <<RESET<< endl;
    }
}

void CLI::addNewProductMenu()
{
    string name;
    int quantity, type;
    double price, discount;

    //Prompt user for product name they want to add
    cout << "\nEnter product name: ";
    cin >> ws; // removes any leading whitespace
    getline(cin, name); // reads the entire line until the user hits 'Enter'

    // Prompt user for product price
    cout << "Enter product price: R";
    cin >> price;

    while (cin.fail() || price < 0)
    {
    cin.clear();
    cin.ignore(1000, '\n');

    cout << RED<< "Invalid input! Price cannot be negative. Enter again: R" << RESET;
    cin >> price;
    }

    // prompt user for product quantity
    cout << "Enter quantity: ";
    cin >> quantity;

    while (cin.fail() || quantity < 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout <<RED<< "Invalid input! Quantity cannot be negative. Enter again: "<<RESET;
        cin >> quantity;
    }

    cout << "\nSelect product type:\n";
    cout << "1. Taxed\n";
    cout << "2. Discounted\n";
    cout << "3. Taxed + Discounted\n";
    cout << "Enter choice: ";
    cin >> type;


    bool newProductAdded = false;

    if (type == 1) {
        newProductAdded = inventoryManager.addProduct(
        make_unique<TaxableProduct>(nextProductID, name, price, quantity)
    );
    }
    else if (type == 2) {
        cout << "\nEnter discount percentage as a decimal: (Example 5% = 0.05): ";
        cin >> discount;

        newProductAdded = inventoryManager.addProduct(
        make_unique<DiscountedProduct>(nextProductID, name, price, quantity, discount)
    );
}
    else if (type == 3) {
         cout << "\nEnter discount percentage as a decimal: (Example 5% = 0.05): ";
         cin >> discount;

         newProductAdded = inventoryManager.addProduct(
         make_unique<TaxableDiscountedProduct>(nextProductID, name, price, quantity, discount)
       );
    }
    else {
         cout << RED << "\nInvalid product type. Product not added." << RESET<< endl;
         return;
}

if (newProductAdded)
{
    nextProductID++;
}

inventoryManager.saveProductsToFile("products.txt");
}

void CLI::removeProductMenu()
{
    displayProductsMenu();

    int id;
    cout << "\nEnter Product ID to remove: ";
    cin >> id;
    if (inventoryManager.removeProduct(id))
    {
        inventoryManager.saveProductsToFile("products.txt"); // only saves if the removal actually worked
    } else {
        cout << RED <<  "Product Not found." << RESET<< endl;
    }
}

void CLI::displayProductsMenu() {
    inventoryManager.displayAllProducts();
}

void CLI::searchProductsMenu()
{
    int id;
    cout << "\nEnter product ID to search: ";
    cin >> id;

    Product *product = inventoryManager.searchProduct(id);

    if (product != nullptr)
    {
        cout << GREEN<<"\n=============================================================================================================" <<RESET<< endl;
        cout << "SEARCH RESULT" << endl;
        cout << GREEN<<"=============================================================================================================" <<RESET<< endl;

        cout << left
             << setw(5)  << "ID"
             << setw(28) << "Type"
             << setw(18) << "Name"
             << setw(15) << "Price"
             << setw(10) << "Qty"
             << setw(12) << "Tax"
             << setw(12) << "Discount"
             << "Final Price" << endl;

        cout << "-------------------------------------------------------------------------------------------------------------" <<RESET<< endl;

        product->display();
    }
    else
    {
        cout <<RED<< "Product not found." <<RESET<< endl;
    }
}

void CLI:: sortProductsMenu()
{
    int choice;
    cout << "Sort by: " << endl;
    cout << "1. Price " << endl;
    cout << "2. Quantity " << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        inventoryManager.displayProductsSortedByPrice();
    } else if (choice == 2) {
        inventoryManager.displayProductsSortedByQuantity();
    } else {
        cout <<RED<< "Invalid choice. " <<RESET<< endl;
    }
}

void CLI::processOrdersMenu()
{
    int numberOfOrders;
    cout << "\nEnter the number of random orders to process: ";
    cin >> numberOfOrders;

    if (numberOfOrders <= 0)
    {
        cout << RED<<"Invalid number of orders." <<RESET<< endl;
        return;
    }

    OrderQueue orderQueue; // creates a queue for orders
    OrderProcessing orderProcessing(&inventoryManager, &orderQueue, numberOfOrders, nextOrderID); // creates order processing object and gives it access to the inventory manager and queue

    std::vector<std::thread> producerThreads; // stores the producer threads
    std::vector<std::thread> helperThreads; // stores the helper threads

    const int numPlacers = 2;
    const int numHelpers = 5;

    cout <<GREEN<< "\n===== ORDER PROCESSING STARTED ========================================================\n" <<RESET;
    cout<<endl;
    // start order placing threads
    for (int i = 0; i < numPlacers; i++) {
        producerThreads.push_back(std::thread(&OrderProcessing::orderPlacer, &orderProcessing));
    }

    // start order helper threads
    for (int i = 0; i < numHelpers; i++){
        helperThreads.push_back(std::thread(&OrderProcessing::orderHelper, &orderProcessing));
    }

    std::this_thread::sleep_for(std::chrono::seconds(3));

    // stop creating new orders
    orderProcessing.stop();

    // wait for placers to finish
    for (auto &t: producerThreads) {
        t.join();
    }

    // sends stop signals to the helper threads
    for (int i = 0; i < numHelpers; i++) {
            orderQueue.push(nullptr);
    }

    // waits for helper threads to finish
    for (auto &t: helperThreads) {
        t.join();
    }

    nextOrderID = orderProcessing.getNextOrderID();

    inventoryManager.saveProductsToFile("products.txt");

    cout<<endl;
    cout <<GREEN<< "===== ORDER PROCESSING COMPLETED ======================================================\n\n" <<RESET ;
}
