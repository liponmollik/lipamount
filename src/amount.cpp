#include "amount.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>

/*
 * ========================
 * Helper Functions (Multiprecision String Arithmetic)
 * ========================
 */

/**
 * @brief Remove leading zeros from a numeric string.
 */
std::string Amount::trimZeros(const std::string &s) {
    size_t pos = s.find_first_not_of('0');
    return (pos == std::string::npos) ? "0" : s.substr(pos);
}

/**
 * @brief Compare two numeric strings without conversion.
 */
int Amount::compareStrings(const std::string &a, const std::string &b) {
    if (a.size() != b.size()) return (a.size() < b.size()) ? -1 : 1;
    return a.compare(b);
}

/**
 * @brief Add two numeric strings.
 */
std::string Amount::addStrings(const std::string &a, const std::string &b) {
    std::string res;
    int carry = 0, i = (int)a.size() - 1, j = (int)b.size() - 1;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        carry = sum / 10;
        res.push_back(sum % 10 + '0');
    }
    std::reverse(res.begin(), res.end());
    return trimZeros(res);
}

/**
 * @brief Subtract b from a (a >= b).
 */
std::string Amount::subStrings(const std::string &a, const std::string &b) {
    std::string res;
    int borrow = 0, i = (int)a.size() - 1, j = (int)b.size() - 1;
    while (i >= 0) {
        int diff = (a[i] - '0') - borrow;
        if (j >= 0) diff -= (b[j--] - '0');
        if (diff < 0) { diff += 10; borrow = 1; } else borrow = 0;
        res.push_back(diff + '0');
        i--;
    }
    // Remove trailing zeros from the temporary reversed result (your original logic)
    while (res.size() > 1 && res.back() == '0') res.pop_back(); 
    std::reverse(res.begin(), res.end());
    return trimZeros(res);
}

/**
 * @brief Multiply two numeric strings.
 */
std::string Amount::mulStrings(const std::string &a, const std::string &b) {
    // Handle "0" case
    if (a == "0" || b == "0") return "0"; 

    std::string res(a.size() + b.size(), '0');
    for (int i = (int)a.size() - 1; i >= 0; --i) {
        int carry = 0;
        for (int j = (int)b.size() - 1; j >= 0; --j) {
            int tmp = (res[i + j + 1] - '0') + (a[i] - '0') * (b[j] - '0') + carry;
            res[i + j + 1] = tmp % 10 + '0';
            carry = tmp / 10;
        }
        res[i] += carry;
    }
    return trimZeros(res);
}

/**
 * @brief Divide numeric strings, returning quotient and remainder (raw values).
 * @return pair<quotient_string, remainder_string>
 */
std::pair<std::string, std::string> Amount::divStringsWithRemainder(const std::string &a, const std::string &b) {
    if (b == "0") throw std::runtime_error("Division by zero");

    std::string dividend = trimZeros(a);
    std::string divisor = trimZeros(b);
    
    if (compareStrings(dividend, divisor) < 0) {
        return {"0", dividend}; 
    }

    std::string quotient;
    std::string current;
    bool started = false;

    for (char c : dividend) {
        current.push_back(c);
        current = trimZeros(current);

        int x = 0;
        while (compareStrings(current, divisor) >= 0) {
            current = subStrings(current, divisor);
            x++;
        }
        
        // Only append to quotient once we've processed the first non-zero digit
        if (x != 0 || started) {
            quotient.push_back(x + '0');
            started = true;
        }
    }

    // If the dividend was shorter than the divisor, the quotient is 0
    if (quotient.empty() && dividend != "0") quotient = "0";

    std::string remainder = trimZeros(current);
    
    return {trimZeros(quotient), remainder};
}


/**
 * @brief Divide numeric strings with scale and rounding.
 */
