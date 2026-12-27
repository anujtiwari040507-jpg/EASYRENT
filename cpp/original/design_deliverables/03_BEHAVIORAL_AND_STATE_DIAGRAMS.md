# Deliverables 9, 10 & 11: Behavioral, Interaction & State Diagrams

> **Course:** CS/IT 201 (Theory) & CS/IT 261 (Laboratory) — Object-Oriented Design and Programming  
> **Evaluation Deliverable:** Design Items 9, 10 & 11 (Sequence Diagram, Activity Diagram with Swimlanes, State Machine Diagram)  
> **Implementation Target:** Modern C++ (`main.cpp`)

---

## 1. Sequence Diagram (Deliverable 9)

The following sequence diagram details the complete runtime message flow for an end-to-end rental lifecycle:
1. Renter submits booking request.
2. Owner reviews and approves request.
3. Renter initiates payment via Injected Gateway (Strategy Pattern).
4. System executes mutual exclusion inventory lock (`std::lock_guard<std::mutex>`).
5. Immutable receipt is generated and appended to disk via RAII (`ReceiptFileLogger`).

```mermaid
sequenceDiagram
    autonumber
    actor Renter as Renter (User)
    actor Owner as Owner (User)
    participant App as EasyRentApp
    participant Req as req: RentalRequest
    participant Pay as pay: Payment
    participant Gateway as gateway: PaymentGateway
    participant Listing as listing: RentalListing
    participant Mutex as listingMutex: std::mutex
    participant RAII as logger: ReceiptFileLogger

    Note over Renter, App: Phase 1: Booking Request
    Renter->>App: requestBooking(listingId, dates, days)
    App->>Listing: isAvailable()
    Listing-->>App: true (availableStock > 0)
    App->>Req: RentalRequest(reqId, renterId, listingId, dates, days, rate)
    Req-->>App: created (Status: Pending)

    Note over Owner, App: Phase 2: Owner Review & Approval
    Owner->>App: approveBooking(requestId)
    App->>Req: setStatus("Approved")
    Req-->>App: status updated to Approved

    Note over Renter, Pay: Phase 3: Payment Settlement via Injected Strategy
    Renter->>App: settlePayment(requestId, choice=UPI)
    App->>Pay: Payment(req) [Class-to-Class Conversion]
    App->>Gateway: new UpiPayment(upiId)
    App->>Pay: execute(gateway, "UPI") [Dependency Injection]
    Pay->>Gateway: processPayment(amount, outTxnId)
    Gateway-->>Pay: true, outTxnId = "TXN-UPI-12345"
    Pay-->>App: status updated to Completed

    Note over App, Mutex: Phase 4: Thread-Safe Inventory Reservation
    App->>Listing: reserveInventorySync(1, renterName)
    activate Listing
    Listing->>Mutex: lock() [std::lock_guard]
    activate Mutex
    Note over Listing, Mutex: Critical Section: Atomic Stock Check & Decrement
    Listing->>Listing: availableStock-- (Stock: 1 -> 0)
    Listing->>Listing: status = "Booked"
    Listing->>Mutex: unlock() [RAII scope exit]
    deactivate Mutex
    deactivate Listing

    Note over App, RAII: Phase 5: Immutable Receipt & RAII Resource Cleanup
    Pay->>App: generateOfficialReceipt()
    App->>RAII: ReceiptFileLogger("easyrent_audit.log") [RAII Open]
    activate RAII
    App->>RAII: logReceipt(receipt)
    Note over RAII: Appending audit record to disk stream...
    App->>RAII: ~ReceiptFileLogger() [RAII Close on Scope Exit]
    deactivate RAII
    App-->>Renter: Display Official Immutable Payment Receipt
```

---

## 2. Activity Diagram with Swimlanes (Deliverable 10)

This swimlane activity diagram models the parallel workflows and synchronization across four distinct participants: **Renter**, **EasyRent System**, **Owner**, and **Payment Gateway**.

