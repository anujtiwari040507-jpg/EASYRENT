#pragma once

#include <iostream>
#include <string>
#include <exception>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <functional>

// Formats the current system timestamp as "YYYY-MM-DD HH:MM:SS"
std::string getCurrentTime();

// --- Domain Exception Hierarchy ---

class EasyRentException : public std::exception {
protected:
    std::string message;
    std::string errorCode;

public:
    EasyRentException(const std::string& msg, const std::string& code = "ERR_EASYRENT_GENERAL");
    virtual const char* what() const noexcept override;
    std::string getErrorCode() const;
};

// Thrown when an owner enters a zero or negative rental price
class InvalidPriceException : public EasyRentException {
private:
    double attemptedPrice;

public:
    InvalidPriceException(double price, const std::string& msg = "Rental price must be strictly positive");
    double getAttemptedPrice() const;
};

// Thrown when an item is unavailable or out of stock
class ItemNotAvailableException : public EasyRentException {
private:
    std::string listingId;

public:
    ItemNotAvailableException(const std::string& id, const std::string& msg = "Item is unavailable or out of stock");
    std::string getListingId() const;
};

// Thrown when a payment gateway declines or fails authorization
class PaymentFailedException : public EasyRentException {
private:
    double attemptedAmount;

public:
    PaymentFailedException(double amount, const std::string& msg = "Payment authorization declined by gateway");
    double getAttemptedAmount() const;
};

// --- Price Value Object ---

class Price {
private:
    double amount;
    std::string currency;

public:
    Price();
    // Basic-to-class conversion constructor (rejects negative amounts)
    Price(double rawAmount);
    Price(double rawAmount, const std::string& curr);

    // Class-to-basic conversion operator
    operator double() const;

    double getAmount() const;
    std::string getCurrency() const;

    bool operator<(const Price& other) const;
    bool operator>(const Price& other) const;
    bool operator==(const Price& other) const;
    Price operator+(const Price& other) const;
    Price operator*(int multiplier) const;

    friend std::ostream& operator<<(std::ostream& os, const Price& p);
};

// Value-based hashing support for Price
namespace std {
    template <>
    struct hash<Price> {
        size_t operator()(const Price& p) const noexcept {
            return hash<double>()(p.getAmount()) ^ (hash<std::string>()(p.getCurrency()) << 1);
        }
    };
}

// --- Item Entity ---

class Item {
private:
    std::string category;
    std::string name;
    std::string description;

public:
    Item();
    Item(const std::string& cat, const std::string& n, const std::string& desc);

    std::string getCategory() const;
    std::string getName() const;
    std::string getDescription() const;

    void setDescription(const std::string& desc);

    bool operator==(const Item& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Item& item);
    friend std::istream& operator>>(std::istream& is, Item& item);
};
