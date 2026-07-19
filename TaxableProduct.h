#ifndef TAXABLEPRODUCT_H_INCLUDED
#define TAXABLEPRODUCT_H_INCLUDED

#include "Product.h"

class TaxableProduct : public Product {
private:
    static constexpr double taxRate = 0.15;

public:
    TaxableProduct(int prodID, const std::string &prodName, double prodPrice, int prodQuantity);

    void display() const override;
    double calculateFinalPrice() const override;
    std::string getProductType() const override;
};

#endif // TAXABLEPRODUCT_H_INCLUDED
