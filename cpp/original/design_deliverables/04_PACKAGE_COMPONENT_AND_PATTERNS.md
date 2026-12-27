# Deliverable 12: Package / Component Diagram, SOLID Principles & Design Patterns

> **Course:** CS/IT 201 (Theory) & CS/IT 261 (Laboratory) — Object-Oriented Design and Programming  
> **Evaluation Deliverable:** Design Item 12 (Package / Component Diagram), SOLID Principles Audit, Design Pattern Audit  
> **Implementation Target:** Modern C++ (`main.cpp`)

---

## 1. Package / Component Diagram (Deliverable 12)

The C++ implementation is organized logically into five cohesive packages/components, minimizing coupling and isolating low-level infrastructure from high-level domain workflows:

```mermaid
graph TD
    subgraph UI_Presentation ["Presentation & Console Package"]
        App["EasyRentApp Engine"]
        Demo["OOPDemonstration Test Harness"]
    end

    subgraph UserManagement ["User Management Package"]
        User["User (Base Class)"]
        Owner["Owner Subclass"]
        Renter["Renter Subclass"]
        Admin["Administrator Subclass"]
        BaseAccount["BaseAccount (Virtual Base)"]
        DualRole["DualRoleMember (Diamond Solution)"]
    end

    subgraph CatalogInventory ["Catalog & Inventory Package"]
        Item["Item Entity"]
        Price["Price Value Object & Hash"]
        Listing["RentalListing Entity"]
        StatusLog["StatusLogEntry (Composition)"]
        RentalList["RentalList~T~ Template Container"]
    end

    subgraph BookingRental ["Booking & Scheduling Package"]
        Request["RentalRequest Entity"]
    end

    subgraph PaymentBilling ["Payment & Billing Package (Strategy Pattern)"]
        Payment["Payment Context"]
        Gateway["«interface» PaymentGateway (Strategy)"]
        Card["CardPayment (Concrete Strategy)"]
        UPI["UpiPayment (Concrete Strategy)"]
        Mock["MockPaymentGateway (Test Stub Strategy)"]
        Receipt["PaymentReceipt (Immutable Final Class)"]
    end

    subgraph InfrastructureSecurity ["Infrastructure & Concurrency Package"]
        Exceptions["Exception Hierarchy (EasyRentException)"]
        MutexLock["std::mutex & std::lock_guard"]
        Threads["std::thread Worker Routines"]
        RAII["ReceiptFileLogger (RAII File Resource Cleanup)"]
    end

    %% Dependencies between packages
    UI_Presentation --> UserManagement
    UI_Presentation --> CatalogInventory
    UI_Presentation --> BookingRental
    UI_Presentation --> PaymentBilling

    CatalogInventory --> InfrastructureSecurity
    BookingRental --> CatalogInventory
    BookingRental --> UserManagement

    PaymentBilling --> BookingRental
    PaymentBilling --> InfrastructureSecurity
    PaymentBilling --> Gateway

    Gateway <|.. Card
    Gateway <|.. UPI
    Gateway <|.. Mock
```

---

## 2. SOLID Principles Audit

The evaluation strategy requires identifying and genuinely implementing **any three** SOLID principles. EasyRent explicitly implements and documents three core principles:

### 2.1 Single Responsibility Principle (SRP)
- **Principle:** A class should have one, and only one, reason to change.
- **Where Applied in EasyRent:**
  1. `PaymentReceipt`: Responsible exclusively for formatting and presenting an immutable snapshot of a settled financial transaction. It does not handle credit card authorization, bank retries, or writing to disk.
  2. `ReceiptFileLogger`: Responsible strictly for RAII disk file operations (opening, flushing, and closing file descriptors). It does not calculate prices or format receipts.
  3. `RentalListing`: Responsible for maintaining item availability, pricing rules, and thread-safe stock reservations. It delegates individual equipment details to `Item` and transaction processing to `Payment`.
  4. `User`: Responsible only for credential verification and personal profile management, delegating role-specific actions to derived classes (`Owner`, `Renter`, `Administrator`).

### 2.2 Open/Closed Principle (OCP)
- **Principle:** Software entities should be open for extension, but closed for modification.
- **Where Applied in EasyRent:**
  - The `PaymentGateway` abstract interface defines pure virtual contracts `processPayment()` and `getGatewayName()`.
  - When new payment methods are required (e.g., adding `MockPaymentGateway` for unit testing, or adding future gateways like `CryptoPayment` or `NetBankingPayment`), **not a single line of code in `Payment::execute()` or `PaymentReceipt` needs to be modified**.
  - The payment subsystem is extended simply by creating a new subclass inheriting from `PaymentGateway`, demonstrating pure adherence to OCP.

### 2.3 Dependency Inversion Principle (DIP)
- **Principle:** High-level modules should not depend on low-level modules; both should depend on abstractions. Abstractions should not depend on details; details should depend on abstractions.
- **Where Applied in EasyRent:**
  - The high-level `Payment` class does not instantiate concrete gateway classes like `new CardPayment()` or `new UpiPayment()` inside its methods.
  - Instead, `Payment::execute(PaymentGateway* gateway, const string& methodLabel)` depends purely on the abstract `PaymentGateway` interface.
  - The concrete gateway instance is constructed outside (in the app menu or unit test) and passed in via **Dependency Injection** (Method Injection). This completely decouples high-level business logic from low-level payment mechanics and allows inserting `MockPaymentGateway` during automated unit testing without altering production code.

---

## 3. Design Pattern Audit: Strategy Pattern

### 3.1 Pattern Name & Categorization
- **Pattern:** **Strategy Pattern** (Gang of Four Behavioral Pattern).

### 3.2 Where and Why It Is Used in EasyRent
- **Application Area:** Financial settlement in `Payment` and `EasyRentApp`.
- **Participants in EasyRent:**
  1. **Strategy Interface (`PaymentGateway`):** Declares common execution contract `virtual bool processPayment(double amount, string& outTxnId) = 0;`.
  2. **Concrete Strategies:**
     - `CardPayment`: Encapsulates cardholder validation and credit/debit merchant bank simulation.
     - `UpiPayment`: Encapsulates Virtual Payment Address (VPA) verification and mobile PIN authentication.
     - `MockPaymentGateway`: Test double strategy that enables instantaneous headless testing and simulating banking declines.
  3. **Context Class (`Payment`):** Maintains transaction state and invokes `gateway->processPayment(amount, transactionId)` through dynamic polymorphism without knowing which concrete gateway is active.
- **Why Chosen:** Enables peer-to-peer renters to switch between completely different payment algorithms at runtime based on personal preference, without polluting transaction state with giant `if-else` or `switch` blocks.

### 3.3 Genuine Drawback of the Strategy Pattern
- **Drawback:**
  1. **Client Coupling:** The client code (the user menu in `EasyRentApp` or test harness in `test_easyrent.cpp`) must be aware of the differences between concrete strategies in order to select and instantiate the appropriate one.
  2. **Increased Class Overhead:** For simple systems, creating separate classes and interfaces for each minor algorithm variant increases boilerplate and the total number of classes in the codebase.
