#include "TaxableProduct.h"
#include <iostream>
#include <iomanip>

TaxableProduct::TaxableProduct(int prodID, const std::string &prodName, double prodPrice, int prodQuantity) : Product(prodID, prodName, prodPrice, prodQuantity) {}

double TaxableProduct::calculateFinalPrice() const
{
    return price * (1 + taxRate);
}

std::string TaxableProduct::getProductType() const
{
    return "Taxable Product";
}

void TaxableProduct::display() const
{
    std::cout << std::left << std::fixed << std::setprecision(2)
              << std::setw(5)  << getProductID()
              << std::setw(28) << "Taxable Product"
              << std::setw(18) << getName()
              << "R" << std::setw(14) << getPrice()
              << std::setw(10) << getQuantityInStock()
              << std::setprecision(0)
              << std::setw(12) << (taxRate * 100)
              << std::setw(12) << "-"
              << std::fixed << std::setprecision(2)
              << "R" << calculateFinalPrice()
              << std::endl;
}
