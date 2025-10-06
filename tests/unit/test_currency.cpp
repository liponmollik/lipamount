#include <cassert>
#include <iostream>
#include "currency.h"

int main() {
    Currency usd{"USD", 2};

    // Decimals check
    assert(usd.decimals == 2 && "Decimals should be 2");

    // Symbol check
    assert(usd.symbol == "USD" && "Symbol should be USD");

    std::cout << "All currency tests passed ✅" << std::endl;
    return 0;
}
