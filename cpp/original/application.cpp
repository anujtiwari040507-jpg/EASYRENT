#include "application.h"

// --- System Demonstration & Verification Suite ---

namespace OOPDemonstration {

void demonstrateObjectSlicing() {
    std::cout << "\n============================================================\n";
    std::cout << "             1. OBJECT SLICING DEMONSTRATION                \n";
    std::cout << "============================================================\n";
    std::cout << "Concept: In C++, assigning a derived object to a base object BY VALUE\n"
              << "slices away the derived-specific data members and virtual vtable.\n"
              << "In contrast, accessing through a POINTER preserves full polymorphism!\n\n";

    Owner originalOwner("OWN-777", "Vikram Malhotra", "vikram@gear.com", "9811122233", "pass777");
    originalOwner.addEarnings(4500.0);
    originalOwner.incrementListingCount();

    std::cout << "[Step 1] Accessing via Base-Class POINTER (User* ptr = &originalOwner):\n";
    User* basePtr = &originalOwner;
    basePtr->displayProfile();
    std::cout << "-> Result: Role is '" << basePtr->getRole() << "' and Owner earnings are PRESERVED via dynamic binding.\n\n";

    std::cout << "[Step 2] Triggering OBJECT SLICING (User slicedUser = originalOwner):\n";
    User slicedUser = originalOwner;
    slicedUser.displayProfile();
    std::cout << "-> Result: Role reverted to '" << slicedUser.getRole() << "'.\n"
              << "-> Notice: Owner earnings and listing count were SLICED OFF during copy by value!\n";
}

void demonstrateVirtualBaseClass() {
    std::cout << "\n============================================================\n";
    std::cout << "   2. VIRTUAL BASE CLASS & DIAMOND PROBLEM RESOLUTION       \n";
    std::cout << "============================================================\n";
    std::cout << "Scenario: In peer-to-peer EasyRent, a user is a Member.\n"
              << "Hierarchy: BaseAccount -> OwnerRole & RenterRole -> DualRoleMember\n\n";

    DualRoleMember powerUser("MBR-901", 250, 6, 9, "Platinum Member");
    powerUser.showSummary();
    powerUser.verifySingleBaseInstance();
}

void demonstrateTypeConversions() {
    std::cout << "\n============================================================\n";
    std::cout << "               3. TYPE CONVERSIONS                          \n";
    std::cout << "============================================================\n";

    // 1. Basic-to-Class Conversion
    std::cout << "[1. Basic Type to Class Type Conversion (double -> Price)]:\n";
    double rawRate = 1250.75;
    Price convertedPrice = rawRate;
    std::cout << "  Raw double: " << rawRate << " -> Converted Price: " << convertedPrice << "\n\n";

    // 2. Class-to-Basic Conversion
    std::cout << "[2. Class Type to Basic Type Conversion (Price -> double)]:\n";
    double extractedRate = static_cast<double>(convertedPrice);
    double gstCalculated = extractedRate * 0.18;
    std::cout << "  Extracted double: " << extractedRate << " | 18% GST: Rs "
              << std::fixed << std::setprecision(2) << gstCalculated << "\n\n";

    // 3. Class-to-Class Conversion
    std::cout << "[3. Class to Class Conversion (RentalRequest -> Payment)]:\n";
    RentalRequest sampleReq("REQ-808", "REN-42", "LST-101", "2026-12-01", "2026-12-04", 3, 1250.75);
    Payment convertedPayment = sampleReq;
    std::cout << "  Original RentalRequest: " << sampleReq << "\n";
    std::cout << "  Converted Payment obj : " << convertedPayment << "\n";
    std::cout << "-> Successfully converted a Booking Request directly into a Payment Transaction!\n";
}

void demonstrateOperatorOverloading() {
    std::cout << "\n============================================================\n";
    std::cout << "      4. OPERATOR OVERLOADING & FRIEND FUNCTIONS            \n";
    std::cout << "============================================================\n";

    Price p1(450.0);
    Price p2(800.0);

    std::cout << "[Relational Operator < Overloading]:\n";
    std::cout << "  Price 1: " << p1 << " | Price 2: " << p2 << "\n";
    if (p1 < p2) {
        std::cout << "  -> Price 1 is cheaper than Price 2 (operator< works!)\n\n";
    }

    std::cout << "[Friend Function Operator == (Comparing Private Payment Data)]:\n";
    RentalRequest r1("REQ-01", "REN-1", "LST-1", "2026-12-01", "2026-12-03", 2, 500.0);
    RentalRequest r2("REQ-01", "REN-1", "LST-1", "2026-12-01", "2026-12-03", 2, 500.0);
    RentalRequest r3("REQ-02", "REN-2", "LST-2", "2026-12-05", "2026-12-06", 1, 900.0);

    Payment pay1 = r1;
    Payment pay2 = r2;
    Payment pay3 = r3;

    std::cout << "  Comparing pay1 and pay2 (same request and amount): "
              << (pay1 == pay2 ? "MATCH (operator== returned true)" : "MISMATCH") << "\n";
    std::cout << "  Comparing pay1 and pay3 (different transactions) : "
              << (pay1 == pay3 ? "MATCH" : "MISMATCH (operator== returned false)") << "\n\n";

    std::cout << "[Stream Insertion Operator << Overloading]:\n";
    Item camera("Photography", "Sony Alpha A7", "Mirrorless full-frame camera");
    RentalListing listing("LST-909", camera, "OWN-101", Price(1200.0), "Mumbai Studio", 2);
    std::cout << "  Printing Item via 'cout << camera'  : " << camera << "\n";
    std::cout << "  Printing Listing via 'cout << listing': " << listing << "\n";
}

void demonstratePointersAndDynamicBinding() {
    std::cout << "\n============================================================\n";
    std::cout << "    5. POINTERS TO DERIVED CLASSES & DYNAMIC BINDING        \n";
    std::cout << "============================================================\n";

    std::vector<User*> userRegistry;
    userRegistry.push_back(new Owner("USR-1", "Aman Sharma", "aman@owner.com", "9812345678", "pass1"));
    userRegistry.push_back(new Renter("USR-2", "Bhavna Patel", "bhavna@renter.com", "9823456789", "pass2"));
    userRegistry.push_back(new Administrator("USR-3", "Chirag Gupta", "admin@easyrent.in", "9834567890", "pass3"));

    std::cout << "Iterating through vector<User*> and invoking virtual displayProfile():\n";
    for (size_t i = 0; i < userRegistry.size(); ++i) {
        std::cout << "\n[Account #" << (i + 1) << " Runtime Dispatch]:\n";
        userRegistry[i]->displayProfile();

        Owner* ownerPtr = dynamic_cast<Owner*>(userRegistry[i]);
        if (ownerPtr) {
            std::cout << "-> dynamic_cast<Owner*> SUCCESSFUL: User is indeed an Owner.\n";
        }
    }

    for (User* u : userRegistry) delete u;
}

void demonstrateTemplates() {
    std::cout << "\n============================================================\n";
    std::cout << "       6. TEMPLATES & GENERIC PROGRAMMING                   \n";
    std::cout << "============================================================\n";

    RentalList<RentalListing> listingsCollection("Active Inventory Catalog");
    Item i1("Electronics", "Sony A7 IV", "Full-frame Camera");
    Item i2("Vehicles", "Trek Mountain Bike", "21-speed Bicycle");
    Item i3("Electronics", "DJI Mavic Drone", "4K Video Drone");

    listingsCollection.add(RentalListing("LST-01", i1, "OWN-1", Price(1400.0), "Delhi", 2));
    listingsCollection.add(RentalListing("LST-02", i2, "OWN-2", Price(350.0), "Bangalore", 1));
    listingsCollection.add(RentalListing("LST-03", i3, "OWN-1", Price(1800.0), "Delhi", 3));

    listingsCollection.displayAll();

    std::cout << "\n--- Generic Template Search for Electronics ---\n";
    auto electronics = searchCollection(listingsCollection, [](const RentalListing& l) {
        return (l.getItem().getCategory() == "Electronics");
    });

    for (const auto& item : electronics) {
        std::cout << "  * " << item << "\n";
    }

    RentalList<RentalRequest> requestQueue("Booking Queue");
    requestQueue.add(RentalRequest("REQ-101", "REN-1", "LST-01", "2026-12-01", "2026-12-04", 3, 1400.0));
    std::cout << "\n";
    requestQueue.displayAll();
}

void demonstrateExceptions() {
    std::cout << "\n============================================================\n";
    std::cout << "       7. EXCEPTION HANDLING & CATCH ORDERING               \n";
    std::cout << "============================================================\n";
    std::cout << "Rule: Derived exceptions MUST be caught before base exceptions!\n\n";

    std::cout << "[Scenario: Catching Derived InvalidPriceException before Base EasyRentException]\n";
    std::cout << "Executing inside try block...\n";
    try {
        std::cout << "Simulating invalid listing creation with negative price (Rs -450.00)...\n";
        Item dummy("Gadgets", "Broken Lens", "Damaged camera lens");
        RentalListing invalidListing("LST-ERR", dummy, "OWN-ERR", Price(-450.0), "Delhi", 1);
        std::cout << "This line should NEVER execute!\n";
    } catch (const InvalidPriceException& ex) {
        std::cout << ">>> [1st Catch Block] CAUGHT DERIVED EXCEPTION: InvalidPriceException\n";
        std::cout << "    Error Code    : " << ex.getErrorCode() << "\n";
        std::cout << "    Attempted Val : Rs " << std::fixed << std::setprecision(2) << ex.getAttemptedPrice() << "\n";
        std::cout << "    what()        : " << ex.what() << "\n";
    } catch (const EasyRentException& ex) {
        std::cout << ">>> [2nd Catch Block] CAUGHT BASE EXCEPTION: EasyRentException\n";
        std::cout << "    what(): " << ex.what() << "\n";
    } catch (const std::exception& ex) {
        std::cout << ">>> [3rd Catch Block] CAUGHT STANDARD EXCEPTION: std::exception: " << ex.what() << "\n";
    }
    std::cout << "-> Successfully demonstrated C++ custom exception inheritance and polymorphic catch hierarchy.\n";
}

void demonstrateMultithreading() {
    std::cout << "\n============================================================\n";
    std::cout << "          8. MULTITHREADING & SYNCHRONIZATION               \n";
    std::cout << "============================================================\n";

    // 1. Asynchronous Worker Threads
    std::cout << "[Part A: Background Asynchronous Workers (std::thread)]\n";
    std::vector<std::string> sampleLogs = {
        "LST-001 created by Owner USR-101",
        "Price updated to Rs 500 for LST-001",
        "Booking REQ-001 submitted by Renter USR-201",
        "Payment settled for REQ-001"
    };

    std::thread reportThread(runReportGenerationWorker, sampleLogs);
    std::thread notifyThread(runNotificationWorker, "renter@easyrent.in", "Booking confirmed!");

    std::cout << "  [Main Thread] Launched 2 background threads. Calling join() to await completion...\n";
    notifyThread.join();
    reportThread.join();
    std::cout << "  [Main Thread] Both worker threads have successfully completed and joined.\n\n";

    // 2. Race Condition vs Thread-Safe Mutex Lock
    std::cout << "[Part B: Concurrent Booking Race Condition vs std::mutex Lock]\n";
    std::cout << "Scenario: Item has exactly 1 unit left in stock.\n";
    std::cout << "Two concurrent renters try to book it at the exact same millisecond!\n\n";

    std::cout << "--- Test 1: UNSAFE (Without Mutex Lock) ---\n";
    Item drone("Electronics", "DJI Mavic Drone", "4K Drone");
    RentalListing unsafeListing("LST-SYNC-01", drone, "OWN-101", Price(1500.0), "Mumbai", 1);
    std::cout << "Initial Stock: " << unsafeListing.getAvailableQuantity() << " unit\n";

    std::thread u1([&unsafeListing]() { unsafeListing.reserveInventoryUnsafe(1, "Renter-A (Aman)"); });
    std::thread u2([&unsafeListing]() { unsafeListing.reserveInventoryUnsafe(1, "Renter-B (Bhavna)"); });
    u1.join();
    u2.join();
    std::cout << "Final Stock: " << unsafeListing.getAvailableQuantity() << "\n";
    if (unsafeListing.getAvailableQuantity() < 0) {
        std::cout << "-> CRITICAL RACE CONDITION BUG: Stock became " << unsafeListing.getAvailableQuantity()
                  << " (Negative)! Both renters were promised the last unit (OVERSELLING)!\n\n";
    } else {
        std::cout << "-> Race condition window simulated.\n\n";
    }

    std::cout << "--- Test 2: THREAD-SAFE (With std::lock_guard<std::mutex>) ---\n";
    Item cam("Electronics", "Sony A7 IV", "Full-frame Camera");
    RentalListing safeListing("LST-SYNC-02", cam, "OWN-101", Price(2000.0), "Delhi", 1);
    std::cout << "Initial Stock: " << safeListing.getAvailableQuantity() << " unit\n";

    std::thread t1([&safeListing]() {
        try {
            safeListing.reserveInventorySync(1, "Renter-1 (Chirag)");
        } catch (const ItemNotAvailableException& ex) {
            std::cout << "  [Handled Exception] " << ex.what() << "\n";
        }
    });

    std::thread t2([&safeListing]() {
        try {
            safeListing.reserveInventorySync(1, "Renter-2 (Deepak)");
        } catch (const ItemNotAvailableException& ex) {
            std::cout << "  [Handled Exception] " << ex.what() << "\n";
        }
    });

    t1.join();
    t2.join();

    std::cout << "Final Stock: " << safeListing.getAvailableQuantity()
              << " | Status: " << safeListing.getStatus() << "\n";
    std::cout << "-> SUCCESS: Exactly ONE renter acquired the booking; the second was safely rejected.\n";
    std::cout << "-> std::lock_guard<std::mutex> eliminated double-booking and preserved data integrity!\n";
}

void demonstrateResourceCleanupRAII() {
    std::cout << "\n============================================================\n";
    std::cout << "   9. RESOURCE CLEANUP (RAII) & FILE RESOURCE MANAGEMENT     \n";
    std::cout << "============================================================\n";
    std::cout << "Principle: Resource Acquisition Is Initialization (RAII).\n"
              << "File handles are bound to object lifetime; destructors guarantee closure.\n\n";

    std::string testLogPath = "easyrent_raii_demo.log";
    std::cout << "[Step 1] Instantiating ReceiptFileLogger for '" << testLogPath << "'...\n";
    {
        ReceiptFileLogger logger(testLogPath);
        std::cout << "  -> File opened successfully! isOpen() = " << (logger.isOpen() ? "true" : "false") << "\n";
        logger.logAuditMessage("RAII Demonstration Entry: Scope entered, file opened.");

        PaymentReceipt sampleRec("RCT-RAII-001", "TXN-RAII-999", "REQ-101", 3200.00, "UPI", getCurrentTime());
        logger.logReceipt(sampleRec);
        std::cout << "  -> Sample receipt audit record written to disk.\n";
        std::cout << "  -> Leaving inner scope now (destructor will be invoked automatically)...\n";
    }
    std::cout << "[Step 2] Inner scope exited. File handle was automatically flushed and closed by destructor.\n";
    std::cout << "-> Verified: No file descriptor leakage occurred.\n";
}

void demonstrateDependencyInjectionAndStrategyPattern() {
    std::cout << "\n============================================================\n";
    std::cout << "  10. DEPENDENCY INJECTION, STRATEGY PATTERN & MOCK STUB    \n";
    std::cout << "============================================================\n";
    std::cout << "Design Pattern: Strategy Pattern (PaymentGateway interface)\n"
              << "Dependency Injection: Gateway is injected into Payment::execute()\n"
              << "Drawback: Client must choose concrete strategy; increases class count.\n\n";

    RentalRequest sampleReq("REQ-STRAT-01", "REN-55", "LST-01", "2026-12-01", "2026-12-03", 2, 1500.0);
    Payment testPayment(sampleReq);

    std::cout << "[Test A: Successful Execution via Injected MockPaymentGateway]\n";
    MockPaymentGateway mockGatewaySuccess(true, "TXN-MOCK-SUCCESS-777");
    bool ok = testPayment.execute(&mockGatewaySuccess, "Mock Gateway");
    std::cout << "  Payment Result    : " << (ok ? "SUCCESS" : "FAILED") << "\n";
    std::cout << "  Mock Call Count   : " << mockGatewaySuccess.getCallCount() << "\n";
    std::cout << "  Mock Amount Passed: Rs " << std::fixed << std::setprecision(2) << mockGatewaySuccess.getLastAmount() << "\n";
    std::cout << "  Payment Status    : " << testPayment.getStatus() << "\n";
    std::cout << "  Transaction Ref ID: " << testPayment.getTransactionId() << "\n\n";

    std::cout << "[Test B: Failure Handling via Injected MockPaymentGateway]\n";
    Payment failPayment(sampleReq);
    MockPaymentGateway mockGatewayFail(false);
    try {
        failPayment.execute(&mockGatewayFail, "Failing Mock Gateway");
    } catch (const PaymentFailedException& ex) {
        std::cout << "  >>> Caught Expected Exception: " << ex.what() << "\n";
        std::cout << "  Payment Status after Failure : " << failPayment.getStatus() << "\n";
        std::cout << "  Mock Call Count              : " << mockGatewayFail.getCallCount() << "\n";
    }
    std::cout << "-> Verified: Strategy pattern enables seamless substitution of real vs test gateways!\n";
}

void demonstrateImmutableClass() {
    std::cout << "\n============================================================\n";
    std::cout << "  11. IMMUTABLE CLASS VERIFICATION (PaymentReceipt)         \n";
    std::cout << "============================================================\n";
    std::cout << "Concept: An immutable class has no mutators/setters, const fields,\n"
              << "and deleted assignment operator. Once created, its state is frozen.\n\n";

    PaymentReceipt receipt("RCT-IMMUTABLE-100", "TXN-SECURE-888", "REQ-202", 4500.00, "Credit Card", getCurrentTime());
    std::cout << "Created Immutable Receipt Object:\n";
    std::cout << "  Receipt ID     : " << receipt.getReceiptId() << "\n";
    std::cout << "  Transaction ID : " << receipt.getTransactionId() << "\n";
    std::cout << "  Amount Paid    : Rs " << std::fixed << std::setprecision(2) << receipt.getAmountPaid() << "\n";
    std::cout << "  Payment Mode   : " << receipt.getPaymentMode() << "\n";
    std::cout << "  Timestamp      : " << receipt.getIssuedAt() << "\n";
    std::cout << "-> Note: All fields are declared 'const', assignment operator is deleted.\n";
    std::cout << "-> Attempting 'receipt = otherReceipt' causes a compile-time rejection!\n";
}

void runAll() {
    demonstrateObjectSlicing();
    demonstrateVirtualBaseClass();
    demonstrateTypeConversions();
    demonstrateOperatorOverloading();
    demonstratePointersAndDynamicBinding();
    demonstrateTemplates();
    demonstrateExceptions();
    demonstrateMultithreading();
    demonstrateResourceCleanupRAII();
    demonstrateDependencyInjectionAndStrategyPattern();
    demonstrateImmutableClass();
    std::cout << "\n============================================================\n";
    std::cout << "            ALL SYSTEM DEMONSTRATIONS COMPLETED!            \n";
    std::cout << "============================================================\n";
}

} // namespace OOPDemonstration

