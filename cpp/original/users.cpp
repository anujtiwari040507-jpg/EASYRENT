#include "users.h"

int User::totalUsers = 0;

// --- User Implementation ---

User::User(const std::string& userId, const std::string& name, const std::string& email,
           const std::string& phone, const std::string& password) {
    this->userId = userId;
    this->name = name;
    this->email = email;
    this->phone = phone;
    this->password = password;
    this->isLoggedIn = false;
    totalUsers++;
}

User::User(const User& other) {
    this->userId = other.userId;
    this->name = other.name;
    this->email = other.email;
    this->phone = other.phone;
    this->password = other.password;
    this->isLoggedIn = other.isLoggedIn;
    totalUsers++;
}

User::~User() {
    totalUsers--;
}

std::string User::getUserId() const {
    return userId;
}

std::string User::getName() const {
    return name;
}

std::string User::getEmail() const {
    return email;
}

std::string User::getPhone() const {
    return phone;
}

bool User::getIsLoggedIn() const {
    return isLoggedIn;
}

bool User::login(const std::string& enteredPassword) {
    if (this->password == enteredPassword) {
        isLoggedIn = true;
        return true;
    }
    return false;
}

void User::logout() {
    isLoggedIn = false;
}

std::string User::getRole() const {
    return "General User";
}

void User::displayProfile() const {
    std::cout << "------------------------------------------\n";
    std::cout << "User ID : " << userId << "\n";
    std::cout << "Name    : " << name << "\n";
    std::cout << "Email   : " << email << "\n";
    std::cout << "Phone   : " << phone << "\n";
    std::cout << "Role    : " << getRole() << "\n";
    std::cout << "Status  : " << (isLoggedIn ? "Logged In" : "Logged Out") << "\n";
    std::cout << "------------------------------------------\n";
}

void User::performAction() const {
    std::cout << name << " is viewing the public EasyRent homepage.\n";
}

int User::getTotalUsers() {
    return totalUsers;
}

// --- Owner Implementation ---

Owner::Owner(const std::string& userId, const std::string& name, const std::string& email,
             const std::string& phone, const std::string& password)
    : User(userId, name, email, phone, password), totalEarnings(0.0), listingsCount(0) {}

std::string Owner::getRole() const {
    return "Owner";
}

void Owner::displayProfile() const {
    User::displayProfile();
    std::cout << "Role Specific: Equipment Owner\n";
    std::cout << "Listings Created : " << listingsCount << "\n";
    std::cout << "Total Earnings   : Rs " << std::fixed << std::setprecision(2) << totalEarnings << "\n";
    std::cout << "------------------------------------------\n";
}

void Owner::performAction() const {
    std::cout << "[Owner Action] " << name << " is updating item inventory and managing rental rates.\n";
}

void Owner::addEarnings(double amount) {
    if (amount > 0.0) {
        totalEarnings += amount;
    }
}

void Owner::incrementListingCount() {
    listingsCount++;
}

double Owner::getTotalEarnings() const {
    return totalEarnings;
}

int Owner::getListingsCount() const {
    return listingsCount;
}

void Owner::createListingSummary(const std::string& itemName, double price) {
    std::cout << "  Quick Listing added: " << itemName
              << " at Rs " << std::fixed << std::setprecision(2) << price << "/day.\n";
    incrementListingCount();
}

void Owner::createListing(const std::string& itemName, const std::string& category, double price, int qty) {
    std::cout << "  Detailed Listing: " << itemName
              << " | Category: " << category
              << " | Rate: Rs " << std::fixed << std::setprecision(2) << price << "/day"
              << " | Stock: " << qty << " unit(s).\n";
    incrementListingCount();
}

// --- Renter Implementation ---

Renter::Renter(const std::string& userId, const std::string& name, const std::string& email,
               const std::string& phone, const std::string& password)
    : User(userId, name, email, phone, password), totalBookingsMade(0), loyaltyPoints(50) {}

std::string Renter::getRole() const {
    return "Renter";
}

void Renter::displayProfile() const {
    User::displayProfile();
    std::cout << "Role Specific: Equipment Renter\n";
    std::cout << "Bookings Completed : " << totalBookingsMade << "\n";
    std::cout << "Loyalty Points     : " << loyaltyPoints << " pts\n";
    std::cout << "------------------------------------------\n";
}

