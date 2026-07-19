#include <iostream>
#include <map>
#include <string>
#include <memory>
#include <vector>
#include <mutex>
#include <thread>
#include <cstdlib>
#include <ctime>

#include "Product.h"
#include "TaxableProduct.h"
#include "TaxableDiscountedProduct.h"
#include "Order.h"
#include "CLI.h"
#include "OrderProcessing.h"
#include "OrderQueue.h"

using namespace std;

int main()
{
    srand(time(0));

    CLI cli;
    cli.showMenu();

    return 0;
}