```mermaid
flowchart TD
    %% Swimlane 1: Renter
    subgraph Swimlane_Renter ["Renter Swimlane"]
        R_Start(["Start"]) --> R_Browse["Browse Catalog & Search Items"]
        R_Browse --> R_Select["Select Equipment & Input Rental Dates"]
        R_Select --> R_Submit["Submit Booking Request"]
        R_Wait["Wait for Owner Response"]
        R_PayPrompt{"Is Request Approved?"}
        R_ChooseGW["Select Payment Method (Card / UPI / Mock)"]
        R_InputCreds["Input Payment Credentials"]
        R_ViewReceipt["Receive & View Immutable Receipt"]
        R_End(["End"])
    end

    %% Swimlane 2: Owner
    subgraph Swimlane_Owner ["Owner Swimlane"]
        O_Notify["Receive Incoming Booking Notification"]
        O_Review{"Review Renter & Dates: Approve?"}
        O_Approve["Set Request Status = Approved"]
        O_Reject["Set Request Status = Rejected"]
        O_Credit["Receive Rental Earnings in Balance"]
    end

    %% Swimlane 3: EasyRent System
    subgraph Swimlane_System ["EasyRent System (Core)"]
        S_CreateReq["Instantiate RentalRequest (Status: Pending)"]
        S_UpdateRej["Update Request: Rejected"]
        S_InjectGW["Inject Selected PaymentGateway into Payment Context"]
        S_AcquireLock["Acquire std::lock_guard on listingMutex"]
        S_DecrStock["Decrement availableStock (1 -> 0)"]
        S_ReleaseLock["Release listingMutex (RAII exit)"]
        S_GenReceipt["Instantiate Immutable PaymentReceipt"]
        S_RAIILog["Open File, Append Log, Destruct & Close Stream (RAII)"]
    end

    %% Swimlane 4: Payment Gateway
    subgraph Swimlane_Gateway ["Payment Gateway Strategy"]
        GW_Authorize{"Validate Syntax & Authorize Bank Debit?"}
        GW_Success["Generate TXN Reference ID & Return true"]
        GW_Fail["Throw PaymentFailedException & Return false"]
    end

    %% Cross-Swimlane Connections
    R_Submit --> S_CreateReq
    S_CreateReq --> O_Notify
    O_Notify --> O_Review
    O_Review -->|No| O_Reject
    O_Reject --> S_UpdateRej
    S_UpdateRej --> R_Wait

    O_Review -->|Yes| O_Approve
    O_Approve --> R_Wait
    R_Wait --> R_PayPrompt
    R_PayPrompt -->|Approved| R_ChooseGW
    R_PayPrompt -->|Rejected| R_End

    R_ChooseGW --> R_InputCreds
    R_InputCreds --> S_InjectGW
    S_InjectGW --> GW_Authorize

    GW_Authorize -->|Valid| GW_Success
    GW_Authorize -->|Invalid| GW_Fail
    GW_Fail --> R_ChooseGW

    GW_Success --> S_AcquireLock
    S_AcquireLock --> S_DecrStock
    S_DecrStock --> S_ReleaseLock
    S_ReleaseLock --> O_Credit
    S_ReleaseLock --> S_GenReceipt
    S_GenReceipt --> S_RAIILog
    S_RAIILog --> R_ViewReceipt
    R_ViewReceipt --> R_End
```

---

## 3. State Machine Diagrams (Deliverable 11)

The EasyRent system governs two primary domain entities whose state transitions are strictly controlled: `RentalRequest` and `RentalListing`.

### 3.1 State Machine: RentalRequest Lifecycle

```mermaid
stateDiagram-v2
    [*] --> Pending : Renter submits booking request (days >= 1, valid stock)
    
    Pending --> Approved : Owner approves booking
    Pending --> Rejected : Owner rejects booking
    
    Rejected --> [*] : Request terminated
    
    Approved --> Paid : Payment succeeds via Injected Gateway & Mutex decrements stock
    Approved --> PaymentFailed : Gateway declines transaction or throws PaymentFailedException
    
    PaymentFailed --> Approved : Renter retries with valid credentials or alternative gateway
    PaymentFailed --> Cancelled : Booking window expires or user cancels
    
    Paid --> Completed : Equipment returned safely at rental conclusion
    Paid --> Disputed : Damage or late return reported to Administrator
    
    Disputed --> Completed : Admin resolves dispute and logs resolution
    Cancelled --> [*]
    Completed --> [*]
```

### 3.2 State Machine: RentalListing Lifecycle

```mermaid
stateDiagram-v2
    [*] --> Draft : Owner enters item details
    
    Draft --> Active : Constructor validates Price > 0 and stock > 0
    Draft --> Discarded : Constructor throws InvalidPriceException
    
    Active --> Active : Price updated by Owner / Booking cancelled
    Active --> Booked : Thread-safe reservation reserves last stock (availableQuantity == 0)
    
    Booked --> Active : Equipment returned and inspected (stock replenished)
    Active --> Deactivated : Owner removes listing OR Administrator moderates listing
    Booked --> Deactivated : Administrator deactivates listing due to dispute
    
    Deactivated --> [*]
    Discarded --> [*]
```
