#include "rentals.h"
#include <iostream>

int RentalListing::totalListingsCreated = 0;

// --- StatusLogEntry Implementation ---

StatusLogEntry::StatusLogEntry(const std::string& time, const std::string& det)
    : timestamp(time), detail(det) {}

// --- RentalListing Implementation ---

RentalListing::RentalListing()
    : listingId("LST-000"), pricePerDay(0.0), status("Draft"), availableQuantity(0) {}

RentalListing::RentalListing(const std::string& id, const Item& itemObj, const std::string& owner,
                             const Price& price, const std::string& loc, int qty)
    : listingId(id), item(itemObj), ownerId(owner), pricePerDay(price),
      location(loc), status("Active"), availableQuantity(qty > 0 ? qty : 1) {
    if (static_cast<double>(pricePerDay) <= 0.0) {
        throw InvalidPriceException(static_cast<double>(pricePerDay), "Rental price must be strictly positive.");
    }
    statusLog.push_back(StatusLogEntry(getCurrentTime(),
        "Listing created at Rs " + std::to_string(static_cast<double>(pricePerDay)) +
        "/day, Stock=" + std::to_string(availableQuantity) + " in " + location));
    totalListingsCreated++;
}

// Custom copy constructor: copy members while leaving mutex default-initialized
RentalListing::RentalListing(const RentalListing& other)
    : listingId(other.listingId),
      item(other.item),
      ownerId(other.ownerId),
      pricePerDay(other.pricePerDay),
      location(other.location),
      status(other.status),
      availableQuantity(other.availableQuantity),
      statusLog(other.statusLog) {}

// Custom assignment operator: locks both instances concurrently using std::lock to prevent deadlocks
RentalListing& RentalListing::operator=(const RentalListing& other) {
    if (this != &other) {
        std::unique_lock<std::mutex> lhsLock(this->listingMutex, std::defer_lock);
        std::unique_lock<std::mutex> rhsLock(other.listingMutex, std::defer_lock);
        std::lock(lhsLock, rhsLock);

        this->listingId = other.listingId;
        this->item = other.item;
        this->ownerId = other.ownerId;
        this->pricePerDay = other.pricePerDay;
        this->location = other.location;
        this->status = other.status;
        this->availableQuantity = other.availableQuantity;
        this->statusLog = other.statusLog;
    }
    return *this;
}

// Thread-safe inventory reservation: RAII lock_guard synchronizes stock checks and decrements
bool RentalListing::reserveInventorySync(int qty, const std::string& renterName) {
    std::lock_guard<std::mutex> lock(listingMutex);

    std::cout << "  [THREAD LOCK ACQUIRED] " << renterName << " inspecting stock: " << availableQuantity << "\n";

    // Simulate lookup latency to test concurrency
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    if (availableQuantity >= qty && status == "Active") {
        availableQuantity -= qty;
        if (availableQuantity == 0) {
            status = "Booked";
        }
        statusLog.push_back(StatusLogEntry(getCurrentTime(),
            "Reserved " + std::to_string(qty) + " unit(s) by " + renterName +
            ". Remaining stock: " + std::to_string(availableQuantity)));
        std::cout << "  [SUCCESS] " << renterName << " booked " << qty << " unit(s). Remaining stock: " << availableQuantity << "\n";
        return true;
    } else {
        throw ItemNotAvailableException(listingId, "Inventory exhausted for " + item.getName() + " requested by " + renterName);
    }
}

// Unsafe simulation demonstrating concurrent race conditions without mutex locking
bool RentalListing::reserveInventoryUnsafe(int qty, const std::string& renterName) {
    std::cout << "  [NO LOCK] " << renterName << " reading stock: " << availableQuantity << "\n";

    // Intentional delay window exposing the race condition
    std::this_thread::sleep_for(std::chrono::milliseconds(80));

    if (availableQuantity >= qty) {
        availableQuantity -= qty;
        std::cout << "  [RACE CONDITION] " << renterName << " decremented stock! Remaining now: " << availableQuantity << "\n";
        return true;
    }
    return false;
}

std::string RentalListing::getListingAuditKey() const {
    return "AUDIT-" + listingId + "-" + ownerId;
}

std::string RentalListing::getListingId() const {
    return listingId;
}

Item RentalListing::getItem() const {
    return item;
}

