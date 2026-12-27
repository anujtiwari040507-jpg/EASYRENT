#include "core.h"

std::string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return std::string(buf);
}

// --- Exception Implementations ---

EasyRentException::EasyRentException(const std::string& msg, const std::string& code)
    : message(msg), errorCode(code) {}

const char* EasyRentException::what() const noexcept {
    return message.c_str();
}

std::string EasyRentException::getErrorCode() const {
    return errorCode;
}

InvalidPriceException::InvalidPriceException(double price, const std::string& msg)
    : EasyRentException("Invalid Price Error: " + msg + " (Attempted: Rs " + std::to_string(price) + ")", "ERR_INVALID_PRICE"),
      attemptedPrice(price) {}

double InvalidPriceException::getAttemptedPrice() const {
    return attemptedPrice;
}

ItemNotAvailableException::ItemNotAvailableException(const std::string& id, const std::string& msg)
    : EasyRentException("Inventory Error: " + msg + " [Listing ID: " + id + "]", "ERR_ITEM_UNAVAILABLE"),
      listingId(id) {}

std::string ItemNotAvailableException::getListingId() const {
    return listingId;
}

PaymentFailedException::PaymentFailedException(double amount, const std::string& msg)
    : EasyRentException("Payment Failed: " + msg + " for Rs " + std::to_string(amount), "ERR_PAYMENT_FAILED"),
      attemptedAmount(amount) {}

double PaymentFailedException::getAttemptedAmount() const {
    return attemptedAmount;
}

// --- Price Implementation ---

Price::Price() : amount(0.0), currency("Rs") {}

Price::Price(double rawAmount) : currency("Rs") {
    // Validate that monetary amount cannot be negative
    if (rawAmount < 0.0) {
        throw InvalidPriceException(rawAmount, "Price amount cannot be negative.");
    }
    amount = rawAmount;
}

Price::Price(double rawAmount, const std::string& curr) : currency(curr) {
    if (rawAmount < 0.0) {
        throw InvalidPriceException(rawAmount, "Price amount cannot be negative.");
    }
    amount = rawAmount;
}

Price::operator double() const {
    return amount;
}

double Price::getAmount() const {
    return amount;
}

std::string Price::getCurrency() const {
    return currency;
}

bool Price::operator<(const Price& other) const {
    return this->amount < other.amount;
}

bool Price::operator>(const Price& other) const {
    return this->amount > other.amount;
}

bool Price::operator==(const Price& other) const {
    return this->amount == other.amount;
}

Price Price::operator+(const Price& other) const {
    return Price(this->amount + other.amount, currency);
}

Price Price::operator*(int multiplier) const {
    return Price(this->amount * multiplier, currency);
}

std::ostream& operator<<(std::ostream& os, const Price& p) {
    os << p.currency << " " << std::fixed << std::setprecision(2) << p.amount;
    return os;
}

// --- Item Implementation ---

Item::Item() : category("General"), name("Unnamed"), description("No description") {}

Item::Item(const std::string& cat, const std::string& n, const std::string& desc)
    : category(cat), name(n), description(desc) {}

std::string Item::getCategory() const {
    return category;
}

std::string Item::getName() const {
    return name;
}

std::string Item::getDescription() const {
    return description;
}

void Item::setDescription(const std::string& desc) {
    description = desc;
}

bool Item::operator==(const Item& other) const {
    return (name == other.name && category == other.category);
}

std::ostream& operator<<(std::ostream& os, const Item& item) {
    os << "[" << item.category << "] " << item.name << " (" << item.description << ")";
    return os;
}

std::istream& operator>>(std::istream& is, Item& item) {
    std::cout << "Enter Item Category   : ";
    std::getline(is, item.category);
    std::cout << "Enter Item Name       : ";
    std::getline(is, item.name);
    std::cout << "Enter Item Description: ";
    std::getline(is, item.description);
    return is;
}
