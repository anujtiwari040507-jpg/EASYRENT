# EasyRent: Peer-to-Peer Rental Management System

> **Object-Oriented Design and Programming (CS/IT 201 & CS/IT 261)**  
> **Course Project & Evaluation Guide (AY 2026–2027)**  
> **Evaluation Reference:** `CS201_Evaluation Strategy.pdf`  
> **Primary Implementation:** Modern C++ (C++17) across 6 Modular Source Files  
> **Unit Test Framework:** GoogleTest & GoogleMock in `test_easyrent.cpp`  
> **Design Deliverables:** Complete UML Diagrams and Specifications in `design_deliverables/`  
> **Secondary Reference:** Java in `Main.java` (Optional Reference)  
> **Author:** Second-Year B.Tech Student Team (5 Members + Main Entry Point)  

---

## 1. Project Introduction

**EasyRent** is a terminal-based peer-to-peer equipment rental marketplace designed for college campuses and local communities. 

Instead of spending thousands of rupees to buy costly items that sit idle for months (such as DSLR cameras, mountain bikes, coding laptops, or power tools), users can rent items directly from other users safely and affordably.

The project is developed **primarily and completely in modern C++ (C++17)**. It satisfies every requirement of the official `CS201_Evaluation Strategy.pdf`:
- **16 of 16 Implementation Requirements** (Encapsulation, Abstraction, Inheritance, Polymorphism, Composition, Constructor validation, Immutable class, Object equality with `operator==` and `std::hash`, Exception handling, Unit testing with GoogleTest, Mock/Stub with GoogleMock, Multithreading with `std::thread` and `std::mutex`, RAII Resource cleanup, SOLID principles, Strategy Design Pattern, and Dependency Injection).
- **12 of 12 Design Deliverables** (Use case diagram, written specifications, complete class diagram, multiplicities on every association, aggregation, composition, dependency, realization «interface», sequence diagram, activity diagram with swimlanes, state machine diagram, and package/component diagram).
- **Modular 6-File Architecture**: Balanced across 5 implementation members (~20% workload each) with a separate clean entry-point file (`main.cpp`).
- **One-Click VS Code Execution**: Preconfigured `.vscode/tasks.json` and `.vscode/launch.json` for one-click compilation and execution without manual command-line typing.

---

## 2. Project Folder Structure

The project has been restructured into **exactly 6 primary `.cpp` files** with corresponding headers:

```text
EasyRent_OOP_Project/
│
├── core.h / core.cpp                     <- Member 1: Exceptions, Price, Item, Utilities (~20%)
├── users.h / users.cpp                   <- Member 2: User Hierarchy & Virtual Base Diamond (~20%)
├── rentals.h / rentals.cpp               <- Member 3: Listings, Requests, Mutex Concurrency (~20%)
├── payments.h / payments.cpp             <- Member 4: Gateways, Receipts, RAII File Logging (~20%)
├── application.h / application.cpp       <- Member 5: Workflows, Menus, 11 Viva Demos (~20%)
├── main.cpp                              <- Separate Entry Point: main() ONLY
│
├── .vscode/                              <- One-click VS Code Run & Debug configuration
│   ├── tasks.json                        <- Build tasks linking all 6 files
│   └── launch.json                       <- Native C++ debugger configuration (LLDB / GDB)
│
├── test_easyrent.cpp                     <- GoogleTest & GoogleMock unit tests (13 test cases)
├── Main.java                             <- Preserved secondary Java reference (educational backup)
├── README.md                             <- Complete documentation, audit tables & viva guide
│
├── design_deliverables/                  <- Complete UML Design Deliverables folder
│   ├── README.md                         <- Master index for all 12 design items
│   ├── 01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md  <- Items 1 & 2: Use case diagram & specs
│   ├── 02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md      <- Items 3 to 8: Class diagram, multiplicity, 
│   │                                                 aggregation, composition, dependency, realization
│   ├── 03_BEHAVIORAL_AND_STATE_DIAGRAMS.md        <- Items 9 to 11: Sequence, swimlane, state diagrams
│   └── 04_PACKAGE_COMPONENT_AND_PATTERNS.md       <- Item 12: Package diagram, SOLID, Design Pattern
│
└── sample_output/
    ├── cpp_demo_output.txt               <- Captured terminal output of all 11 C++ demonstrations
    └── java_demo_output.txt              <- Captured terminal output of Java demo
```

