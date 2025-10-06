#include "amount.h"
#include "currency.h"
#include <iostream>
#include <stdexcept>

// Local currencies for tests
const Currency BTC_CUR("Bitcoin", "BTC", 8, "satoshi");
const Currency USD_CUR("US Dollar", "USD", 2, "cent");

// Simple assert helper
void checkEqual(const std::string& testName, const std::string& got, const std::string& expected) {
    if (got != expected) {
        std::cerr << "[FAIL] " << testName << " → expected: " << expected << " | got: " << got << std::endl;
        throw std::runtime_error("Test failed: " + testName);
    } else {
        std::cout << "[PASS] " << testName << " → " << got << std::endl;
    }
}

void testAmountArithmetic() {
    std::cout << "\n--- Running Amount Arithmetic Tests ---\n";

    Amount a("123.45678901", BTC_CUR);
    Amount b("0.00000099", BTC_CUR);

    // Addition
    Amount sum = a + b;
    checkEqual("Addition maintains precision", sum.toString(), "123.45679000");

    // Subtraction
    Amount diff = a - b;
    checkEqual("Subtraction works", diff.toString(), "123.45678802");

    // Multiplication
    Amount one("1.00000000", BTC_CUR);
    Amount two("2.00000000", BTC_CUR);
    Amount prod = one * two;
    checkEqual("Multiplication precision", prod.toString(), "2.0000000000000000");

    // Currency Safety
    Amount usd_amount("10.00", USD_CUR);
    bool caught = false;
    try { Amount bad = a + usd_amount; } catch (const std::runtime_error&) { caught = true; }
    if (!caught) throw std::runtime_error("[FAIL] Currency mismatch addition did not throw");
    else std::cout << "[PASS] Currency mismatch addition threw correctly\n";

    caught = false;
    try { Amount bad = a - usd_amount; } catch (const std::runtime_error&) { caught = true; }
    if (!caught) throw std::runtime_error("[FAIL] Currency mismatch subtraction did not throw");
    else std::cout << "[PASS] Currency mismatch subtraction threw correctly\n";

    caught = false;
    try { Amount bad = a % usd_amount; } catch (const std::runtime_error&) { caught = true; }
    if (!caught) throw std::runtime_error("[FAIL] Currency mismatch modulo did not throw");
    else std::cout << "[PASS] Currency mismatch modulo threw correctly\n";

    // Multiplication/Division allowed
    try { Amount ok1 = a * usd_amount; Amount ok2 = a / usd_amount; }
    catch (...) { throw std::runtime_error("[FAIL] Multiplication/Division with USD should not throw"); }
    std::cout << "[PASS] Multiplication/Division with USD allowed\n";
}

void testAmountDivisionAndModulo() {
    std::cout << "\n--- Running Amount Division/Modulo Tests ---\n";

    Amount a("10.00000000", BTC_CUR); // 1000000000 satoshis
    Amount b("3.00000000", BTC_CUR);  // 300000000 satoshis
    Amount c("0.00000003", BTC_CUR);  // 3 satoshis

    // Division
    Amount quot = a / b;
    checkEqual("Division with Bankers rounding", quot.toString(), "3.33333333");

    // Modulo
    Amount rem = a % b;
    checkEqual("Modulo remainder check", rem.toString(), "1.00000000");

    Amount expected_rem_a_b("1.00000000", BTC_CUR);
    if (!(rem == expected_rem_a_b))
        throw std::runtime_error("[FAIL] Remainder comparison failed");
    else
        std::cout << "[PASS] Remainder comparison works\n";

    // Small remainder check
    Amount quot_small = a / c; 
    Amount rem_small = a % c;
    Amount expected_rem_small = Amount::fromSmallestUnit("1", BTC_CUR, false);

    checkEqual("Small remainder (satoshi)", rem_small.toSmallestUnitString(), "1");
}

int main() {
    try {
        testAmountArithmetic();
        testAmountDivisionAndModulo();
        std::cout << "\n✅ All tests passed successfully.\n";
    } catch (const std::exception& e) {
        std::cerr << "\n❌ Test suite failed: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
