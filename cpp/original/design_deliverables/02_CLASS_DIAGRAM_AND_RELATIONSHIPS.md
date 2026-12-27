# Deliverables 3, 4, 5, 6, 7 & 8: Class Diagram & Structural Relationships

> **Course:** CS/IT 201 (Theory) & CS/IT 261 (Laboratory) — Object-Oriented Design and Programming  
> **Evaluation Deliverable:** Design Items 3 to 8 (Class Diagram, Multiplicity, Aggregation, Composition, Dependency, Realization)  
> **Implementation Target:** Modern C++ (`main.cpp`)

---

## 1. Complete UML Class Diagram

The following diagram captures all concrete and abstract classes in the C++ implementation, their visibility specifiers (`+` public, `#` protected, `-` private), and their relationships.

```mermaid
classDiagram
    %% Base and User Hierarchy
    class User {
        -string userId
        -string password
        #string name
        #string email
        #string phone
        #bool isLoggedIn
        #static int totalUsers
        +User(userId, name, email, phone, password)
        +User(const User& other)
        +virtual ~User()
        +getUserId() string
        +getName() string
        +getEmail() string
        +login(enteredPassword) bool
        +logout() void
        +virtual getRole() string
        +virtual displayProfile() void
    }

    class Owner {
        -double totalEarnings
        -int listingsCount
        +Owner(userId, name, email, phone, password)
        +getRole() string
        +displayProfile() void
        +addEarnings(amount) void
        +incrementListingCount() void
    }

    class Renter {
        -int totalBookingsMade
        -int loyaltyPoints
        +Renter(userId, name, email, phone, password)
        +getRole() string
        +displayProfile() void
        +recordBooking() void
    }

    class Administrator {
        -string adminLevel
        -int actionsPerformed
        +Administrator(userId, name, email, phone, password, level)
        +getRole() string
        +displayProfile() void
        +logAdminAction(actionDesc) void
    }

    User <|-- Owner : Inheritance (is-a)
    User <|-- Renter : Inheritance (is-a)
    User <|-- Administrator : Inheritance (is-a)

    %% Core Domain Entities
    class Price {
        -double amount
        -string currency
        +Price()
        +Price(rawAmount)
        +Price(rawAmount, curr)
        +operator double() double
        +getAmount() double
        +operator==(other) bool
        +operator<(other) bool
    }

    class Item {
        -string category
        -string name
        -string description
        +Item()
        +Item(cat, name, desc)
        +getCategory() string
        +getName() string
        +getDescription() string
        +operator==(other) bool
    }

    class StatusLogEntry {
        +string timestamp
        +string detail
        +StatusLogEntry(time, det)
    }

    class RentalListing {
        -string listingId
        -Item item
        -string ownerId
        -Price pricePerDay
        -string location
        -string status
        -int availableQuantity
        -vector~StatusLogEntry~ statusLog
        -mutable mutex listingMutex
        -static int totalListingsCreated
        +RentalListing()
        +RentalListing(id, item, owner, price, loc, qty)
        +RentalListing(const RentalListing& other)
        +operator=(const RentalListing& other)
        +virtual ~RentalListing()
        +reserveInventorySync(qty, renterName) bool
        +reserveInventoryUnsafe(qty, renterName) bool
        +virtual getListingAuditKey() string final
        +operator==(other) bool
        +operator<(other) bool
    }

    RentalListing *-- Item : Composition (1 to 1)
    RentalListing *-- StatusLogEntry : Composition (1 to 0..*)
    RentalListing o-- Owner : Aggregation (0..* to 1)
    RentalListing *-- Price : Composition (1 to 1)

    %% Booking & Payment Hierarchy
    class RentalRequest {
        -string requestId
        -string renterId
        -string listingId
        -string startDate
        -string endDate
        -int rentalDays
        -double dailyRate
        -double totalAmount
        -string status
        +RentalRequest()
        +RentalRequest(reqId, renId, listId, start, end, days, rate)
        +getRequestId() string
        +getTotalAmount() double
        +getStatus() string
        +setStatus(s) void
    }

    RentalRequest o-- RentalListing : Aggregation (0..* to 1)
    RentalRequest o-- Renter : Aggregation (0..* to 1)

    class PaymentGateway {
        <<interface>>
        +virtual ~PaymentGateway()
        +virtual processPayment(amount, outTxnId)* bool
        +virtual getGatewayName()* string
    }

    class CardPayment {
        -string cardNumber
        -string cardHolder
        +CardPayment(card, holder)
        +processPayment(amount, outTxnId) bool
        +getGatewayName() string
    }

    class UpiPayment {
        -string upiId
        +UpiPayment(upi)
        +processPayment(amount, outTxnId) bool
        +getGatewayName() string
    }

    class MockPaymentGateway {
        -bool shouldSucceed
        -string simulatedTxnId
        -mutable int callCount
        -mutable double lastAmount
        +MockPaymentGateway(succeed, mockTxn)
        +processPayment(amount, outTxnId) bool
        +getGatewayName() string
        +getCallCount() int
    }

    PaymentGateway <|.. CardPayment : Realization
    PaymentGateway <|.. UpiPayment : Realization
    PaymentGateway <|.. MockPaymentGateway : Realization

    class Payment {
        -string paymentId
        -string requestId
        -double amount
        -string paymentMethod
        -string status
        -string transactionId
        +Payment()
        +Payment(const RentalRequest& req)
        +execute(PaymentGateway* gateway, label) bool
        +generateOfficialReceipt() PaymentReceipt
        +friend operator==(p1, p2) bool
    }

    class PaymentReceipt {
        <<final>>
        -const string receiptId
        -const string transactionId
        -const string bookingRequestId
        -const double amountPaid
        -const string paymentMode
        -const string issuedAt
        +PaymentReceipt(recId, txn, reqId, amt, mode, time)
        +print() void
        +getReceiptId() string
    }

    Payment ..> PaymentGateway : Dependency (Strategy)
    Payment ..> RentalRequest : Conversion Dependency
    Payment *-- PaymentReceipt : Factory/Composition

    %% Infrastructure & RAII
    class ReceiptFileLogger {
        -string filePath
        -ofstream fileStream
        +ReceiptFileLogger(path)
        +~ReceiptFileLogger()
        +logReceipt(receipt) void
        +logAuditMessage(msg) void
        +isOpen() bool
    }

    ReceiptFileLogger ..> PaymentReceipt : Dependency
```

