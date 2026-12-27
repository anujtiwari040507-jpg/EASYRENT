# EasyRent: Design Deliverables Master Index

> **Course:** CS/IT 201 (Theory) & CS/IT 261 (Laboratory) — Object-Oriented Design and Programming  
> **Evaluation Reference:** `CS201_Evaluation Strategy.pdf` (Slide 3: 12 Design Items Ticked on the Last Day)  
> **Implementation Target:** Modern C++ (`main.cpp`)

---

## Complete Audit of All 12 Design Deliverables

The table below catalogs every single design requirement from Slide 3 of the official evaluation document, its verification status, and its exact document location:

| # | Design Deliverable Item | Status | Document Location & Section | C++ Implementation Mapping |
| :-: | :--- | :---: | :--- | :--- |
| **1** | **Use Case Diagram** | **COMPLETE** | [01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md](01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md#1-use-case-diagram) | Maps actors (`Renter`, `Owner`, `Administrator`, `PaymentGateway`) to 10 system use cases. |
| **2** | **Written Specification** | **COMPLETE** | [01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md](01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md#2-written-use-case-specifications) | 5 comprehensive use case specs with Preconditions, Main Flow, Alternatives, and Postconditions. |
| **3** | **Class Diagram** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#1-complete-uml-class-diagram) | Complete UML diagram capturing all 15+ C++ classes, attributes, methods, and relationships. |
| **4** | **Multiplicity on Every Association** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#2-multiplicity-on-every-association-deliverable-4) | Association table documenting exact multiplicities (`1` to `0..*`, `1` to `1`, `0..1` to `1`) matching C++ member variables. |
| **5** | **Aggregation** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#32-aggregation-weak-has-a-association--hollow-diamond-o--) | Documents independent existence of `Owner` relative to `RentalListing`, and `RentalListing`/`Renter` relative to `RentalRequest`. |
| **6** | **Composition** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#31-composition-strong-has-a-ownership--solid-diamond---) | Documents strict lifecycle binding of `Item` inside `RentalListing`, `vector<StatusLogEntry>` inside `RentalListing`, and `Payment::Receipt` inside `Payment`. |
| **7** | **Dependency** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#42-dependency-dotted-arrow-) | Documents dependency injection in `Payment::execute(PaymentGateway*)` and file logging in `ReceiptFileLogger::logReceipt(const PaymentReceipt&)`. |
| **8** | **Realization «interface»** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#41-realization-interface-dotted-arrow-with-hollow-triangle-) | Documents `CardPayment`, `UpiPayment`, and `MockPaymentGateway` realizing pure virtual interface `PaymentGateway`. |
| **9** | **Sequence Diagram** | **COMPLETE** | [03_BEHAVIORAL_AND_STATE_DIAGRAMS.md](03_BEHAVIORAL_AND_STATE_DIAGRAMS.md#1-sequence-diagram-deliverable-9) | End-to-end message flow: Request -> Approval -> Payment Strategy -> Mutex Inventory Lock -> RAII Receipt File Logging. |
| **10** | **Activity Diagram with Swimlanes** | **COMPLETE** | [03_BEHAVIORAL_AND_STATE_DIAGRAMS.md](03_BEHAVIORAL_AND_STATE_DIAGRAMS.md#2-activity-diagram-with-swimlanes-deliverable-10) | 4 synchronized swimlanes: Renter, EasyRent System, Owner, and Payment Gateway with decision nodes. |
| **11** | **State Machine Diagram** | **COMPLETE** | [03_BEHAVIORAL_AND_STATE_DIAGRAMS.md](03_BEHAVIORAL_AND_STATE_DIAGRAMS.md#3-state-machine-diagrams-deliverable-11) | State transition lifecycles for both `RentalRequest` (`Pending` -> `Approved` / `Rejected` -> `Paid`) and `RentalListing` (`Draft` -> `Active` -> `Booked` -> `Deactivated`). |
| **12** | **Package or Component Diagram** | **COMPLETE** | [04_PACKAGE_COMPONENT_AND_PATTERNS.md](04_PACKAGE_COMPONENT_AND_PATTERNS.md#1-package--component-diagram-deliverable-12) | 5 architectural packages: `UI_Presentation`, `UserManagement`, `CatalogInventory`, `BookingRental`, `PaymentBilling`, `InfrastructureSecurity`. |

---

## Additional Documented Topics
- **SOLID Principles:** Detailed audit of Single Responsibility (SRP), Open/Closed (OCP), and Dependency Inversion (DIP) in [04_PACKAGE_COMPONENT_AND_PATTERNS.md](04_PACKAGE_COMPONENT_AND_PATTERNS.md#2-solid-principles-audit).
- **Design Pattern:** Detailed analysis of the **Strategy Pattern**, its participants, and its genuine drawbacks in [04_PACKAGE_COMPONENT_AND_PATTERNS.md](04_PACKAGE_COMPONENT_AND_PATTERNS.md#3-design-pattern-audit-strategy-pattern).
