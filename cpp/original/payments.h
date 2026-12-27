#pragma once

#include "core.h"
#include "rentals.h"
#include <fstream>
#include <cstdlib>

// --- Strategy Interface: PaymentGateway ---

// Pure virtual interface defining the contract for payment processing strategies
class PaymentGateway {
public:
    virtual ~PaymentGateway() = default;
    virtual bool processPayment(double amount, std::string& outTxnId) = 0;
    virtual std::string getGatewayName() const = 0;
};

// --- Concrete Payment Strategies ---

class CardPayment : public PaymentGateway {
private:
    std::string cardNumber;
    std::string cardHolder;

public:
    CardPayment(const std::string& card, const std::string& holder);
    virtual bool processPayment(double amount, std::string& outTxnId) override;
    virtual std::string getGatewayName() const override;
};

class UpiPayment : public PaymentGateway {
private:
    std::string upiId;

public:
    UpiPayment(const std::string& upi);
    virtual bool processPayment(double amount, std::string& outTxnId) override;
    virtual std::string getGatewayName() const override;
};

// Test stub / mock gateway for automated unit testing and offline verification
class MockPaymentGateway : public PaymentGateway {
private:
    bool shouldSucceed;
    std::string simulatedTxnId;
    mutable int callCount;
    mutable double lastAmount;

public:
    MockPaymentGateway(bool succeed = true, const std::string& mockTxn = "TXN-MOCK-99999");
    virtual bool processPayment(double amount, std::string& outTxnId) override;
    virtual std::string getGatewayName() const override;

    int getCallCount() const;
    double getLastAmount() const;
    void setSuccess(bool succeed);
    void setSimulatedTxnId(const std::string& txn);
};

// --- Immutable Class: PaymentReceipt ---

// Immutable final class: all fields are const and assignment is deleted
class PaymentReceipt final {
private:
    const std::string receiptId;
    const std::string transactionId;
    const std::string bookingRequestId;
    const double amountPaid;
    const std::string paymentMode;
    const std::string issuedAt;

public:
    PaymentReceipt(const std::string& recId, const std::string& txn, const std::string& reqId,
                   double amt, const std::string& mode, const std::string& time);

    PaymentReceipt(const PaymentReceipt&) = default;
    PaymentReceipt(PaymentReceipt&&) = default;

    // Disallow assignment to guarantee immutability after construction
    PaymentReceipt& operator=(const PaymentReceipt&) = delete;

    void print() const;

    std::string getReceiptId() const;
    std::string getTransactionId() const;
    std::string getBookingRequestId() const;
    double getAmountPaid() const;
    std::string getPaymentMode() const;
    std::string getIssuedAt() const;

    friend std::ostream& operator<<(std::ostream& os, const PaymentReceipt& r);
};

// --- RAII Resource Manager: ReceiptFileLogger ---

// RAII wrapper: open file in constructor, guaranteed flush and close in destructor
class ReceiptFileLogger {
private:
    std::string filePath;
    std::ofstream fileStream;

public:
    explicit ReceiptFileLogger(const std::string& path);
    ~ReceiptFileLogger();

    // Prevent copying to maintain single ownership of the file handle
    ReceiptFileLogger(const ReceiptFileLogger&) = delete;
    ReceiptFileLogger& operator=(const ReceiptFileLogger&) = delete;

    void logReceipt(const PaymentReceipt& receipt);
    void logAuditMessage(const std::string& message);
    bool isOpen() const;
    std::string getFilePath() const;
};

// --- Payment Context ---

class Payment {
private:
    std::string paymentId;
    std::string requestId;
    double amount;
    std::string paymentMethod;
    std::string status;
    std::string transactionId;

public:
    // Nested Class: Receipt
    class Receipt {
    private:
        std::string receiptNumber;
        std::string txnId;
        std::string reqId;
        double amountPaid;
        std::string method;
        std::string issuedAt;

    public:
        Receipt();
        Receipt(const std::string& recNum, const std::string& txn, const std::string& req,
                double amt, const std::string& meth, const std::string& time);
        void print() const;
    };

    Payment();
    Payment(const std::string& payId, const std::string& reqId, double amt, const std::string& meth);

    // Class-to-class conversion constructor from RentalRequest
    Payment(const RentalRequest& req);

    std::string getPaymentId() const;
    std::string getRequestId() const;
    double getAmount() const;
    std::string getStatus() const;
    std::string getTransactionId() const;

    // Dependency injection: payment gateway strategy passed by caller
    bool execute(PaymentGateway* gateway, const std::string& methodLabel);

    Receipt generateReceipt() const;
    PaymentReceipt generateOfficialReceipt() const;

    friend bool operator==(const Payment& p1, const Payment& p2);
    friend std::ostream& operator<<(std::ostream& os, const Payment& p);
};
