# Deliverable 1 & 2: Use Case Diagram and Written Specifications

> **Course:** CS/IT 201 (Theory) & CS/IT 261 (Laboratory) — Object-Oriented Design and Programming  
> **Evaluation Deliverable:** Design Items 1 & 2 (Use Case Diagram & Written Specifications)  
> **Implementation Target:** Modern C++ (`main.cpp`)

---

## 1. Use Case Diagram

The following diagram illustrates the interactions between the system actors (`Renter`, `Owner`, `Administrator`, and the external/simulated `PaymentGateway`) and the functional capabilities provided by the EasyRent platform.

```mermaid
flowchart TD
    %% Actors
    Renter(["fa:fa-user Renter"])
    Owner(["fa:fa-user-tie Owner"])
    Admin(["fa:fa-user-shield Administrator"])
    Gateway(["fa:fa-credit-card Payment Gateway"])

    subgraph EasyRentSystem ["EasyRent Peer-to-Peer Platform"]
        UC1(["UC-01: Register & Authenticate"])
        UC2(["UC-02: Browse & Search Listings"])
        UC3(["UC-03: Create Rental Listing"])
        UC4(["UC-04: Submit Booking Request"])
        UC5(["UC-05: Review & Approve/Reject Booking"])
        UC6(["UC-06: Settle Payment (Strategy Pattern)"])
        UC7(["UC-07: Synchronize Inventory (Mutex Lock)"])
        UC8(["UC-08: Log Receipt via RAII"])
        UC9(["UC-09: Moderate Listings & Settle Disputes"])
        UC10(["UC-10: Generate System Metric Audits"])
    end

    %% Renter Interactions
    Renter --> UC1
    Renter --> UC2
    Renter --> UC4
    Renter --> UC6

    %% Owner Interactions
    Owner --> UC1
    Owner --> UC3
    Owner --> UC5

    %% Admin Interactions
    Admin --> UC1
    Admin --> UC9
    Admin --> UC10

    %% System and Sub-system Extensions / Includes
    UC6 -.->|<<includes>>| Gateway
    UC6 -.->|<<includes>>| UC7
    UC6 -.->|<<includes>>| UC8
```

---

## 2. Written Use Case Specifications

### Use Case 1: UC-02 — Browse and Search Available Equipment Listings
- **Primary Actor:** Renter (or Guest User)
- **Preconditions:** System catalog contains at least one active rental listing.
- **Trigger:** Renter selects menu option to browse or search listings.
- **Main Success Scenario:**
  1. The user selects "Browse Rental Items" or enters a keyword query (e.g., `"Camera"` or `"Electronics"`).
  2. The system executes the generic template search algorithm `searchCollection(listings, predicate)`.
  3. The system filters listings where `availableQuantity > 0` and status is `"Active"`.
  4. The system formats and prints listing cards using overloaded stream insertion operator (`operator<<`).
  5. The renter reviews daily rental rates, owner ID, stock availability, and location.
- **Alternative Flows:**
  - *2a. No matches found:* System displays `"Found 0 match(es)"` and returns to the renter menu.
- **Postconditions:** Available listings are displayed without modifying system state.

---

### Use Case 2: UC-03 — Create and Publish Rental Listing
- **Primary Actor:** Equipment Owner
- **Preconditions:** Owner is successfully authenticated (`isLoggedIn == true`).
- **Trigger:** Owner selects "Add Equipment Listing".
- **Main Success Scenario:**
  1. Owner enters item category (e.g. `"Photography"`), item name (`"Sony A7 IV"`), and brief description.
  2. System instantiates an `Item` object with validated strings.
  3. Owner specifies daily rental price (numeric `double`) and available stock quantity.
  4. System invokes constructor `Price(rawAmount)`. If `rawAmount < 0.0`, constructor rejects input immediately.
  5. System generates unique listing ID (`LST-00X`) and instantiates `RentalListing`.
  6. The listing automatically creates its initial `StatusLogEntry` composition record timestamped with current time.
  7. Listing is stored into `RentalList<RentalListing>` and owner's listing count is incremented.