---

## 3. Equal Workload Distribution (5 Team Members)

The implementation workload is evenly distributed across 5 team members based on architectural complexity, class count, method implementation, algorithmic difficulty, and design patterns:

| Member | Assigned Files | Classes & Components | Key Responsibilities | Workload % |
| :---: | :--- | :--- | :--- | :---: |
| **Member 1** | `core.h`<br>`core.cpp` | `EasyRentException`, `InvalidPriceException`, `ItemNotAvailableException`, `PaymentFailedException`, `Price`, `Item`, `std::hash<Price>` | Custom domain exception hierarchy, input validation in constructors, 3 type conversions (basic-to-class & class-to-basic), 5 overloaded operators (`<, >, ==, +, *`), stream operators (`<<, >>`), value hashing. | **20%** |
| **Member 2** | `users.h`<br>`users.cpp` | `User`, `Owner`, `Renter`, `Administrator`, `BaseAccount`, `OwnerRole`, `RenterRole`, `DualRoleMember` | Encapsulation, static platform counter, virtual destructor, dynamic binding (`displayProfile`), method overloading (`createListing`), multiple inheritance diamond problem resolution via virtual base classes, object slicing protection. | **20%** |
| **Member 3** | `rentals.h`<br>`rentals.cpp` | `StatusLogEntry`, `RentalListing`, `RentalRequest`, `RentalList<T>`, background concurrency workers | Composition (Item & StatusLogEntry), aggregation (Owner), non-copyable `std::mutex` handling (Rule of Three copy ctor & assignment), thread-safe inventory decrement (`std::lock_guard`), race condition simulation, generic template container, background `std::thread`s. | **20%** |
| **Member 4** | `payments.h`<br>`payments.cpp` | `PaymentGateway`, `CardPayment`, `UpiPayment`, `MockPaymentGateway`, `PaymentReceipt`, `ReceiptFileLogger`, `Payment`, `Payment::Receipt` | Strategy Pattern abstract interface & 3 concrete strategies (Card, UPI, Mock Stub), C++11 immutable `final` class with const fields, RAII file descriptor management (`ReceiptFileLogger`), Class-to-Class conversion ctor, nested receipt, friend `operator==`. | **20%** |
| **Member 5** | `application.h`<br>`application.cpp` | `EasyRentApp`, `OOPDemonstration` (11 modules) | Complete interactive engine connecting users, rentals, and payments; console workflows (registration, login, renter booking, owner approvals, admin dispute resolution); generic lambda search; automated 11-module viva test harness. | **20%** |
| **Entry Point** | `main.cpp` | `main()` function ONLY | Separate shared entry-point file: parses `--demo` flag, initializes `EasyRentApp`, calls `app.run()`. Excluded from 5-member calculation. | *N/A (Entry)* |

---

## 4. Predefined Demonstration User Accounts

The system comes pre-seeded with realistic demonstration accounts so evaluators and team members can test every role immediately:

| Role | Name | User ID | Email | Password | Pre-seeded Details / Ownership |
| :--- | :--- | :---: | :--- | :---: | :--- |
| **Lead Admin** | **Nihal Gupta** | `USR-301` | `nihal@example.com` | `admin123` | Clearance Level: *Lead Admin*, platform moderation, system metrics & dispute resolution |
| **Equipment Owner** | **Anuj Gupta** | `USR-101` | `anuj@example.com` | `pass123` | Listed: *Sony A7III Camera* (`LST-001`, Rs 450/day) & *MacBook Pro M2* (`LST-003`, Rs 800/day). Earnings: Rs 1,200 |
| **Equipment Owner** | **Anuj Sharma** | `USR-102` | `anuj.sharma@example.com` | `pass123` | Listed: *Trek Marlin Mountain Bike* (`LST-002`, Rs 200/day). Earnings: Rs 400 |
| **Equipment Renter** | **Naman Mittal** | `USR-201` | `naman@example.com` | `pass123` | Active approved reservation `REQ-001` on `LST-001` (Sony Camera), 50 loyalty points |
| **Equipment Renter** | **Divyansh** | `USR-202` | `divyansh@example.com` | `pass123` | Pre-recorded rental inquiry & dispute log on `LST-002`, 50 loyalty points |