---

## 2. Multiplicity on Every Association (Deliverable 4)

Every association in EasyRent is defined with exact multiplicity that matches the underlying C++ pointer/container data structures:

| Association | Source Class | Multiplicity (Source) | Multiplicity (Target) | Target Class | C++ Data Structure / Member |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Owner to Listings** | `Owner` | `1` | `0..*` | `RentalListing` | `Owner` creates multiple `RentalListing`s referenced via `ownerId`. |
| **Listing to Item** | `RentalListing` | `1` | `1` | `Item` | `Item item;` (by value, strong 1-to-1). |
| **Listing to Audit Log** | `RentalListing` | `1` | `0..*` | `StatusLogEntry` | `vector<StatusLogEntry> statusLog;` (1-to-many). |
| **Renter to Bookings** | `Renter` | `1` | `0..*` | `RentalRequest` | `RentalRequest::renterId` tracks renter ownership. |
| **Listing to Requests** | `RentalListing` | `1` | `0..*` | `RentalRequest` | Multiple requests can target a single listing. |
| **Request to Payment** | `RentalRequest` | `1` | `0..1` | `Payment` | An approved request maps to at most one payment (`Payment(const RentalRequest&)`). |
| **Payment to Receipt** | `Payment` | `1` | `1` | `PaymentReceipt` | `generateOfficialReceipt()` outputs exactly 1 receipt upon settlement. |
| **Logger to File** | `ReceiptFileLogger`| `1` | `1` | File Stream | `ofstream fileStream;` manages exactly 1 open file handle at a time (RAII). |

---

## 3. Aggregation vs. Composition (Deliverables 5 & 6)

### 3.1 Composition (Strong "Has-A" Ownership — Solid Diamond `*--`)
In composition, the child component's lifecycle is bound to the parent object. If the parent is destroyed, the child is destroyed with it:
1. **`RentalListing` composes `Item`:**  
   - Member: `Item item;` (stored directly by value).  
   - When `RentalListing` is instantiated, its `Item` is constructed inside it. When the listing object is destroyed, the inner `Item` instance ceases to exist.
2. **`RentalListing` composes `vector<StatusLogEntry> statusLog`:**  
   - Member: `vector<StatusLogEntry> statusLog;`.  
   - Audit trail records are created solely within the listing (e.g., when prices update or stock is reserved) and cannot exist outside the listing.
3. **`RentalListing` composes `Price pricePerDay`:**  
   - Member: `Price pricePerDay;` (stored by value).
4. **`Payment` composes nested `Payment::Receipt`:**  
   - An internal receipt instance is generated exclusively by the payment transaction upon completion.

### 3.2 Aggregation (Weak "Has-A" Association — Hollow Diamond `o--`)
In aggregation, associated objects exist independently. If the container or relationship is dissolved, the constituent objects continue to exist:
1. **`RentalListing` aggregates `Owner`:**  
   - Member: `string ownerId;` (or pointer reference `const Owner*`).  
   - If a rental listing is deactivated or deleted from `RentalList`, the `Owner` account remains active in the platform directory `vector<User*> users`.
2. **`RentalRequest` aggregates `RentalListing` and `Renter`:**  
   - References `listingId` and `renterId`.  
   - If a request is approved, rejected, or cleared from the queue, both the user and the item listing continue to exist independently.

---

## 4. Dependency vs. Realization «interface» (Deliverables 7 & 8)

### 4.1 Realization «interface» (Dotted Arrow with Hollow Triangle `..|>`)
Realization occurs when a concrete class implements all pure virtual functions declared in an abstract interface:
- **Interface:** `class PaymentGateway` (contains pure virtual functions `processPayment(...) = 0` and `getGatewayName() = 0`).
- **Realizing Classes:**
  1. `CardPayment` realizes `PaymentGateway`: Implements card validation, merchant banking simulation, and masked card output.
  2. `UpiPayment` realizes `PaymentGateway`: Implements virtual payment address verification and mobile PIN simulation.
  3. `MockPaymentGateway` realizes `PaymentGateway`: Implements test stubbing with configurable success flag, call counting, and recording of transaction parameters for unit tests.

### 4.2 Dependency (Dotted Arrow `..>`)
Dependency represents a "uses-a" relationship where a class temporarily relies on another class's interface without maintaining permanent ownership:
1. **`Payment` depends on `PaymentGateway`:**  
   - Method signature: `bool Payment::execute(PaymentGateway* gateway, const string& methodLabel)`.  
   - `Payment` does not own or instantiate the gateway; the gateway is injected from outside via Dependency Injection (Strategy Pattern).
2. **`Payment` depends on `RentalRequest`:**  
   - Conversion constructor: `Payment(const RentalRequest& req)` takes a request by const reference to initialize payment attributes.
3. **`ReceiptFileLogger` depends on `PaymentReceipt`:**  
   - Method: `void logReceipt(const PaymentReceipt& receipt)`. Reads immutable receipt fields and writes them to the disk file stream.