std::string Amount::divStrings(const std::string &a, const std::string &b, int scale, RoundingMode mode) {
    if (b == "0") throw std::runtime_error("Division by zero");

    // 1. Prepare dividend for (scale + 1) decimal places to get the rounding digit
    std::string dividend = a + std::string(scale + 1, '0');
    std::string divisor = b;

    // 2. Perform the division
    auto [fullQuotient, remainder] = divStringsWithRemainder(dividend, divisor);
    
    // 3. Extract quotient (up to 'scale') and the rounding digit
    // We need to ensure fullQuotient has at least (scale + 1) digits (padded with leading zeros)
    
    // Pad with leading zeros if result is too short (e.g., 100/1000 at scale 5 results in 0...010000)
    std::string paddedFullQuotient = fullQuotient;
    if (paddedFullQuotient.size() < (size_t)scale + 1) {
        paddedFullQuotient = std::string((size_t)scale + 1 - paddedFullQuotient.size(), '0') + paddedFullQuotient;
    }

    std::string quotient = paddedFullQuotient.substr(0, paddedFullQuotient.size() - 1);
    int roundingDigit = paddedFullQuotient.back() - '0';
    
    // 4. Apply Rounding (Note: Sign of result is handled in the operator method)
    bool roundUp = false;
    
    if (mode == RoundingMode::Truncate) {
        // Truncate means always towards zero (do nothing)
    } else if (mode == RoundingMode::Floor || mode == RoundingMode::Ceil) {
        // Simple Floor/Ceil logic for the positive magnitude: round up if there is any remainder.
        if (roundingDigit > 0 || remainder != "0") roundUp = true; 
    } else if (mode == RoundingMode::Bankers) {
        // FIX: isExactHalf is now used correctly.
        bool isExactHalf = remainder == "0"; 
        
        if (roundingDigit > 5) {
            roundUp = true;
        } else if (roundingDigit == 5) {
            if (isExactHalf) {
                 // Round to nearest EVEN digit. Round up if the last digit is ODD.
                int lastDigit = quotient.empty() ? 0 : (quotient.back() - '0');
                roundUp = (lastDigit % 2 != 0); 
            } else {
                // If it's 5 followed by ANY non-zero remainder, round up (Half-Away-From-Zero behavior).
                roundUp = true; 
            }
        }
    } else if (mode == RoundingMode::HalfAwayFromZero) {
        if (roundingDigit >= 5) roundUp = true;
    } else if (mode == RoundingMode::HalfTowardsZero) {
        if (roundingDigit > 5) roundUp = true;
    }

    if (roundUp) quotient = addStrings(quotient, "1");
    
    // After rounding, ensure the result still has 'scale' digits (if the rounding carried over)
    if (quotient.size() > (size_t)scale) {
        // If the raw number of digits increased (e.g., 9999 + 1 = 10000)
        // the magnitude is now correct, and the trimZeros will handle leading zeros.
    }
    
    return trimZeros(quotient);
}

/*
 * ========================
 * Constructors
 * ========================
 */

Amount::Amount(const std::string &strValue, int decimals)
    : decimals(decimals), negative(false), currency("") {
    std::string s = strValue;
    if (!s.empty() && s[0] == '-') { negative = true; s = s.substr(1); }
    size_t dot = s.find('.');
    std::string whole = (dot == std::string::npos) ? s : s.substr(0, dot);
    std::string fraction = (dot == std::string::npos) ? "" : s.substr(dot + 1);
    while ((int)fraction.size() < decimals) fraction += '0';
    if ((int)fraction.size() > decimals) fraction = fraction.substr(0, decimals);
    value = trimZeros(whole + fraction);
    if (value == "0") negative = false;
}

Amount::Amount(const std::string &strValue, const Currency &cur)
    : decimals(cur.decimals), negative(false), currency(cur.symbol) {
    std::string s = strValue;
    if (!s.empty() && s[0] == '-') { negative = true; s = s.substr(1); }
    size_t dot = s.find('.');
    std::string whole = (dot == std::string::npos) ? s : s.substr(0, dot);
    std::string fraction = (dot == std::string::npos) ? "" : s.substr(dot + 1);
    while ((int)fraction.size() < decimals) fraction += '0';
    if ((int)fraction.size() > decimals) fraction = fraction.substr(0, decimals);
    value = trimZeros(whole + fraction);
    if (value == "0") negative = false;
}

// Corrected: Ensure 'value' is set from 'raw'
Amount::Amount(std::string raw, int decimals, bool rawInput, bool neg)
    : value(trimZeros(raw)), decimals(decimals), negative(neg), currency("") {
    (void)rawInput; // suppress unused parameter warning
    if (value == "0") negative = false;
}

Amount::Amount(const Amount &other) = default;
Amount::Amount(Amount &&other) = default;

Amount Amount::fromSmallestUnit(const std::string &integerValue, const Currency &cur, bool neg) {
    Amount a(integerValue, cur.decimals, true, neg);
    a.currency = cur.symbol;
    return a;
}


/*
 * ========================
 * Arithmetic Operators (with Currency Safety - Phase 1)
 * ========================
 */
Amount Amount::operator+(const Amount &other) const {
    if (currency.empty() || other.currency.empty() || currency != other.currency) {
        throw std::runtime_error("Currency mismatch or uninitialized currency in Amount addition.");
    }
    if (decimals != other.decimals)
        throw std::runtime_error("Decimal mismatch in Amount addition");

    std::string resultValue;
    bool resultNegative;

    if (negative == other.negative) {
        resultValue = addStrings(value, other.value);
        resultNegative = negative;
    } else {
        int cmp = compareStrings(value, other.value);
        if (cmp >= 0) {
            resultValue = subStrings(value, other.value);
            resultNegative = negative;
        } else {
            resultValue = subStrings(other.value, value);
            resultNegative = other.negative;
        }
    }
    
    Amount result(resultValue, decimals, true, resultNegative);
    result.currency = currency;
    return result;
}

