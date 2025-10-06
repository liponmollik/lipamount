#include "currency.h"

/**
 * @brief Returns the singleton map of registered currencies.
 */
std::unordered_map<std::string, Currency> &CurrencyRegistry::map() {
    static std::unordered_map<std::string, Currency> instance;
    return instance;
}

/**
 * @brief Registers a currency into the global registry.
 * Overwrites existing currency with the same symbol.
 */
void CurrencyRegistry::registerCurrency(const Currency &c) {
    map()[c.symbol] = c;
}

/**
 * @brief Retrieves a currency by symbol.
 * @throws std::runtime_error if currency not found.
 */
const Currency &CurrencyRegistry::get(const std::string &symbol) {
    auto &m = map();
    auto it = m.find(symbol);
    if (it == m.end()) throw std::runtime_error("Currency not found: " + symbol);
    return it->second;
}

/**
 * @brief Checks whether a currency exists in the registry.
 */
bool CurrencyRegistry::exists(const std::string &symbol) {
    return map().find(symbol) != map().end();
}