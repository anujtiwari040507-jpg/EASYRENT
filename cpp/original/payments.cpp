#include "payments.h"

// --- Strategy Implementations ---

CardPayment::CardPayment(const std::string& card, const std::string& holder)
    : cardNumber(card), cardHolder(holder) {}

bool CardPayment::processPayment(double amount, std::string& outTxnId) {
    std::cout << "  [Card Gateway] Contacting Merchant Bank...\n";
    std::cout << "  [Card Gateway] Card Ending: "
              << (cardNumber.length() >= 4 ? cardNumber.substr(cardNumber.length() - 4) : "****") << "\n";
    std::cout << "  [Card Gateway] Cardholder: " << cardHolder
              << " | Amount: Rs " << std::fixed << std::setprecision(2) << amount << "\n";
    outTxnId = "TXN-CARD-" + std::to_string(100000 + (rand() % 900000));
    std::cout << "  [Card Gateway] Authorization successful. Ref ID: " << outTxnId << "\n";
    return true;
}

std::string CardPayment::getGatewayName() const {
    return "Credit/Debit Card Gateway";
}

UpiPayment::UpiPayment(const std::string& upi) : upiId(upi) {}

bool UpiPayment::processPayment(double amount, std::string& outTxnId) {
    std::cout << "  [UPI Gateway] Verifying Virtual Payment Address: " << upiId << "\n";
    if (upiId.find('@') == std::string::npos) {
        std::cout << "  [UPI Gateway] Invalid UPI ID syntax. Missing '@'.\n";
        return false;
    }
    std::cout << "  [UPI Gateway] PIN verified. Debiting: Rs "
              << std::fixed << std::setprecision(2) << amount << "\n";
    outTxnId = "TXN-UPI-" + std::to_string(100000 + (rand() % 900000));
    std::cout << "  [UPI Gateway] Payment successful. Ref ID: " << outTxnId << "\n";
    return true;
}

std::string UpiPayment::getGatewayName() const {
    return "Instant UPI Gateway";
}

MockPaymentGateway::MockPaymentGateway(bool succeed, const std::string& mockTxn)
    : shouldSucceed(succeed), simulatedTxnId(mockTxn), callCount(0), lastAmount(0.0) {}

bool MockPaymentGateway::processPayment(double amount, std::string& outTxnId) {
    callCount++;
    lastAmount = amount;
    if (shouldSucceed) {
        outTxnId = simulatedTxnId;
        return true;
    }
    return false;
}

std::string MockPaymentGateway::getGatewayName() const {
    return "Simulated Payment Gateway (Test Stub)";
}

int MockPaymentGateway::getCallCount() const {
    return callCount;
}

double MockPaymentGateway::getLastAmount() const {
    return lastAmount;
}

void MockPaymentGateway::setSuccess(bool succeed) {
    shouldSucceed = succeed;
}

void MockPaymentGateway::setSimulatedTxnId(const std::string& txn) {
    simulatedTxnId = txn;
}

// --- PaymentReceipt Implementation ---

PaymentReceipt::PaymentReceipt(const std::string& recId, const std::string& txn, const std::string& reqId,
                               double amt, const std::string& mode, const std::string& time)
    : receiptId(recId), transactionId(txn), bookingRequestId(reqId),
      amountPaid(amt), paymentMode(mode), issuedAt(time) {}

void PaymentReceipt::print() const {
    std::cout << "====================================================\n";
    std::cout << "            EASYRENT OFFICIAL PAYMENT RECEIPT       \n";
    std::cout << "====================================================\n";
    std::cout << " Receipt Number : " << receiptId << "\n";
    std::cout << " Transaction ID : " << transactionId << "\n";
    std::cout << " Booking Ref ID : " << bookingRequestId << "\n";
    std::cout << " Payment Mode   : " << paymentMode << "\n";
    std::cout << " Timestamp      : " << issuedAt << "\n";
    std::cout << " Total Paid     : Rs " << std::fixed << std::setprecision(2) << amountPaid << "\n";
    std::cout << " Status         : SETTLED & VERIFIED\n";
    std::cout << "====================================================\n";
}

std::string PaymentReceipt::getReceiptId() const {
    return receiptId;
}

std::string PaymentReceipt::getTransactionId() const {
    return transactionId;
}

std::string PaymentReceipt::getBookingRequestId() const {
    return bookingRequestId;
}

double PaymentReceipt::getAmountPaid() const {
    return amountPaid;
}

std::string PaymentReceipt::getPaymentMode() const {
    return paymentMode;
}

std::string PaymentReceipt::getIssuedAt() const {
    return issuedAt;
}

std::ostream& operator<<(std::ostream& os, const PaymentReceipt& r) {
    os << "Receipt [" << r.receiptId << "] Txn: " << r.transactionId
       << " | Paid: Rs " << std::fixed << std::setprecision(2) << r.amountPaid;
    return os;
}

// --- ReceiptFileLogger (RAII) Implementation ---

ReceiptFileLogger::ReceiptFileLogger(const std::string& path)
    : filePath(path), fileStream(path, std::ios::app) {
    if (!fileStream.is_open()) {
        throw EasyRentException("Failed to open audit log file: " + path, "ERR_FILE_IO");
    }
}