Amount Amount::operator-(const Amount &other) const {
    if (currency.empty() || other.currency.empty() || currency != other.currency) {
        throw std::runtime_error("Currency mismatch or uninitialized currency in Amount subtraction.");
    }
    Amount negOther = other;
    negOther.negative = !other.negative;
    // Subtraction relies on the currency-safe operator+
    return *this + negOther; 
}

Amount Amount::operator*(const Amount &other) const {
    // Currency check is relaxed for multiplication (e.g., Amount * Rate)
    std::string resultValue = mulStrings(value, other.value);
    int resultDecimals = decimals + other.decimals;
    bool resultNegative = negative != other.negative;
    
    Amount result(resultValue, resultDecimals, true, resultNegative);
    
    // Propagate currency from the first operand if available
    result.currency = currency;
    
    return result;
}

Amount Amount::operator/(const Amount &other) const {
    // Division results in the original currency and decimals
    if (other.value == "0") throw std::runtime_error("Division by zero");
    
    // We default to Bankers Rounding for the operator /
    std::string resultValue = divStrings(value, other.value, decimals, RoundingMode::Bankers);
    bool resultNegative = negative != other.negative;
    
    Amount result(resultValue, decimals, true, resultNegative);
    result.currency = currency; 
    return result;
}

/*
 * ========================
 * Division and Modulo (Phase 2, Item 4)
 * ========================
 */

/**
 * @brief Performs the modulo operation (returns the remainder).
 * The remainder has the same sign as the dividend (*this).
 */
Amount Amount::operator%(const Amount &other) const {
    if (currency.empty() || other.currency.empty() || currency != other.currency) {
        throw std::runtime_error("Currency mismatch or uninitialized currency in Amount modulo.");
    }
    if (decimals != other.decimals)
        throw std::runtime_error("Decimal mismatch in Amount modulo");
    if (other.value == "0") throw std::runtime_error("Modulo by zero");

    // The remainder calculation must be done on the smallest unit (raw value)
    auto [quotient, remainderRaw] = divStringsWithRemainder(value, other.value);
    
    // The remainder has the same decimals, currency, and sign as the dividend (*this)
    Amount remainder(remainderRaw, decimals, true, negative); 
    remainder.currency = currency;
    return remainder;
}

/**
 * @brief Explicit division with a specified rounding mode and remainder.
 */
DivisionResult Amount::divide(const Amount &other, RoundingMode mode) const {
    if (currency.empty() || other.currency.empty() || currency != other.currency) {
        throw std::runtime_error("Currency mismatch or uninitialized currency in Amount division.");
    }
    if (decimals != other.decimals)
        throw std::runtime_error("Decimal mismatch in Amount division");
    if (other.value == "0") throw std::runtime_error("Division by zero");

    // --- 1. Calculate Quotient ---
    
    std::string quotientRaw = divStrings(value, other.value, decimals, mode);
    bool resultNegative = negative != other.negative;

    Amount quotient(quotientRaw, decimals, true, resultNegative);
    quotient.currency = currency;

    // --- 2. Calculate Remainder (uses modulo) ---
    
    Amount remainder = (*this) % other; // Remainder will have the sign of the dividend

    return DivisionResult{quotient, remainder};
}

/*
 * ========================
 * Comparison Operators
 * ========================
 */
bool Amount::operator==(const Amount &other) const { 
    // Simplified comparison logic, assuming currency is already checked externally or handled by the system 
    return negative == other.negative && value == other.value && decimals == other.decimals; 
}
bool Amount::operator!=(const Amount &other) const { return !(*this == other); }
bool Amount::operator<(const Amount &other) const {
    if (negative != other.negative) return negative;
    int cmp = compareStrings(value, other.value);
    return negative ? cmp > 0 : cmp < 0;
}
bool Amount::operator>(const Amount &other) const { return other < *this; }
bool Amount::operator<=(const Amount &other) const { return !(*this > other); }
bool Amount::operator>=(const Amount &other) const { return !(*this < other); }

/*
 * ========================
 * Utility
 * ========================
 */
std::string Amount::toString() const {
    if (value == "0") return "0";
    std::string s = value;
    if (decimals > 0) {
        // Pad with leading zeros if necessary (e.g., 123 satoshi with 8 decimals -> 00000123)
        if ((int)s.size() <= decimals) s = std::string(decimals - s.size() + 1, '0') + s;
        s.insert(s.end() - decimals, '.');
    }
    // Remove trailing zeros (e.g., 1.2000 -> 1.2) - Missing from the code you provided, but needed for clean output
    s.erase(s.find_last_not_of('0') + 1, std::string::npos);
    // Handle the case where the dot is now the last character (e.g., 1.0 -> 1.)
    if (s.back() == '.') s.pop_back();

    if (negative) s = "-" + s;
    return s;
}

/**
 * @brief Converts the internal value (smallest unit) to a string.
 */
std::string Amount::toSmallestUnitString() const {
    if (negative && value != "0") return "-" + value;
    return value;
}