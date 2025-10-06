/*
Integration Testing Phase 1. It demonstrates:
- Currency registration (BTC, PEPE, ETH)
- Amount creation from string and smallest unit
- Arithmetic operations (+, -, *, / with Bankers rounding)
- Comparison operations
- Negative amount handling

This main file will act as the core test harness for your library 
before scaling to multiple projects.
*/

#include <iostream>
#include <stdexcept>
#include "amount.h"
#include "currency.h"

int main(int argc, char* argv[]) {
    try {
        std::cout << "\n--- Integration Demo ---\n";

        // Register currencies
        Currency BTC("Bitcoin", "BTC", 8, "satoshi");
        Currency PEPE("PepeCoin", "PEPE", 28, "wei");
        Currency ETH("Ethereum", "ETH", 18, "wei");

        CurrencyRegistry::registerCurrency(BTC);
        CurrencyRegistry::registerCurrency(PEPE);
        CurrencyRegistry::registerCurrency(ETH);

        // Construct Amounts from string
        Amount a1("0.12345678", BTC);
        Amount a2("1.00000000", BTC);

        Amount b1("123.45678901234567890123456789", PEPE);
        Amount b2("1.0000000000000000000000000001", PEPE);

        // Construct Amounts from smallest unit
        Amount a3 = Amount::fromSmallestUnit("12345678", BTC, false);
        Amount b3 = Amount::fromSmallestUnit("12345678901234567890123456789", PEPE, false);

        // Display amounts
        std::cout << "a1: " << a1.toString() << " " << a1.getCurrencySymbol() << std::endl;
        std::cout << "a2: " << a2.toString() << " " << a2.getCurrencySymbol() << std::endl;
        std::cout << "b1: " << b1.toString() << " " << b1.getCurrencySymbol() << std::endl;
        std::cout << "b2: " << b2.toString() << " " << b2.getCurrencySymbol() << std::endl;

        // Smallest unit string
        std::cout << "a1 smallest unit: " << a1.toSmallestUnitString() << std::endl;
        std::cout << "b1 smallest unit: " << b1.toSmallestUnitString() << std::endl;

        // Arithmetic tests
        Amount aSum = a1 + a2;
        Amount aDiff = a2 - a1;
        Amount aMul = a1 * a2;
        DivisionResult aDivResult = a2.divide(a1, RoundingMode::Bankers);

        std::cout << "a1 + a2 = " << aSum.toString() << std::endl;
        std::cout << "a2 - a1 = " << aDiff.toString() << std::endl;
        std::cout << "a1 * a2 = " << aMul.toString() << std::endl;
        std::cout << "a2 / a1 = " << aDivResult.quotient.toString()
                  << " (Remainder: " << aDivResult.remainder.toString() << ")" << std::endl;

        // Comparison tests
        std::cout << std::boolalpha;
        std::cout << "a1 == a2? " << (a1 == a2) << std::endl;
        std::cout << "a1 < a2? " << (a1 < a2) << std::endl;
        std::cout << "a2 > a1? " << (a2 > a1) << std::endl;

        // Negative amounts
        Amount aNeg("-0.5", BTC);
        Amount aAddNeg = a1 + aNeg;
        std::cout << "a1 + (-0.5 BTC) = " << aAddNeg.toString() << std::endl;

        // Test currency safety enforcement
        Amount eth_amount("1.0", ETH);
        try {
            Amount invalid_sum = a1 + eth_amount;
            std::cout << "ERROR: Currency mismatch failed to throw.\n";
        } catch (const std::runtime_error& e) {
            std::cout << "Currency mismatch check passed: " << e.what() << "\n";
        }

    } catch (const std::exception &e) {
        std::cerr << "Fatal Error in Demo: " << e.what() << std::endl;
        return 1;
    }

    return 0; // success
}