ReceiptFileLogger::~ReceiptFileLogger() {
    // RAII destructor guarantees buffer flush and file closure
    if (fileStream.is_open()) {
        fileStream.flush();
        fileStream.close();
    }
}

void ReceiptFileLogger::logReceipt(const PaymentReceipt& receipt) {
    if (!fileStream.is_open()) {
        throw EasyRentException("File stream is closed. Cannot write.", "ERR_STREAM_CLOSED");
    }
    fileStream << "====================================================\n"
               << "RECEIPT AUDIT RECORD: " << receipt.getReceiptId() << "\n"
               << "Transaction ID : " << receipt.getTransactionId() << "\n"
               << "Booking Ref ID : " << receipt.getBookingRequestId() << "\n"
               << "Amount Paid    : Rs " << std::fixed << std::setprecision(2) << receipt.getAmountPaid() << "\n"
               << "Payment Mode   : " << receipt.getPaymentMode() << "\n"
               << "Timestamp      : " << receipt.getIssuedAt() << "\n"
               << "====================================================\n\n";
    fileStream.flush();
}

void ReceiptFileLogger::logAuditMessage(const std::string& message) {
    if (!fileStream.is_open()) {
        throw EasyRentException("File stream is closed. Cannot write.", "ERR_STREAM_CLOSED");
    }
    fileStream << "[" << getCurrentTime() << "] " << message << "\n";
    fileStream.flush();
}

bool ReceiptFileLogger::isOpen() const {
    return fileStream.is_open();
}

std::string ReceiptFileLogger::getFilePath() const {
    return filePath;
}

// --- Payment & Nested Receipt Implementation ---

Payment::Receipt::Receipt() : amountPaid(0.0) {}

Payment::Receipt::Receipt(const std::string& recNum, const std::string& txn, const std::string& req,
                          double amt, const std::string& meth, const std::string& time)
    : receiptNumber(recNum), txnId(txn), reqId(req), amountPaid(amt), method(meth), issuedAt(time) {}

void Payment::Receipt::print() const {
    std::cout << "====================================================\n";
    std::cout << "            EASYRENT PAYMENT RECEIPT                \n";
    std::cout << "====================================================\n";
    std::cout << " Receipt Number : " << receiptNumber << "\n";
    std::cout << " Transaction ID : " << txnId << "\n";
    std::cout << " Booking Ref ID : " << reqId << "\n";
    std::cout << " Payment Method : " << method << "\n";
    std::cout << " Issued At      : " << issuedAt << "\n";
    std::cout << " Amount Paid    : Rs " << std::fixed << std::setprecision(2) << amountPaid << "\n";
    std::cout << " Status         : SETTLED & VERIFIED\n";
    std::cout << "====================================================\n";
}

Payment::Payment() : amount(0.0), status("Pending") {}

Payment::Payment(const std::string& payId, const std::string& reqId, double amt, const std::string& meth)
    : paymentId(payId), requestId(reqId), amount(amt), paymentMethod(meth), status("Pending") {}

// Class-to-class type conversion constructor
Payment::Payment(const RentalRequest& req)
    : paymentId("PAY-" + req.getRequestId()),
      requestId(req.getRequestId()),
      amount(req.getTotalAmount()),
      paymentMethod("Not Selected"),
      status("Pending"),
      transactionId("PENDING") {}

std::string Payment::getPaymentId() const {
    return paymentId;
}

std::string Payment::getRequestId() const {
    return requestId;
}

double Payment::getAmount() const {
    return amount;
}

std::string Payment::getStatus() const {
    return status;
}

std::string Payment::getTransactionId() const {
    return transactionId;
}

bool Payment::execute(PaymentGateway* gateway, const std::string& methodLabel) {
    if (!gateway) {
        throw PaymentFailedException(amount, "No valid payment gateway specified.");
    }
    paymentMethod = methodLabel;
    std::cout << "\nInitiating payment via " << gateway->getGatewayName() << "...\n";
    bool success = gateway->processPayment(amount, transactionId);
    if (success) {
        status = "Completed";
        return true;
    } else {
        status = "Failed";
        throw PaymentFailedException(amount, "Gateway declined authorization.");
    }
}

Payment::Receipt Payment::generateReceipt() const {
    std::string recNum = "RCT-" + transactionId;
    return Payment::Receipt(recNum, transactionId, requestId, amount, paymentMethod, getCurrentTime());
}

PaymentReceipt Payment::generateOfficialReceipt() const {
    std::string recNum = "RCT-" + transactionId;
    return PaymentReceipt(recNum, transactionId, requestId, amount, paymentMethod, getCurrentTime());
}

bool operator==(const Payment& p1, const Payment& p2) {
    return (p1.amount == p2.amount && p1.requestId == p2.requestId);
}

std::ostream& operator<<(std::ostream& os, const Payment& p) {
    os << "Payment [" << p.paymentId << "] for Request [" << p.requestId
       << "] | Amount: Rs " << std::fixed << std::setprecision(2) << p.amount
       << " | Status: " << p.status << " | Txn: " << p.transactionId;
    return os;
}