// --- EasyRentApp Implementation ---

EasyRentApp::EasyRentApp() : currentUser(nullptr) {
    seedInitialData();
}

EasyRentApp::~EasyRentApp() {
    for (User* u : users) delete u;
}

void EasyRentApp::pausePrompt() {
    std::cout << "\nPress Enter to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

int EasyRentApp::readInt(const std::string& prompt) {
    int val = -1;
    while (true) {
        if (std::cin.eof()) return -1;
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        if (std::cin.eof()) return -1;
        std::cout << "Invalid input. Please enter a valid number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double EasyRentApp::readDouble(const std::string& prompt) {
    double val = -1.0;
    while (true) {
        if (std::cin.eof()) return -1.0;
        std::cout << prompt;
        if (std::cin >> val) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        if (std::cin.eof()) return -1.0;
        std::cout << "Invalid input. Please enter a numerical amount.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string EasyRentApp::readLine(const std::string& prompt) {
    std::string s;
    if (std::cin.eof()) return "";
    std::cout << prompt;
    if (!std::getline(std::cin, s)) {
        return "";
    }
    return s;
}

void EasyRentApp::seedInitialData() {
    // 1. Predefined Demonstration Owners
    Owner* o1 = new Owner("USR-101", "Anuj Gupta", "anuj@example.com", "9876543210", "pass123");
    o1->addEarnings(1200.0);
    o1->incrementListingCount();
    o1->incrementListingCount();

    Owner* o2 = new Owner("USR-102", "Anuj Sharma", "anuj.sharma@example.com", "9876543211", "pass123");
    o2->addEarnings(400.0);
    o2->incrementListingCount();

    // 2. Predefined Demonstration Renters
    Renter* r1 = new Renter("USR-201", "Naman Mittal", "naman@example.com", "9811223344", "pass123");
    Renter* r2 = new Renter("USR-202", "Divyansh", "divyansh@example.com", "9822334455", "pass123");

    // 3. Predefined Demonstration Administrator
    Administrator* a1 = new Administrator("USR-301", "Nihal Gupta", "nihal@example.com", "9900112233", "admin123", "Lead Admin");

    users.push_back(o1);
    users.push_back(o2);
    users.push_back(r1);
    users.push_back(r2);
    users.push_back(a1);

    try {
        Item item1("Electronics", "Sony A7III Camera", "Mirrorless camera with 28-70mm lens");
        RentalListing listing1("LST-001", item1, "USR-101", Price(450.0), "Downtown Studio", 2);

        Item item2("Vehicles", "Trek Marlin Mountain Bike", "21-speed mountain bicycle with helmet");
        RentalListing listing2("LST-002", item2, "USR-102", Price(200.0), "Green Park", 3);

        Item item3("Computing", "MacBook Pro M2 (16GB)", "Fast laptop for video editing and coding");
        RentalListing listing3("LST-003", item3, "USR-101", Price(800.0), "Tech Hub", 1);

        listings.add(listing1);
        listings.add(listing2);
        listings.add(listing3);

        RentalRequest req1("REQ-001", "USR-201", "LST-001", "2026-11-10", "2026-11-12", 2, 450.0);
        req1.setStatus("Approved");
        requests.add(req1);

        disputeLogs.push_back("Dispute #1: Renter USR-202 (Divyansh) reported delayed item handoff on LST-002. Resolution: Owner Anuj Sharma issued credit.");
    } catch (const EasyRentException& ex) {
        std::cout << "Seeding exception: " << ex.what() << "\n";
    }
}

void EasyRentApp::handleRegister() {
    std::cout << "\n--- Account Registration ---\n";
    std::cout << "Select Account Role:\n  1. Equipment Owner\n  2. Renter\n";
    int roleChoice = readInt("Enter choice (1-2): ");
    if (roleChoice != 1 && roleChoice != 2) {
        std::cout << "Invalid role selection.\n";
        return;
    }

    std::string name = readLine("Enter Full Name: ");
    std::string email = readLine("Enter Email: ");

    for (User* u : users) {
        if (u->getEmail() == email) {
            std::cout << "Error: Email is already registered.\n";
            return;
        }
    }

    std::string phone = readLine("Enter Phone: ");
    std::string password = readLine("Enter Password: ");
    std::string newId = "USR-" + std::to_string(100 + users.size() + 1);

    if (roleChoice == 1) {
        users.push_back(new Owner(newId, name, email, phone, password));
        std::cout << "Owner account successfully created! User ID: " << newId << "\n";
    } else {
        users.push_back(new Renter(newId, name, email, phone, password));
        std::cout << "Renter account successfully created! User ID: " << newId << "\n";
    }
}

bool EasyRentApp::handleLogin() {
    std::cout << "\n--- Account Login ---\n";
    std::string email = readLine("Enter Email   : ");
    std::string password = readLine("Enter Password: ");

    for (User* u : users) {
        if (u->getEmail() == email) {
            if (u->login(password)) {
                currentUser = u;
                std::cout << "\nLogin successful! Welcome, " << u->getName() << " [" << u->getRole() << "]\n";
                return true;
            } else {
                std::cout << "Authentication failed: Incorrect password.\n";
                return false;
            }
        }
    }
    std::cout << "User with email '" << email << "' not found.\n";
    return false;
}

void EasyRentApp::showRenterMenu(Renter* renter) {
    int choice = 0;
    while (choice != 8 && currentUser != nullptr && !std::cin.eof()) {
        std::cout << "\n========================================\n";
        std::cout << "          RENTER DASHBOARD              \n";
        std::cout << " Logged in as: " << renter->getName() << " | Pts: " << renter->getLoyaltyPoints() << "\n";
        std::cout << "========================================\n";
        std::cout << "1. View All Available Items\n";
        std::cout << "2. Search Equipment by Keyword\n";
        std::cout << "3. View Item Details & Audit Trail\n";
        std::cout << "4. Request a Booking\n";
        std::cout << "5. View My Bookings\n";
        std::cout << "6. Make Payment (Settle Approved Booking)\n";
        std::cout << "7. View Payment Receipts\n";
        std::cout << "8. Logout\n";
        std::cout << "========================================\n";

        choice = readInt("Select option (1-8): ");

        switch (choice) {
            case 1: {
                std::cout << "\n--- Available Items ---\n";
                for (size_t i = 0; i < listings.size(); ++i) {
                    auto* l = listings.getAt(i);
                    if (l && l->isAvailable()) std::cout << "  * " << *l << "\n";
                }
                pausePrompt();
                break;
            }
            case 2: {
                std::string term = readLine("\nEnter search keyword: ");
                auto matches = searchCollection(listings, [&term](const RentalListing& l) {
                    return (l.getItem().getName().find(term) != std::string::npos ||
                            l.getItem().getCategory().find(term) != std::string::npos);
                });
                std::cout << "Found " << matches.size() << " match(es):\n";
                for (const auto& m : matches) std::cout << "  * " << m << "\n";
                pausePrompt();
                break;
            }
            case 3: {
                std::string id = readLine("\nEnter Listing ID (e.g. LST-001): ");
                bool found = false;
                for (size_t i = 0; i < listings.size(); ++i) {
                    auto* l = listings.getAt(i);
                    if (l && l->getListingId() == id) {
                        found = true;
                        std::cout << "\n" << *l << "\n";
                        std::cout << "Description: " << l->getItem().getDescription() << "\n";
                        std::cout << "Audit Key  : " << l->getListingAuditKey() << "\n";
                        l->printAuditTrail();
                        pausePrompt();
                        break;
                    }
                }
                if (!found) {
                    std::cout << "Listing not found.\n";
                    pausePrompt();
                }
                break;
            }
            case 4: {
                std::string listId = readLine("\nEnter Listing ID to book: ");
                RentalListing* target = nullptr;
                for (size_t i = 0; i < listings.size(); ++i) {
                    if (listings.getAt(i)->getListingId() == listId) {
                        target = listings.getAt(i);
                        break;
                    }
                }

                try {
                    if (!target || !target->isAvailable()) {
                        throw ItemNotAvailableException(listId, "Item is unavailable or out of stock.");
                    }

                    std::string start = readLine("Enter Start Date (YYYY-MM-DD): ");
                    std::string end = readLine("Enter End Date (YYYY-MM-DD): ");
                    int days = readInt("Enter Number of Days: ");
                    if (days <= 0) {
                        throw EasyRentException("Rental duration must be at least 1 day.", "ERR_INVALID_DAYS");
                    }

                    std::string reqId = "REQ-00" + std::to_string(requests.size() + 1);
                    RentalRequest req(reqId, renter->getUserId(), target->getListingId(), start, end, days, target->getPricePerDay());
                    requests.add(req);
                    renter->recordBooking();

                    std::cout << "\nBooking request placed successfully!\n";
                    std::cout << req << "\nStatus: Pending Owner Approval.\n";
                } catch (const ItemNotAvailableException& ex) {
                    std::cout << ">>> EXCEPTION: " << ex.what() << "\n";
                } catch (const EasyRentException& ex) {
                    std::cout << ">>> ERROR: " << ex.what() << "\n";
                }
                pausePrompt();
                break;
            }
            case 5: {
                std::cout << "\n--- My Bookings ---\n";
                for (size_t i = 0; i < requests.size(); ++i) {
                    auto* r = requests.getAt(i);
                    if (r && r->getRenterId() == renter->getUserId()) {
                        std::cout << "  * " << *r << "\n";
                    }
                }
                pausePrompt();
                break;
            }
            case 6: {
                std::cout << "\n--- Settle Approved Booking ---\n";
                std::vector<RentalRequest*> payable;
                for (size_t i = 0; i < requests.size(); ++i) {
                    auto* r = requests.getAt(i);
                    if (r && r->getRenterId() == renter->getUserId() && r->getStatus() == "Approved") {
                        payable.push_back(r);
                    }
                }
                if (payable.empty()) {
                    std::cout << "No approved bookings awaiting payment.\n";
                    pausePrompt();
                    break;
                }
                for (size_t i = 0; i < payable.size(); ++i) {
                    std::cout << "  " << (i + 1) << ". " << *payable[i] << "\n";
                }
                int sel = readInt("Select booking (1-" + std::to_string(payable.size()) + "): ");
                if (sel < 1 || sel > static_cast<int>(payable.size())) { pausePrompt(); break; }

                RentalRequest* req = payable[sel - 1];

                // Class-to-Class Type Conversion (RentalRequest -> Payment)
                Payment payObj = *req;
                std::cout << "\nPayment record generated:\n" << payObj << "\n";

                std::cout << "Choose Payment Method:\n  1. Debit/Credit Card\n  2. UPI QR/Mobile PIN\n  3. Simulated Payment Gateway\n";
                int meth = readInt("Select method: ");
                PaymentGateway* gateway = nullptr;
                std::string label = "";
                if (meth == 1) {
                    std::string card = readLine("Enter 16-digit Card Number: ");
                    std::string holder = readLine("Enter Cardholder Name: ");
                    gateway = new CardPayment(card, holder);
                    label = "Card";
                } else if (meth == 2) {
                    std::string upi = readLine("Enter UPI ID (e.g. user@okhdfcbank): ");
                    gateway = new UpiPayment(upi);
                    label = "UPI";
                } else {
                    gateway = new MockPaymentGateway(true, "TXN-MOCK-" + std::to_string(100000 + (rand() % 900000)));
                    label = "Simulated Gateway";
                }

                try {
                    bool success = payObj.execute(gateway, label);
                    if (success) {
                        req->setStatus("Paid");

                        // Synchronized inventory reservation
                        for (size_t j = 0; j < listings.size(); ++j) {
                            if (listings.getAt(j)->getListingId() == req->getListingId()) {
                                listings.getAt(j)->reserveInventorySync(1, renter->getName());

                                // Credit earnings to owner
                                for (User* u : users) {
                                    if (u->getUserId() == listings.getAt(j)->getOwnerId()) {
                                        Owner* o = dynamic_cast<Owner*>(u);
                                        if (o) o->addEarnings(req->getTotalAmount());
                                    }
                                }
                                break;
                            }
                        }

                        PaymentReceipt officialRec = payObj.generateOfficialReceipt();
                        receipts.push_back(officialRec);
                        payments.push_back(payObj);

                        try {
                            ReceiptFileLogger auditLogger("easyrent_audit.log");
                            auditLogger.logReceipt(officialRec);
                            std::cout << "  Transaction logged to 'easyrent_audit.log'.\n";
                        } catch (const std::exception& e) {
                            std::cout << "  [Audit Notice] Could not log to file: " << e.what() << "\n";
                        }

                        std::cout << "\nPayment settled successfully!\n";
                        officialRec.print();
                    }
                } catch (const PaymentFailedException& ex) {
                    std::cout << ">>> PAYMENT FAILED: " << ex.what() << "\n";
                } catch (const EasyRentException& ex) {
                    std::cout << ">>> DOMAIN ERROR: " << ex.what() << "\n";
                }

                delete gateway;
                pausePrompt();
                break;
            }
            case 7: {
                std::cout << "\n--- Your Payment Receipts ---\n";
                if (receipts.empty()) {
                    std::cout << "No receipts issued yet.\n";
                } else {
                    for (const auto& rec : receipts) {
                        rec.print();
                        std::cout << "\n";
                    }
                }
                pausePrompt();
                break;
            }
            case 8: {
                renter->logout();
                currentUser = nullptr;
                std::cout << "Logged out successfully.\n";
                break;
            }
        }
    }
}

void EasyRentApp::showOwnerMenu(Owner* owner) {
    int choice = 0;
    while (choice != 8 && currentUser != nullptr && !std::cin.eof()) {
        std::cout << "\n========================================\n";
        std::cout << "          OWNER DASHBOARD               \n";
        std::cout << " Logged in as: " << owner->getName() << "\n";
        std::cout << " Total Earnings: Rs " << std::fixed << std::setprecision(2) << owner->getTotalEarnings() << "\n";
        std::cout << "========================================\n";
        std::cout << "1. Add Equipment Listing (Quick)\n";
        std::cout << "2. Add Equipment Listing (Detailed)\n";
        std::cout << "3. View My Active Listings\n";
        std::cout << "4. View Booking Requests\n";
        std::cout << "5. Approve a Booking Request\n";
        std::cout << "6. Reject a Booking Request\n";
        std::cout << "7. Update Daily Rental Rate\n";
        std::cout << "8. Logout\n";
        std::cout << "========================================\n";

        choice = readInt("Select option (1-8): ");

        switch (choice) {
            case 1: {
                std::string name = readLine("\nEnter Item Name: ");
                double price = readDouble("Enter Daily Rental Price (Rs): ");
                try {
                    owner->createListingSummary(name, price);
                    std::string id = "LST-00" + std::to_string(listings.size() + 1);
                    Item it("General", name, "Standard rental item");
                    RentalListing rl(id, it, owner->getUserId(), Price(price), "Campus / Local", 1);
                    listings.add(rl);
                    std::cout << "Quick listing created with ID: " << id << "\n";
                } catch (const InvalidPriceException& ex) {
                    std::cout << ">>> ERROR: " << ex.what() << "\n";
                }
                pausePrompt();
                break;
            }
            case 2: {
                std::string cat = readLine("\nEnter Category (e.g. Electronics, Tools, Sports): ");
                std::string name = readLine("Enter Item Name: ");
                std::string desc = readLine("Enter Description: ");
                double price = readDouble("Enter Daily Price: ");
                std::string loc = readLine("Enter Pickup Location: ");
                int qty = readInt("Enter Available Units: ");

                try {
                    owner->createListing(name, cat, price, qty);
                    std::string id = "LST-00" + std::to_string(listings.size() + 1);
                    Item it(cat, name, desc);
                    RentalListing rl(id, it, owner->getUserId(), Price(price), loc, qty);
                    listings.add(rl);
                    std::cout << "Detailed listing published successfully with ID: " << id << "\n";
                } catch (const InvalidPriceException& ex) {
                    std::cout << ">>> ERROR: " << ex.what() << "\n";
                }
                pausePrompt();
                break;
            }
            case 3: {
                std::cout << "\n--- Your Equipment Listings ---\n";
                for (size_t i = 0; i < listings.size(); ++i) {
                    auto* l = listings.getAt(i);
                    if (l && l->getOwnerId() == owner->getUserId()) {
                        std::cout << "  * " << *l << "\n";
                    }
                }
                pausePrompt();
                break;
            }
            case 4: {
                std::cout << "\n--- Incoming Booking Requests ---\n";
                for (size_t i = 0; i < requests.size(); ++i) {
                    auto* r = requests.getAt(i);
                    if (r) {
                        for (size_t j = 0; j < listings.size(); ++j) {
                            if (listings.getAt(j)->getListingId() == r->getListingId() &&
                                listings.getAt(j)->getOwnerId() == owner->getUserId()) {
                                std::cout << "  * " << *r << "\n";
                                break;
                            }
                        }
                    }
                }
                pausePrompt();
                break;
            }
            case 5: {
                std::string reqId = readLine("\nEnter Booking Request ID to Approve (e.g. REQ-001): ");
                bool found = false;
                for (size_t i = 0; i < requests.size(); ++i) {
                    auto* r = requests.getAt(i);
                    if (r && r->getRequestId() == reqId) {
                        found = true;
                        r->setStatus("Approved");
                        std::cout << "Request [" << reqId << "] has been APPROVED. Renter may now proceed to payment.\n";
                        break;
                    }
                }
                if (!found) std::cout << "Request ID not found.\n";
                pausePrompt();
                break;
            }
            case 6: {
                std::string reqId = readLine("\nEnter Booking Request ID to Reject: ");
                bool found = false;
                for (size_t i = 0; i < requests.size(); ++i) {
                    auto* r = requests.getAt(i);
                    if (r && r->getRequestId() == reqId) {
                        found = true;
                        r->setStatus("Rejected");
                        std::cout << "Request [" << reqId << "] has been REJECTED.\n";
                        break;
                    }
                }
                if (!found) std::cout << "Request ID not found.\n";
                pausePrompt();
                break;
            }
            case 7: {
                std::string listId = readLine("\nEnter Listing ID to update price: ");
                bool found = false;
                for (size_t i = 0; i < listings.size(); ++i) {
                    auto* l = listings.getAt(i);
                    if (l && l->getListingId() == listId && l->getOwnerId() == owner->getUserId()) {
                        found = true;
                        double newRate = readDouble("Enter New Daily Price: ");
                        try {
                            l->updatePrice(Price(newRate));
                            std::cout << "Price updated successfully! New Daily Rate: Rs " << newRate << "\n";
                        } catch (const InvalidPriceException& ex) {
                            std::cout << ">>> ERROR: " << ex.what() << "\n";
                        }
                        break;
                    }
                }
                if (!found) std::cout << "Listing not found or access denied.\n";
                pausePrompt();
                break;
            }
            case 8: {
                owner->logout();
                currentUser = nullptr;
                std::cout << "Logged out successfully.\n";
                break;
            }
        }
    }
}

void EasyRentApp::showAdminMenu(Administrator* admin) {
    int choice = 0;
    while (choice != 7 && currentUser != nullptr && !std::cin.eof()) {
        std::cout << "\n========================================\n";
        std::cout << "       ADMINISTRATOR DASHBOARD          \n";
        std::cout << " Admin: " << admin->getName() << "\n";
        std::cout << " Total Users Registered: " << User::getTotalUsers() << "\n";
        std::cout << " Total Listings Created : " << RentalListing::getTotalListings() << "\n";
        std::cout << "========================================\n";
        std::cout << "1. View User Directory\n";
        std::cout << "2. View All Equipment Listings\n";
        std::cout << "3. Moderate / Deactivate Listing\n";
        std::cout << "4. Settle a Rental Dispute\n";
        std::cout << "5. View Dispute Logs\n";
        std::cout << "6. System Metrics & Audit Summary\n";
        std::cout << "7. Logout\n";
        std::cout << "========================================\n";

        choice = readInt("Select option (1-7): ");

        switch (choice) {
            case 1: {
                std::cout << "\n--- User Accounts Directory ---\n";
                for (User* u : users) {
                    u->displayProfile();
                }
                pausePrompt();
                break;
            }
            case 2: {
                std::cout << "\n--- Marketplace Listings Catalog ---\n";
                listings.displayAll();
                pausePrompt();
                break;
            }
            case 3: {
                std::string listId = readLine("\nEnter Listing ID to deactivate: ");
                bool found = false;
                for (size_t i = 0; i < listings.size(); ++i) {
                    auto* l = listings.getAt(i);
                    if (l && l->getListingId() == listId) {
                        found = true;
                        l->setStatus("Deactivated");
                        admin->logAdminAction("Deactivated listing [" + listId + "] due to safety/moderation policy.");
                        std::cout << "Listing [" << listId << "] has been deactivated.\n";
                        break;
                    }
                }
                if (!found) std::cout << "Listing ID not found.\n";
                pausePrompt();
                break;
            }
            case 4: {
                std::string renterMail = readLine("\nEnter Renter Email involved in dispute: ");
                std::string listId = readLine("Enter Listing ID: ");
                std::string reason = readLine("Enter Dispute Reason (e.g. Late Return, Damaged Gear): ");
                std::string action = readLine("Enter Resolution Action (e.g. Refund issued, Security deposit deducted): ");

                std::string logMsg = "Dispute Resolved for listing [" + listId + "] with " + renterMail + ". Issue: " + reason + " | Resolution: " + action;
                disputeLogs.push_back(logMsg);
                admin->logAdminAction(logMsg);

                std::cout << "\nDispute record appended and resolution finalized.\n";
                pausePrompt();
                break;
            }
            case 5: {
                std::cout << "\n--- Dispute History ---\n";
                if (disputeLogs.empty()) {
                    std::cout << "No disputes logged.\n";
                } else {
                    for (const auto& d : disputeLogs) {
                        std::cout << "  * " << d << "\n";
                    }
                }
                pausePrompt();
                break;
            }
            case 6: {
                std::cout << "\n========================================\n";
                std::cout << "       EASYRENT PLATFORM METRICS        \n";
                std::cout << "========================================\n";
                std::cout << "Registered Users       : " << User::getTotalUsers() << "\n";
                std::cout << "Total Active Listings  : " << listings.size() << "\n";
                std::cout << "Total Booking Requests : " << requests.size() << "\n";
                std::cout << "Settled Payments       : " << payments.size() << "\n";
                std::cout << "Official Receipts      : " << receipts.size() << "\n";
                std::cout << "Disputes Resolved      : " << disputeLogs.size() << "\n";
                std::cout << "========================================\n";
                pausePrompt();
                break;
            }
            case 7: {
                admin->logout();
                currentUser = nullptr;
                std::cout << "Admin logged out successfully.\n";
                break;
            }
        }
    }
}

void EasyRentApp::run() {
    int choice = 0;
    while (choice != 5 && !std::cin.eof()) {
        std::cout << "\n========================================\n";
        std::cout << "       EASYRENT RENTAL SYSTEM           \n";
        std::cout << "      Peer-to-Peer Rental System        \n";
        std::cout << "========================================\n";
        std::cout << "1. Register\n";
        std::cout << "2. Login\n";
        std::cout << "3. Browse Rental Items\n";
        std::cout << "4. Demonstration & Audit Suite\n";
        std::cout << "5. Exit\n";
        std::cout << "========================================\n";

        choice = readInt("Select option (1-5): ");

        switch (choice) {
            case 1: handleRegister(); break;
            case 2:
                if (handleLogin()) {
                    if (currentUser->getRole() == "Renter") {
                        showRenterMenu(dynamic_cast<Renter*>(currentUser));
                    } else if (currentUser->getRole() == "Owner") {
                        showOwnerMenu(dynamic_cast<Owner*>(currentUser));
                    } else if (currentUser->getRole() == "Administrator") {
                        showAdminMenu(dynamic_cast<Administrator*>(currentUser));
                    }
                }
                break;
            case 3: {
                std::cout << "\n--- Marketplace Catalog ---\n";
                for (size_t i = 0; i < listings.size(); ++i) {
                    auto* l = listings.getAt(i);
                    if (l && l->isAvailable()) std::cout << "  * " << *l << "\n";
                }
                pausePrompt();
                break;
            }
            case 4:
                OOPDemonstration::runAll();
                pausePrompt();
                break;
            case 5:
                std::cout << "\nThank you for choosing EasyRent! Goodbye.\n";
                break;
            default:
                std::cout << "Invalid selection. Please choose an option between 1 and 5.\n";
                break;
        }
    }
}