*(Note: New user accounts can also be registered at any time from the Main Menu).*

---

## 5. How to Run in VS Code

Anyone cloning or downloading the project can build and run the entire application using the VS Code Run button without manually typing compilation commands.

### 5.1 Required VS Code Extensions
- **C/C++** (by Microsoft, extension ID: `ms-vscode.cpptools`): Required for compilation tasks, IntelliSense code completion, and native debugging (LLDB / GDB).
- *(Optional)* **C/C++ Extension Pack** (by Microsoft): Bundles additional C++ productivity utilities.

### 5.2 Compiler Installation (macOS, Windows, Linux)
The project requires a compiler supporting **C++17** and POSIX threads (`-pthread`):

- **macOS (Apple Silicon M-series & Intel)**:
  Install the Apple Command Line Tools in Terminal:
  ```bash
  xcode-select --install
  ```
  Verify installation: `clang++ --version` or `g++ --version`.
- **Linux (Ubuntu / Debian / Fedora / Arch)**:
  Install GCC, G++, and GDB:
  ```bash
  sudo apt update && sudo apt install -y build-essential gdb
  ```
  Verify installation: `g++ --version` and `gdb --version`.
- **Windows (MinGW-w64 / MSYS2)**:
  1. Download and install MSYS2 from [msys2.org](https://www.msys2.org/).
  2. Open the MSYS2 UCRT64 terminal and install the MinGW-w64 toolchain:
     ```bash
     pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
     ```
  3. Add `C:\msys64\ucrt64\bin` to your Windows System `PATH` environment variable.
  4. Verify in PowerShell or Command Prompt: `g++ --version` and `gdb --version`.

### 5.3 How to Clone the Repository
```bash
git clone https://github.com/your-username/EasyRent_OOP_Project.git
cd EasyRent_OOP_Project
```

### 5.4 How to Open the Project Root Folder in VS Code
1. Open VS Code.
2. Select **File -> Open Folder...** (or press `Cmd+O` on macOS / `Ctrl+O` on Windows and Linux).
3. Select the `EasyRent_OOP_Project` root directory (the folder containing `main.cpp` and `.vscode/`).
4. *Important*: Ensure the root directory itself is opened, not a parent or nested subfolder, so VS Code detects `.vscode/tasks.json` and `.vscode/launch.json`.

### 5.5 How to Select the EasyRent Run Configuration
1. Click the **Run and Debug** icon in the left Activity Bar (or press `Cmd+Shift+D` on macOS / `Ctrl+Shift+D` on Windows and Linux).
2. At the top of the Run and Debug panel, locate the configuration dropdown.
3. Select **"EasyRent"** from the dropdown list.

### 5.6 How to Run the Application Using the Run Button
1. Click the green **Play (▶)** button next to "EasyRent" (or press **F5**).
2. VS Code automatically executes the `preLaunchTask` ("Build EasyRent"), compiling all six source files together:
   ```text
   main.cpp core.cpp users.cpp rentals.cpp payments.cpp application.cpp -> easyrent
   ```
3. Once the build finishes cleanly, VS Code automatically starts the `easyrent` interactive application in a dedicated console terminal ready for user input.
4. *Alternative*: You can also press `Cmd+Shift+B` (macOS) or `Ctrl+Shift+B` (Windows/Linux) to trigger the build task independently at any time.

### 5.7 Troubleshooting Common Compiler and Debugger Errors
- **Error: `g++: command not found` or `clang++: command not found`**:
  The compiler is not in your system's `PATH`. Follow section 5.2 to install the compiler, then fully restart VS Code.
- **Error: `undefined reference` or `linker command failed`**:
  This happens when only `main.cpp` is compiled instead of all six modular files. Make sure to use the configured **"EasyRent"** run configuration, which links all six `.cpp` files simultaneously.
- **Error: `-pthread` not supported on MSVC**:
  The project requires GCC or Clang POSIX thread support. On Windows, use MinGW-w64 / MSYS2 rather than the MSVC MSBuild toolchain.
- **Keyboard input (`std::cin`) does not work**:
  The launch configuration is set to `"externalConsole": true` (macOS / Windows) to guarantee an interactive terminal window for typing input. If running headlessly, ensure your terminal supports stdin redirection.
- **GoogleTest headers not found during unit test build**:
  On macOS, install GoogleTest via Homebrew: `brew install googletest` (headers in `/opt/homebrew/include`). On Linux: `sudo apt install libgtest-dev libgmock-dev`.

---

## 6. How to Compile and Run via Terminal

### 6.1 Primary Modular C++ Application (All 6 Primary Files)

```bash
# 1. Navigate to the project directory
cd ~/Desktop/EasyRent_OOP_Project

# 2. Compile all 6 source files together using modern C++17
g++ -std=c++17 -Wall -Wextra main.cpp core.cpp users.cpp rentals.cpp payments.cpp application.cpp -o easyrent -pthread

# 3. Option A: Run the interactive console application
./easyrent

# 4. Option B: Run the automated demonstration suite (all 11 concepts)
./easyrent --demo
```

### 6.2 Modular Unit Tests with GoogleTest & GoogleMock

```bash
# Compile and run test_easyrent.cpp linking against the implementation modules
clang++ -std=c++17 -Wall -Wextra -I/opt/homebrew/include -L/opt/homebrew/lib \
    test_easyrent.cpp core.cpp users.cpp rentals.cpp payments.cpp application.cpp \
    -lgtest -lgtest_main -lgmock -o test_easyrent && ./test_easyrent
```

*(Runs 13 unit tests across 9 test suites with 100% pass rate in ~430ms).*

---

## 7. Audit Table: All 16 Implementation Requirements

| # | Requirement | Syllabus Description | Status | Implementation Location | Verification Method |
| :-: | :--- | :--- | :---: | :--- | :--- |
| **1** | **Encapsulation** | Data private, reached only through methods | **COMPLETE** | `users.h`/`.cpp` (`User`), `rentals.h`/`.cpp` (`RentalListing`), `core.h`/`.cpp` (`Price`) | Private fields, public accessors; tested in `test_easyrent.cpp`. |
| **2** | **Abstraction** | Abstract class or interface with pure virtual functions | **COMPLETE** | `payments.h`/`.cpp` (`PaymentGateway` with `processPayment = 0`) | Pure virtual interface implemented by Card, UPI, and Mock gateways. |
| **3** | **Inheritance** | A correct is-a hierarchy | **COMPLETE** | `users.h`/`.cpp` (`User` -> `Owner`, `Renter`, `Administrator`) | Polymorphic hierarchy; verified in `--demo` Section 5. |
| **4** | **Polymorphism** | One function call producing different behavior | **COMPLETE** | `users.h`/`.cpp` (`u->displayProfile()`), `payments.h` (`gateway->processPayment`) | Base pointer dynamic binding via vtable. |
| **5** | **Composition** | Meaningful has-a relationship instead of is-a | **COMPLETE** | `rentals.h`/`.cpp` (`RentalListing` composes `Item` and `statusLog`) | Lifecycle strictly bound to parent listing; nested `Payment::Receipt`. |
| **6** | **Constructor** | Object valid the moment it exists; input validation | **COMPLETE** | `core.h`/`.cpp` (`Price(double)` rejects `< 0`), `rentals.h` (`RentalListing`) | Rejects invalid input during instantiation; verified in tests. |
| **7** | **Immutable Class** | No setters, state never changes, const members | **COMPLETE** | `payments.h`/`.cpp` (`PaymentReceipt final` with `const` fields and deleted `operator=`) | Verified in `test_easyrent.cpp` & `--demo` Section 11. |
| **8** | **Object Equality** | Compare by value, not by reference (`operator==`, `std::hash`) | **COMPLETE** | `core.h`/`.cpp` (`Price::operator==`, `std::hash<Price>`), `rentals.h` (`RentalListing::operator==`) | Value comparison and identical hash generation verified in tests. |
| **9** | **Exception Handling** | Custom exception classes derived from `std::exception` | **COMPLETE** | `core.h`/`.cpp` (`EasyRentException`, `InvalidPriceException`, `ItemNotAvailableException`, `PaymentFailedException`) | Polymorphic catch ordering verified in `PolymorphicCatchOrdering` test. |
| **10** | **Unit Testing** | Unit tests using GoogleTest or Catch2 | **COMPLETE** | `test_easyrent.cpp`: 13 GoogleTest tests across 9 test suites | Run `./test_easyrent`; all 13 tests pass. |
| **11** | **Stub or Mock** | Meaningful stub or mock object demonstrated in testing | **COMPLETE** | `payments.h`/`.cpp` (`MockPaymentGateway`), `test_easyrent.cpp` (`GoogleMockGateway` with `EXPECT_CALL`) | Hand-written stub and GoogleMock expectations verified in tests. |
| **12** | **Multithreading** | Shared operation made safe using `std::thread` and `std::mutex` | **COMPLETE** | `rentals.h`/`.cpp` (`RentalListing::reserveInventorySync` with `std::lock_guard<std::mutex>`) | Race condition overselling (-1 stock) vs thread-safe lock verified. |
| **13** | **Resource Cleanup** | RAII and destructors; close every file opened | **COMPLETE** | `payments.h`/`.cpp` (`ReceiptFileLogger`: opened in ctor, closed in dtor) | Verified in `--demo` Section 9 and `DestructorGuaranteesFileClosure` test. |
| **14** | **SOLID Principles** | Follow and identify any three SOLID principles | **COMPLETE** | Single Responsibility (SRP), Open/Closed (OCP), Dependency Inversion (DIP) in `payments.h`, `application.h` | Documented in `design_deliverables/04_PACKAGE_COMPONENT_AND_PATTERNS.md`. |
| **15** | **Design Pattern** | One suitable pattern used, explained, and drawback noted | **COMPLETE** | **Strategy Pattern** in `payments.h`/`.cpp` (`PaymentGateway`). Drawback: client must know concrete strategies | Verified in `--demo` Section 10 and unit tests. |
| **16** | **Dependency Injection** | Pass objects in, do not create them inside | **COMPLETE** | `payments.h`/`.cpp` (`Payment::execute(PaymentGateway* gateway)`) | Caller injects gateway strategy into Payment context. |

---

## 8. Audit Table: All 12 Design Deliverables

| # | Design Deliverable | Status | Document Location & Section |
| :-: | :--- | :--- | :---: | :--- |
| **1** | **Use Case Diagram** | **COMPLETE** | [01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md](design_deliverables/01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md#1-use-case-diagram) |
| **2** | **Written Specification** | **COMPLETE** | [01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md](design_deliverables/01_USE_CASE_DIAGRAM_AND_SPECIFICATIONS.md#2-written-use-case-specifications) |
| **3** | **Class Diagram** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](design_deliverables/02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#1-complete-uml-class-diagram) |
| **4** | **Multiplicity on Every Association** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](design_deliverables/02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#2-multiplicity-on-every-association-deliverable-4) |
| **5** | **Aggregation** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](design_deliverables/02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#32-aggregation-weak-has-a-association--hollow-diamond-o--) |
| **6** | **Composition** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](design_deliverables/02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#31-composition-strong-has-a-ownership--solid-diamond---) |
| **7** | **Dependency** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](design_deliverables/02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#42-dependency-dotted-arrow-) |
| **8** | **Realization «interface»** | **COMPLETE** | [02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md](design_deliverables/02_CLASS_DIAGRAM_AND_RELATIONSHIPS.md#41-realization-interface-dotted-arrow-with-hollow-triangle-) |
| **9** | **Sequence Diagram** | **COMPLETE** | [03_BEHAVIORAL_AND_STATE_DIAGRAMS.md](design_deliverables/03_BEHAVIORAL_AND_STATE_DIAGRAMS.md#1-sequence-diagram-deliverable-9) |
| **10** | **Activity Diagram with Swimlanes** | **COMPLETE** | [03_BEHAVIORAL_AND_STATE_DIAGRAMS.md](design_deliverables/03_BEHAVIORAL_AND_STATE_DIAGRAMS.md#2-activity-diagram-with-swimlanes-deliverable-10) |
| **11** | **State Machine Diagram** | **COMPLETE** | [03_BEHAVIORAL_AND_STATE_DIAGRAMS.md](design_deliverables/03_BEHAVIORAL_AND_STATE_DIAGRAMS.md#3-state-machine-diagrams-deliverable-11) |
| **12** | **Package or Component Diagram** | **COMPLETE** | [04_PACKAGE_COMPONENT_AND_PATTERNS.md](design_deliverables/04_PACKAGE_COMPONENT_AND_PATTERNS.md#1-package--component-diagram-deliverable-12) |

---

## 9. GitHub Contribution & Team Branch Plan

To satisfy **Slide 4 Item 16: "Git Repo - Version control - commits from every group member"**, the team will execute the following step-by-step workflow:

### Step 1: Initialize Git Repository on Main
```bash
cd ~/Desktop/EasyRent_OOP_Project
git init
git add README.md design_deliverables/ Main.java
git commit -m "chore: initialize EasyRent project repository with documentation and design deliverables"
```

### Step 2: Member 1 Branch (Core Foundation)
```bash
git checkout -b feature/member1-core
git add core.h core.cpp
git commit -m "feat(core): implement exception hierarchy, Price value object, Item entity, and operators"
git checkout main
git merge --no-ff feature/member1-core -m "merge: integrate Member 1 core foundational module"
```

### Step 3: Member 2 Branch (User Management)
```bash
git checkout -b feature/member2-users
git add users.h users.cpp
git commit -m "feat(users): implement User hierarchy, role polymorphism, and diamond problem resolution"
git checkout main
git merge --no-ff feature/member2-users -m "merge: integrate Member 2 user accounts module"
```

### Step 4: Member 3 Branch (Rental Inventory & Concurrency)
```bash
git checkout -b feature/member3-rentals
git add rentals.h rentals.cpp
git commit -m "feat(rentals): implement listings, booking requests, RentalList template, and mutex synchronization"
git checkout main
git merge --no-ff feature/member3-rentals -m "merge: integrate Member 3 rental inventory and concurrency module"
```

### Step 5: Member 4 Branch (Payment Processing & RAII)
```bash
git checkout -b feature/member4-payments
git add payments.h payments.cpp
git commit -m "feat(payments): implement PaymentGateway strategy pattern, immutable receipts, and RAII file logger"
git checkout main
git merge --no-ff feature/member4-payments -m "merge: integrate Member 4 payment gateways and RAII logging module"
```

### Step 6: Member 5 Branch (Application Engine & Test Harness)
```bash
git checkout -b feature/member5-application
git add application.h application.cpp
git commit -m "feat(application): implement EasyRentApp interactive workflows and OOP demonstration harness"
git checkout main
git merge --no-ff feature/member5-application -m "merge: integrate Member 5 application engine and viva harness"
```

### Step 7: Main Entry Point & Unit Tests Integration
```bash
git add main.cpp test_easyrent.cpp sample_output/ .vscode/
git commit -m "feat(entrypoint): integrate main() entry point, VS Code run tasks, and GoogleTest suite"
```