std::string RentalListing::getOwnerId() const {
    return ownerId;
}

Price RentalListing::getPricePerDay() const {
    return pricePerDay;
}

std::string RentalListing::getLocation() const {
    return location;
}

std::string RentalListing::getStatus() const {
    return status;
}

void RentalListing::setStatus(const std::string& s) {
    status = s;
}

int RentalListing::getAvailableQuantity() const {
    return availableQuantity;
}

bool RentalListing::isAvailable() const {
    return (status == "Active" && availableQuantity > 0);
}

void RentalListing::updatePrice(const Price& newPrice) {
    pricePerDay = newPrice;
    statusLog.push_back(StatusLogEntry(getCurrentTime(),
        "Price updated to Rs " + std::to_string(static_cast<double>(pricePerDay))));
}

void RentalListing::printAuditTrail() const {
    std::cout << "--- Audit Trail for Listing [" << listingId << "] ---\n";
    for (const auto& log : statusLog) {
        std::cout << "  [" << log.timestamp << "] " << log.detail << "\n";
    }
}

std::vector<StatusLogEntry> RentalListing::getAuditTrail() const {
    return statusLog;
}

int RentalListing::getTotalListings() {
    return totalListingsCreated;
}

bool RentalListing::operator<(const RentalListing& other) const {
    return (this->pricePerDay < other.pricePerDay);
}

bool RentalListing::operator==(const RentalListing& other) const {
    return (this->listingId == other.listingId);
}

std::ostream& operator<<(std::ostream& os, const RentalListing& l) {
    os << "Listing [" << l.listingId << "] " << l.item.getName()
       << " (" << l.item.getCategory() << ") @ " << l.pricePerDay
       << "/day | Avail: " << l.availableQuantity << " unit(s) | Loc: "
       << l.location << " | Status: " << l.status;
    return os;
}

// --- RentalRequest Implementation ---

RentalRequest::RentalRequest()
    : rentalDays(1), dailyRate(0.0), totalAmount(0.0), status("Pending") {}

RentalRequest::RentalRequest(const std::string& reqId, const std::string& renId, const std::string& listId,
                             const std::string& start, const std::string& end, int days, double rate)
    : requestId(reqId), renterId(renId), listingId(listId),
      startDate(start), endDate(end), rentalDays(days),
      dailyRate(rate), totalAmount(days * rate), status("Pending") {}

std::string RentalRequest::getRequestId() const {
    return requestId;
}

std::string RentalRequest::getRenterId() const {
    return renterId;
}

std::string RentalRequest::getListingId() const {
    return listingId;
}

std::string RentalRequest::getStartDate() const {
    return startDate;
}

std::string RentalRequest::getEndDate() const {
    return endDate;
}

int RentalRequest::getRentalDays() const {
    return rentalDays;
}

double RentalRequest::getDailyRate() const {
    return dailyRate;
}

double RentalRequest::getTotalAmount() const {
    return totalAmount;
}

std::string RentalRequest::getStatus() const {
    return status;
}

void RentalRequest::setStatus(const std::string& s) {
    status = s;
}

std::ostream& operator<<(std::ostream& os, const RentalRequest& r) {
    os << "Booking [" << r.requestId << "] Listing: " << r.listingId
       << " | Renter: " << r.renterId << " | " << r.startDate << " to " << r.endDate
       << " (" << r.rentalDays << " days) | Total: Rs " << std::fixed << std::setprecision(2) << r.totalAmount
       << " | Status: " << r.status;
    return os;
}

// --- Asynchronous Concurrency Workers ---

void runReportGenerationWorker(const std::vector<std::string>& logs) {
    std::cout << "  [ReportWorker Thread] Started audit processing in background...\n";
    for (size_t i = 0; i < logs.size(); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
        std::cout << "  [ReportWorker Thread] Processed log " << (i + 1) << "/" << logs.size()
                  << ": " << logs[i] << "\n";
    }
    std::cout << "  [ReportWorker Thread] Audit report compilation completed!\n";
}

void runNotificationWorker(const std::string& email, const std::string& msg) {
    std::cout << "  [NotifyWorker Thread] Preparing SMS/Email notification alert...\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    std::cout << "  [NotifyWorker Thread] [NOTIFICATION SENT] -> To: " << email
              << " | Msg: '" << msg << "'\n";
}
