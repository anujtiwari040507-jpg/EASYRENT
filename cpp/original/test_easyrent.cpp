/**
 * ============================================================================
 * UNIT TESTS: EasyRent C++ Test Suite (GoogleTest & GoogleMock)
 * ============================================================================
 * Satisfies CS201/CS261 Evaluation Requirements:
 *  - Requirement 10: Unit Testing using GoogleTest
 *  - Requirement 11: Meaningful Stub and GoogleMock Object Demonstration
 *  - Requirement 12: Multithreading & Mutex Thread-Safety Verification
 *  - Requirement 13: RAII Resource Cleanup Verification
 *  - Requirement 15: Strategy Pattern Verification
 *  - Requirement 16: Dependency Injection Verification
 * ============================================================================
 */

#include "core.h"
#include "users.h"
#include "rentals.h"
#include "payments.h"
#include "application.h"

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <fstream>
#include <thread>
#include <vector>
#include <atomic>

using namespace std;

using ::testing::_;
using ::testing::Return;
using ::testing::DoAll;
using ::testing::SetArgReferee;
using ::testing::DoubleEq;

// ============================================================================
// 1. CONSTRUCTOR VALIDATION & ENCAPSULATION TESTS
// ============================================================================
TEST(ConstructorAndEncapsulationTest, PriceRejectsNegativeValues) {
    // Valid constructor
    EXPECT_NO_THROW({
        Price validPrice(500.0);
        EXPECT_DOUBLE_EQ(validPrice.getAmount(), 500.0);
        EXPECT_EQ(validPrice.getCurrency(), "Rs");
    });

    // Requirement 6: Object is valid the moment it exists (reject negative prices)
    EXPECT_THROW({
        Price negativePrice(-150.0);
    }, InvalidPriceException);
}

TEST(ConstructorAndEncapsulationTest, UserEncapsulationAndProfile) {
    Renter renter("REN-01", "Aarav Mehta", "aarav@test.com", "9876543210", "securePass");
    EXPECT_EQ(renter.getUserId(), "REN-01");
    EXPECT_EQ(renter.getName(), "Aarav Mehta");
    EXPECT_EQ(renter.getEmail(), "aarav@test.com");
    EXPECT_EQ(renter.getRole(), "Renter");
    EXPECT_FALSE(renter.login("wrongPass"));
    EXPECT_FALSE(renter.getIsLoggedIn());
    EXPECT_TRUE(renter.login("securePass"));
    EXPECT_TRUE(renter.getIsLoggedIn());
}

TEST(ConstructorAndEncapsulationTest, RentalListingConstructorValidation) {
    Item bike("Vehicles", "City Bicycle", "Single speed commute bicycle");
    
    // Listing must reject non-positive price
    EXPECT_THROW({
        RentalListing invalidListing("LST-ERR", bike, "OWN-01", Price(0.0), "Delhi", 2);
    }, InvalidPriceException);

    // Valid listing creation
    EXPECT_NO_THROW({
        RentalListing validListing("LST-OK", bike, "OWN-01", Price(250.0), "Delhi", 3);
        EXPECT_EQ(validListing.getListingId(), "LST-OK");
        EXPECT_EQ(validListing.getAvailableQuantity(), 3);
        EXPECT_TRUE(validListing.isAvailable());
    });
}

// ============================================================================
// 2. IMMUTABLE CLASS TEST (Requirement 7)
// ============================================================================
TEST(ImmutableClassTest, PaymentReceiptIsTrulyImmutable) {
    PaymentReceipt receipt("RCT-999", "TXN-888", "REQ-777", 1250.00, "UPI", "2026-11-12 10:00:00");

    EXPECT_EQ(receipt.getReceiptId(), "RCT-999");
    EXPECT_EQ(receipt.getTransactionId(), "TXN-888");
    EXPECT_EQ(receipt.getBookingRequestId(), "REQ-777");
    EXPECT_DOUBLE_EQ(receipt.getAmountPaid(), 1250.00);
    EXPECT_EQ(receipt.getPaymentMode(), "UPI");
    EXPECT_EQ(receipt.getIssuedAt(), "2026-11-12 10:00:00");

    // Copy constructor works
    PaymentReceipt copyOfReceipt = receipt;
    EXPECT_EQ(copyOfReceipt.getReceiptId(), "RCT-999");
    EXPECT_DOUBLE_EQ(copyOfReceipt.getAmountPaid(), 1250.00);
}

