#ifndef AMOUNT_H
#define AMOUNT_H

#pragma once
#include <cstddef> // Required for std::size_t, etc.
#include <string>
#include <utility> // For std::pair
#include "currency.h"
// -------------------------------------------
// Rounding Modes (Phase 2, Item 3)
// -------------------------------------------
enum class RoundingMode {
    Truncate,
    Floor,
    Ceil,
    Bankers,
    HalfAwayFromZero, 
    HalfTowardsZero   
};

struct Amount {
    long long value;
    Currency currency;
};

// The Amount class declaration must be complete before
// any structure that uses it as a value member.
class Amount {
public:
    // Constructors
    Amount(const std::string &strValue, int decimals);
    Amount(const std::string &strValue, const Currency &cur);
    Amount(std::string raw, int decimals, bool rawInput, bool neg); // Corrected
    Amount(const Amount &other);
    Amount(Amount &&other);

    // Static factory
    static Amount fromSmallestUnit(const std::string &integerValue, const Currency &cur, bool neg);

    // Arithmetic operators (Phase 1/2)
    Amount operator+(const Amount &other) const;
    Amount operator-(const Amount &other) const;
    Amount operator*(const Amount &other) const;
    Amount operator/(const Amount &other) const;
    // Removed duplicate: Amount operator+(const Amount &other) const;
    
    // New: Conversion to raw smallest unit string (Phase 4, Item 4)
    std::string toSmallestUnitString() const;
    // New: Modulo operator (returns the remainder, Phase 2, Item 4)
    Amount operator%(const Amount &other) const;

    // New: Explicit division with remainder access (Phase 2, Item 4)
    // NOTE: This declaration will refer to the struct defined below.
    struct DivisionResult divide(const Amount &other, RoundingMode mode) const;
    
    // Comparison operators
    bool operator==(const Amount &other) const;
    bool operator!=(const Amount &other) const;
    bool operator<(const Amount &other) const;
    bool operator>(const Amount &other) const;
    bool operator<=(const Amount &other) const;
    bool operator>=(const Amount &other) const;

    // Utility
    std::string toString() const;
    // Removed duplicate: std::string toString() const;

    // Getter for currency symbol
    const std::string& getCurrencySymbol() const { return currency; }
    
private:
    std::string value;
    int decimals;
    bool negative;
    std::string currency; 

    // Helper functions (String-based Multiprecision Backend)
    static std::string trimZeros(const std::string &s);
    static int compareStrings(const std::string &a, const std::string &b);
    static std::string addStrings(const std::string &a, const std::string &b);
    static std::string subStrings(const std::string &a, const std::string &b);
    static std::string mulStrings(const std::string &a, const std::string &b);
    
    // Updated: Uses the helper below for core division logic
    static std::string divStrings(const std::string &a, const std::string &b, int scale, RoundingMode mode);
    
    // New: Helper that returns raw quotient and remainder strings (Phase 2, Item 4)
    static std::pair<std::string, std::string> 
        divStringsWithRemainder(const std::string &a, const std::string &b);
};


// -------------------------------------------
// Structure for Division Result (MOVED HERE - after Amount definition)
// -------------------------------------------
struct DivisionResult {
    Amount quotient;
    Amount remainder;
};

#endif