void Renter::performAction() const {
    std::cout << "[Renter Action] " << name << " is browsing rental gear and booking items.\n";
}

void Renter::recordBooking() {
    totalBookingsMade++;
    loyaltyPoints += 15;
}

int Renter::getBookingsCount() const {
    return totalBookingsMade;
}

int Renter::getLoyaltyPoints() const {
    return loyaltyPoints;
}

// --- Administrator Implementation ---

Administrator::Administrator(const std::string& userId, const std::string& name, const std::string& email,
                             const std::string& phone, const std::string& password, const std::string& level)
    : User(userId, name, email, phone, password), adminLevel(level), actionsPerformed(0) {}

std::string Administrator::getRole() const {
    return "Administrator";
}

void Administrator::displayProfile() const {
    User::displayProfile();
    std::cout << "Role Specific: System Administrator\n";
    std::cout << "Clearance Level   : " << adminLevel << "\n";
    std::cout << "Actions Logged    : " << actionsPerformed << "\n";
    std::cout << "------------------------------------------\n";
}

void Administrator::performAction() const {
    std::cout << "[Admin Action] " << name << " is monitoring listings, reviewing logs, and resolving disputes.\n";
}

void Administrator::logAdminAction(const std::string& actionDesc) {
    actionsPerformed++;
    auditLog.push_back("[" + getCurrentTime() + "] " + actionDesc);
}

void Administrator::printAuditLog() const {
    std::cout << "--- Administrator Audit Log for " << name << " ---\n";
    if (auditLog.empty()) {
        std::cout << "No actions recorded yet.\n";
    } else {
        for (const auto& entry : auditLog) {
            std::cout << "  " << entry << "\n";
        }
    }
}

int Administrator::getActionsPerformed() const {
    return actionsPerformed;
}

// --- Diamond Inheritance Implementation ---

BaseAccount::BaseAccount(const std::string& id, int rep)
    : accountId(id), reputationScore(rep) {}

void BaseAccount::showBase() const {
    std::cout << "Base Account ID : " << accountId << " | Reputation: " << reputationScore << "\n";
}

OwnerRole::OwnerRole(const std::string& id, int rep, int listed)
    : BaseAccount(id, rep), itemsListed(listed) {}

void OwnerRole::showOwnerRole() const {
    std::cout << "Owner Role Data : Items Listed = " << itemsListed << "\n";
}

RenterRole::RenterRole(const std::string& id, int rep, int rented)
    : BaseAccount(id, rep), itemsRented(rented) {}

void RenterRole::showRenterRole() const {
    std::cout << "Renter Role Data: Items Rented = " << itemsRented << "\n";
}

DualRoleMember::DualRoleMember(const std::string& id, int rep, int listed, int rented, const std::string& tier)
    : BaseAccount(id, rep),
      OwnerRole(id, rep, listed),
      RenterRole(id, rep, rented),
      membershipTier(tier) {}

void DualRoleMember::showSummary() const {
    std::cout << "==========================================\n";
    std::cout << "DUAL-ROLE POWER USER PROFILE\n";
    std::cout << "Account ID       : " << accountId << " (Single base instance)\n";
    std::cout << "Reputation Score : " << reputationScore << " pts\n";
    std::cout << "Items Listed     : " << itemsListed << "\n";
    std::cout << "Items Rented     : " << itemsRented << "\n";
    std::cout << "Membership Tier  : " << membershipTier << "\n";
    std::cout << "==========================================\n";
}

void DualRoleMember::verifySingleBaseInstance() const {
    const BaseAccount* ptrViaOwner = static_cast<const OwnerRole*>(this);
    const BaseAccount* ptrViaRenter = static_cast<const RenterRole*>(this);

    std::cout << "Pointer to BaseAccount via OwnerRole : " << ptrViaOwner << "\n";
    std::cout << "Pointer to BaseAccount via RenterRole: " << ptrViaRenter << "\n";

    if (ptrViaOwner == ptrViaRenter) {
        std::cout << "-> Both roles resolve to the identical BaseAccount instance in memory.\n";
        std::cout << "-> Virtual inheritance cleanly eliminates diamond ambiguity.\n";
    } else {
        std::cout << "-> Warning: Duplicate instances detected.\n";
    }
}