// ============================================================================
// 3. OBJECT EQUALITY & HASHING TESTS (Requirement 8)
// ============================================================================
TEST(ObjectEqualityTest, ValueBasedEqualityAndHashing) {
    Price p1(1200.0, "Rs");
    Price p2(1200.0, "Rs");
    Price p3(1800.0, "Rs");

    // Compare by value, not by reference address
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
    EXPECT_TRUE(p1 < p3);

    // std::hash produces identical hash codes for value-equal objects
    std::hash<Price> hasher;
    EXPECT_EQ(hasher(p1), hasher(p2));
}

TEST(ObjectEqualityTest, RentalListingEqualityById) {
    Item item1("Electronics", "Laptop", "Workstation");
    RentalListing l1("LST-100", item1, "OWN-1", Price(800.0), "Mumbai", 1);
    RentalListing l2("LST-100", item1, "OWN-1", Price(800.0), "Mumbai", 1);
    RentalListing l3("LST-200", item1, "OWN-1", Price(800.0), "Mumbai", 1);

    EXPECT_TRUE(l1 == l2);
    EXPECT_FALSE(l1 == l3);
}

// ============================================================================
// 4. INHERITANCE & RUNTIME POLYMORPHISM TESTS (Requirements 3 & 4)
// ============================================================================
TEST(PolymorphismTest, BasePointerDynamicDispatch) {
    Owner owner("OWN-50", "Sunita Rao", "sunita@test.com", "9988776655", "pwd");
    Renter renter("REN-50", "Karan Johar", "karan@test.com", "9988776644", "pwd");
    Administrator admin("ADM-50", "Deepak Verma", "deepak@test.com", "9988776633", "pwd");

    User* u1 = &owner;
    User* u2 = &renter;
    User* u3 = &admin;

    // One function call produces different behavior at runtime
    EXPECT_EQ(u1->getRole(), "Owner");
    EXPECT_EQ(u2->getRole(), "Renter");
    EXPECT_EQ(u3->getRole(), "Administrator");

    // Dynamic casting safely distinguishes subtypes
    Owner* castOwner = dynamic_cast<Owner*>(u1);
    EXPECT_NE(castOwner, nullptr);

    Owner* invalidCast = dynamic_cast<Owner*>(u2);
    EXPECT_EQ(invalidCast, nullptr);
}

// ============================================================================
// 5. CUSTOM EXCEPTION HIERARCHY TESTS (Requirement 9)
// ============================================================================
TEST(ExceptionHandlingTest, PolymorphicCatchOrdering) {
    bool caughtDerived = false;
    bool caughtBase = false;

    try {
        throw InvalidPriceException(-999.0, "Test negative price");
    } catch (const InvalidPriceException& ex) {
        caughtDerived = true;
        EXPECT_STREQ(ex.getErrorCode().c_str(), "ERR_INVALID_PRICE");
        EXPECT_DOUBLE_EQ(ex.getAttemptedPrice(), -999.0);
    } catch (const EasyRentException& ex) {
        caughtBase = true;
    }

    EXPECT_TRUE(caughtDerived);
    EXPECT_FALSE(caughtBase);
}

TEST(ExceptionHandlingTest, ItemNotAvailableExceptionThrownOnExhaustion) {
    Item camera("Photography", "Nikon Z6", "Mirrorless Camera");
    RentalListing listing("LST-CAM", camera, "OWN-9", Price(1200.0), "Bangalore", 1);

    // First booking succeeds
    EXPECT_NO_THROW({
        listing.reserveInventorySync(1, "Renter Alpha");
    });
    EXPECT_EQ(listing.getAvailableQuantity(), 0);

    // Second booking must throw ItemNotAvailableException
    EXPECT_THROW({
        listing.reserveInventorySync(1, "Renter Beta");
    }, ItemNotAvailableException);
}

