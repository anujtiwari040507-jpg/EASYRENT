#pragma once

#include "core.h"
#include <vector>

// --- Base Class: User ---

class User {
private:
    std::string userId;
    std::string password;

protected:
    std::string name;
    std::string email;
    std::string phone;
    bool isLoggedIn;

    // Platform-wide user counter shared across all instances
    static int totalUsers;

public:
    User(const std::string& userId, const std::string& name, const std::string& email,
         const std::string& phone, const std::string& password);

    // Copy constructor used in object slicing demonstration
    User(const User& other);

    // Virtual destructor guarantees safe polymorphic deletion
    virtual ~User();

    std::string getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getPhone() const;
    bool getIsLoggedIn() const;

    bool login(const std::string& enteredPassword);
    void logout();

    virtual std::string getRole() const;
    virtual void displayProfile() const;
    virtual void performAction() const;

    static int getTotalUsers();
};

// --- Derived Class: Owner ---

class Owner : public User {
private:
    double totalEarnings;
    int listingsCount;

public:
    Owner(const std::string& userId, const std::string& name, const std::string& email,
          const std::string& phone, const std::string& password);

    virtual std::string getRole() const override;
    virtual void displayProfile() const override;
    virtual void performAction() const override;

    void addEarnings(double amount);
    void incrementListingCount();
    double getTotalEarnings() const;
    int getListingsCount() const;

    // Method overloading for listing creation
    void createListingSummary(const std::string& itemName, double price);
    void createListing(const std::string& itemName, const std::string& category, double price, int qty);
};

// --- Derived Class: Renter ---

class Renter : public User {
private:
    int totalBookingsMade;
    int loyaltyPoints;

public:
    Renter(const std::string& userId, const std::string& name, const std::string& email,
           const std::string& phone, const std::string& password);

    virtual std::string getRole() const override;
    virtual void displayProfile() const override;
    virtual void performAction() const override;

    void recordBooking();
    int getBookingsCount() const;
    int getLoyaltyPoints() const;
};

// --- Derived Class: Administrator ---

class Administrator : public User {
private:
    std::string adminLevel;
    int actionsPerformed;
    std::vector<std::string> auditLog;

public:
    Administrator(const std::string& userId, const std::string& name, const std::string& email,
                  const std::string& phone, const std::string& password, const std::string& level = "Senior");

    virtual std::string getRole() const override;
    virtual void displayProfile() const override;
    virtual void performAction() const override;

    void logAdminAction(const std::string& actionDesc);
    void printAuditLog() const;
    int getActionsPerformed() const;
};

// --- Virtual Base Class & Diamond Inheritance ---

class BaseAccount {
protected:
    std::string accountId;
    int reputationScore;

public:
    BaseAccount(const std::string& id = "ACC-000", int rep = 100);
    virtual ~BaseAccount() = default;
    virtual void showBase() const;
};

// Virtual inheritance ensures a single shared BaseAccount instance
class OwnerRole : virtual public BaseAccount {
protected:
    int itemsListed;

public:
    OwnerRole(const std::string& id, int rep, int listed);
    void showOwnerRole() const;
};

class RenterRole : virtual public BaseAccount {
protected:
    int itemsRented;

public:
    RenterRole(const std::string& id, int rep, int rented);
    void showRenterRole() const;
};

// Dual-role user combining owner and renter capabilities without diamond duplication
class DualRoleMember : public OwnerRole, public RenterRole {
private:
    std::string membershipTier;

public:
    DualRoleMember(const std::string& id, int rep, int listed, int rented, const std::string& tier);
    void showSummary() const;
    void verifySingleBaseInstance() const;
};
