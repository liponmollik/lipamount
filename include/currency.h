// ---------- currency.h ----------
#ifndef CURRENCY_H
#define CURRENCY_H
#include <cstddef> // Required for std::size_t, etc.
#include <utility> // Often required for tuples and pairs
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <array>
#include <tuple>
#include <algorithm>


/**
 * @brief Represents a currency with metadata.
 */
struct Currency {
    std::string name; 	 ///< Full name, e.g., "Bitcoin"
    std::string symbol; 	///< Symbol, e.g., "BTC"
    int decimals; 	 	///< Number of decimal places, e.g., 8 for BTC
    std::string smallestUnit; ///< Smallest unit name, e.g., "satoshi"

    Currency() = default;

    Currency(std::string n, std::string s, int d, std::string su)
        : name(std::move(n)), symbol(std::move(s)), decimals(d), smallestUnit(std::move(su)) {}
};


/**
 * @brief Registry to manage currencies. (Phase 1)
 */
class CurrencyRegistry {
public:
    /**
     * @brief Registers a new currency.
     */
    static void registerCurrency(const Currency &c);

    /**
     * @brief Retrieves a currency by symbol.
     */
    static const Currency &get(const std::string &symbol);

    /**
     * @brief Checks whether a currency symbol exists in the registry.
     */
    static bool exists(const std::string &symbol);

private:
    /**
     * @brief Returns the static map storing registered currencies.
     */
    static std::unordered_map<std::string, Currency> &map();
};

#endif // CURRENCY_H