// ============================================================================
// 6. MULTITHREADING & MUTEX THREAD-SAFETY TEST (Requirement 12)
// ============================================================================
TEST(MultithreadingTest, MutexPreventsDoubleBookingAndOverselling) {
    Item drone("Drones", "DJI Mini 3", "Ultralight drone");
    RentalListing listing("LST-DRONE", drone, "OWN-11", Price(1500.0), "Pune", 1);

    std::atomic<int> successCount{0};
    std::atomic<int> failureCount{0};

    const int numThreads = 6;
    std::vector<std::thread> threads;

    for (int i = 0; i < numThreads; ++i) {
        threads.emplace_back([&listing, &successCount, &failureCount, i]() {
            try {
                listing.reserveInventorySync(1, "ConcurrentRenter-" + std::to_string(i));
                successCount++;
            } catch (const ItemNotAvailableException&) {
                failureCount++;
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    // Exactly 1 thread must acquire the item; all remaining threads must fail
    EXPECT_EQ(successCount.load(), 1);
    EXPECT_EQ(failureCount.load(), numThreads - 1);
    EXPECT_EQ(listing.getAvailableQuantity(), 0);
    EXPECT_EQ(listing.getStatus(), "Booked");
}

// ============================================================================
// 7. RESOURCE CLEANUP (RAII) & DESTRUCTOR TEST (Requirement 13)
// ============================================================================
TEST(ResourceCleanupTest, DestructorGuaranteesFileClosure) {
    const string testPath = "easyrent_test_cleanup.log";

    // Scope block to test RAII destructor invocation
    {
        ReceiptFileLogger logger(testPath);
        EXPECT_TRUE(logger.isOpen());
        logger.logAuditMessage("Unit test entry verifying RAII.");
        PaymentReceipt rec("RCT-TEST-01", "TXN-01", "REQ-01", 500.0, "Card", getCurrentTime());
        logger.logReceipt(rec);
    } // logger goes out of scope here: destructor MUST flush and close fileStream

    // Verify file exists on disk and can be re-opened
    std::ifstream checkFile(testPath);
    EXPECT_TRUE(checkFile.is_open());
    string line;
    bool foundReceipt = false;
    while (std::getline(checkFile, line)) {
        if (line.find("RCT-TEST-01") != string::npos) {
            foundReceipt = true;
            break;
        }
    }
    checkFile.close();
    EXPECT_TRUE(foundReceipt);

    // Clean up temporary test file
    std::remove(testPath.c_str());
}

// ============================================================================
// 8. STUB / MOCK OBJECT & DEPENDENCY INJECTION TESTS (Requirements 11, 15, 16)
// ============================================================================

// Part A: Hand-written Stub (MockPaymentGateway)
TEST(StrategyAndStubTest, DependencyInjectionWithHandwrittenStub) {
    RentalRequest req("REQ-STUB-01", "REN-10", "LST-01", "2026-11-20", "2026-11-22", 2, 1000.0);
    Payment payment(req);

    // Inject successful stub
    MockPaymentGateway successStub(true, "TXN-STUB-SUCCESS");
    bool result = payment.execute(&successStub, "Stub Gateway");

    EXPECT_TRUE(result);
    EXPECT_EQ(payment.getStatus(), "Completed");
    EXPECT_EQ(payment.getTransactionId(), "TXN-STUB-SUCCESS");
    EXPECT_EQ(successStub.getCallCount(), 1);
    EXPECT_DOUBLE_EQ(successStub.getLastAmount(), 2000.0);

    // Inject failing stub
    Payment failingPayment(req);
    MockPaymentGateway failStub(false);
    EXPECT_THROW({
        failingPayment.execute(&failStub, "Stub Gateway");
    }, PaymentFailedException);
    EXPECT_EQ(failingPayment.getStatus(), "Failed");
    EXPECT_EQ(failStub.getCallCount(), 1);
}

// Part B: GoogleMock Object with EXPECT_CALL
class GoogleMockGateway : public PaymentGateway {
public:
    MOCK_METHOD(bool, processPayment, (double amount, string& outTxnId), (override));
    MOCK_METHOD(string, getGatewayName, (), (const, override));
};

TEST(GoogleMockTest, DynamicMockExpectationsAndVerification) {
    RentalRequest req("REQ-GMOCK-01", "REN-20", "LST-02", "2026-11-25", "2026-11-28", 3, 1200.0);
    Payment payment(req);

    GoogleMockGateway mockGateway;

    // Define mock behavior using GoogleMock DSL
    EXPECT_CALL(mockGateway, getGatewayName())
        .WillRepeatedly(Return("GoogleMock Verified Gateway"));

    EXPECT_CALL(mockGateway, processPayment(DoubleEq(3600.0), _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("TXN-GMOCK-VERIFIED-777"), Return(true)));

    // Dependency injection: pass mock into Payment::execute
    bool paymentSuccess = payment.execute(&mockGateway, "GoogleMock");

    EXPECT_TRUE(paymentSuccess);
    EXPECT_EQ(payment.getStatus(), "Completed");
    EXPECT_EQ(payment.getTransactionId(), "TXN-GMOCK-VERIFIED-777");
}