- **Alternative Flows:**
  - *4a. Negative or Zero Daily Price:* System throws `InvalidPriceException`. The exception handler displays error code `ERR_INVALID_PRICE`, and the listing is discarded.
- **Postconditions:** An active rental listing is added to the marketplace inventory.

---

### Use Case 3: UC-04 — Submit Rental Booking Request
- **Primary Actor:** Renter
- **Preconditions:** Renter is logged in; requested listing ID exists with `availableQuantity >= 1`.
- **Trigger:** Renter chooses "Request a Booking" and enters listing ID.
- **Main Success Scenario:**
  1. Renter inputs target Listing ID (`LST-001`).
  2. System checks `listing->isAvailable()`.
  3. Renter inputs start date (`YYYY-MM-DD`), end date, and total rental days (`days > 0`).
  4. System computes total booking amount: `totalAmount = days * dailyRate`.
  5. System creates `RentalRequest` with unique ID (`REQ-00X`) and initial status `"Pending"`.
  6. Request is added to the global request collection `requests`.
- **Alternative Flows:**
  - *2a. Listing not found or stock exhausted:* System throws `ItemNotAvailableException`. Renter is informed item cannot be booked.
  - *3a. Invalid duration (days <= 0):* System throws `EasyRentException("Rental duration must be at least 1 day", "ERR_INVALID_DAYS")`.
- **Postconditions:** Booking request is placed in pending queue awaiting owner decision.

---

### Use Case 4: UC-05 — Review and Approve Booking Request
- **Primary Actor:** Equipment Owner
- **Preconditions:** At least one `RentalRequest` targeting the owner's listings exists with status `"Pending"`.
- **Trigger:** Owner selects "View Booking Requests".
- **Main Success Scenario:**
  1. System iterates through `requests` and filters requests matching the logged-in owner's listings.
  2. Owner selects a specific request (`REQ-002`) and chooses "Approve".
  3. System updates request status to `"Approved"`.
  4. Notification worker thread logs approval event.
- **Alternative Flows:**
  - *2a. Owner rejects request:* Status is updated to `"Rejected"`. Renter cannot proceed to payment.
- **Postconditions:** Request status transitions to `"Approved"`, enabling the renter to initiate payment.

---

### Use Case 5: UC-06 — Settle Payment (Strategy Pattern & Dependency Injection)
- **Primary Actor:** Renter
- **Preconditions:** Request status is `"Approved"`; renter is authenticated.
- **Trigger:** Renter selects "Make Payment" and chooses approved request.
- **Main Success Scenario:**
  1. System converts `RentalRequest` into `Payment` transaction object using Class-to-Class conversion constructor.
  2. System prompts renter to select payment method:
     - Choice 1: Credit/Debit Card (`CardPayment`)
     - Choice 2: Instant UPI (`UpiPayment`)
     - Choice 3: Automated Mock Stub (`MockPaymentGateway`)
  3. System instantiates chosen concrete strategy and injects it into `payment.execute(gateway, label)`.
  4. Concrete gateway executes `processPayment(amount, txnId)`.
  5. Upon authorization, payment status updates to `"Completed"`, and request status updates to `"Paid"`.
  6. System triggers thread-safe inventory decrement: `listing->reserveInventorySync(1, renterName)`.
  7. System generates an immutable `PaymentReceipt final` object and displays it.
  8. System instantiates `ReceiptFileLogger` (RAII) and appends receipt audit record to `easyrent_audit.log`.
  9. Allocated gateway memory is safely freed.
- **Alternative Flows:**
  - *4a. Gateway declines transaction or syntax error:* Gateway returns `false`. System throws `PaymentFailedException`. Payment status becomes `"Failed"`. Inventory is not decremented.
  - *6a. Inventory race condition:* If stock is exhausted before lock acquisition, `reserveInventorySync` throws `ItemNotAvailableException`. Transaction is aborted.
- **Postconditions:** Payment is finalized, receipt is issued and persisted to disk via RAII, inventory stock is decremented by 1, and owner's earnings are credited.
