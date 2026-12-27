#pragma once

#include "core.h"
#include <vector>
#include <mutex>
#include <thread>
#include <chrono>

// Represents an audit history log entry composed inside RentalListing
struct StatusLogEntry {
    std::string timestamp;
    std::string detail;

    StatusLogEntry(const std::string& time, const std::string& det);
};

// --- Rental Listing Entity ---

class RentalListing {
private:
    std::string listingId;
    Item item;
    std::string ownerId;
    Price pricePerDay;
    std::string location;
    std::string status; // "Active", "Booked", "Deactivated"
    int availableQuantity;

    // Composition: owned entirely by RentalListing
    std::vector<StatusLogEntry> statusLog;

    // Mutex for thread-safe inventory operations
    mutable std::mutex listingMutex;

    static int totalListingsCreated;

public:
    RentalListing();
    RentalListing(const std::string& id, const Item& itemObj, const std::string& owner,
                  const Price& price, const std::string& loc, int qty = 1);

    // Rule of Three: Custom copy constructor to copy data while default-initializing non-copyable mutex
    RentalListing(const RentalListing& other);

    // Custom copy assignment operator with std::lock to prevent deadlocks
    RentalListing& operator=(const RentalListing& other);

    virtual ~RentalListing() = default;

    // Thread-safe inventory reservation using RAII lock_guard
    bool reserveInventorySync(int qty, const std::string& renterName);

    // Unsafe simulation demonstrating concurrent race conditions when un-synchronized
    bool reserveInventoryUnsafe(int qty, const std::string& renterName);

    // C++11 final specifier prevents derived classes from overriding this method
    virtual std::string getListingAuditKey() const final;

    std::string getListingId() const;
    Item getItem() const;
    std::string getOwnerId() const;
    Price getPricePerDay() const;
    std::string getLocation() const;
    std::string getStatus() const;
    void setStatus(const std::string& s);
    int getAvailableQuantity() const;
    bool isAvailable() const;

    void updatePrice(const Price& newPrice);
    void printAuditTrail() const;
    std::vector<StatusLogEntry> getAuditTrail() const;

    static int getTotalListings();

    bool operator<(const RentalListing& other) const;
    bool operator==(const RentalListing& other) const;

    friend std::ostream& operator<<(std::ostream& os, const RentalListing& l);
};

// --- Rental Booking Request ---

class RentalRequest {
private:
    std::string requestId;
    std::string renterId;
    std::string listingId;
    std::string startDate;
    std::string endDate;
    int rentalDays;
    double dailyRate;
    double totalAmount;
    std::string status; // "Pending", "Approved", "Rejected", "Paid"

public:
    RentalRequest();
    RentalRequest(const std::string& reqId, const std::string& renId, const std::string& listId,
                  const std::string& start, const std::string& end, int days, double rate);

    std::string getRequestId() const;
    std::string getRenterId() const;
    std::string getListingId() const;
    std::string getStartDate() const;
    std::string getEndDate() const;
    int getRentalDays() const;
    double getDailyRate() const;
    double getTotalAmount() const;
    std::string getStatus() const;
    void setStatus(const std::string& s);

    friend std::ostream& operator<<(std::ostream& os, const RentalRequest& r);
};

// --- Generic Template Container: RentalList<T> ---

template <typename T>
class RentalList {
private:
    std::vector<T> items;
    std::string collectionName;

public:
    RentalList(const std::string& name = "Generic Rental List") : collectionName(name) {}

    void add(const T& item) {
        items.push_back(item);
    }

    bool remove(size_t index) {
        if (index < items.size()) {
            items.erase(items.begin() + index);
            return true;
        }
        return false;
    }

    T* getAt(size_t index) {
        if (index < items.size()) {
            return &items[index];
        }
        return nullptr;
    }

    const T* getAt(size_t index) const {
        if (index < items.size()) {
            return &items[index];
        }
        return nullptr;
    }

    size_t size() const {
        return items.size();
    }

    bool empty() const {
        return items.empty();
    }

    void displayAll() const {
        std::cout << "=== Collection: " << collectionName << " (" << items.size() << " items) ===\n";
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << " [" << (i + 1) << "] " << items[i] << "\n";
        }
    }

    const std::vector<T>& getAll() const {
        return items;
    }
};

// Generic search function with predicate / lambda support
template <typename T, typename Predicate>
std::vector<T> searchCollection(const RentalList<T>& list, Predicate pred) {
    std::vector<T> results;
    for (size_t i = 0; i < list.size(); ++i) {
        const T* itemPtr = list.getAt(i);
        if (itemPtr && pred(*itemPtr)) {
            results.push_back(*itemPtr);
        }
    }
    return results;
}

// Concurrency worker thread entry points
void runReportGenerationWorker(const std::vector<std::string>& logs);
void runNotificationWorker(const std::string& email, const std::string& msg);
