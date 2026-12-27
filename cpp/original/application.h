#pragma once

#include "core.h"
#include "users.h"
#include "rentals.h"
#include "payments.h"

#include <vector>
#include <string>
#include <limits>

// --- Application Engine Class ---

class EasyRentApp {
private:
    std::vector<User*> users;
    RentalList<RentalListing> listings;
    RentalList<RentalRequest> requests;
    std::vector<Payment> payments;
    std::vector<PaymentReceipt> receipts;
    std::vector<std::string> disputeLogs;
    User* currentUser;

    // Terminal input helpers with defensive EOF handling
    void pausePrompt();
    int readInt(const std::string& prompt);
    double readDouble(const std::string& prompt);
    std::string readLine(const std::string& prompt);

    void handleRegister();
    bool handleLogin();
    void showRenterMenu(Renter* renter);
    void showOwnerMenu(Owner* owner);
    void showAdminMenu(Administrator* admin);
    void seedInitialData();

public:
    EasyRentApp();
    ~EasyRentApp();

    void run();
};

// --- System Demonstration & Verification Suite ---

namespace OOPDemonstration {
    void demonstrateObjectSlicing();
    void demonstrateVirtualBaseClass();
    void demonstrateTypeConversions();
    void demonstrateOperatorOverloading();
    void demonstratePointersAndDynamicBinding();
    void demonstrateTemplates();
    void demonstrateExceptions();
    void demonstrateMultithreading();
    void demonstrateResourceCleanupRAII();
    void demonstrateDependencyInjectionAndStrategyPattern();
    void demonstrateImmutableClass();

    void runAll();
}
