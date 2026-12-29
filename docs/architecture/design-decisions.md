# Design Decisions & UML Notes (ATM-30)

## 1. Small C++14 Adjustments to the Class Diagram
The shared `.h` files match [class-diagram.pdf](../uml/class/class-diagram.pdf), with only minimal C++14 additions required to compile and link:
- **Placeholder replacement:** Replaced empty demonstration files (`BankAccount`, `AuthenticationService`, `FileStorage`, `ConsoleUI`) with the approved Class Diagram classes (`Account`, `Card`, `FileManager`, `ATMSystem`).
- **Virtual destructor & constructors:** Added `virtual ~User() = default;` (required for an abstract C++ base class) and constructors across `User`, `Customer`, `Admin`, `Card`, `Account`, `Transaction`, `ATM`, `FileManager`, and `ATMSystem`.
- **Pass by reference in `FileManager`:** `load(Bank& bank, ATM& atm)` and `save(const Bank& bank, const ATM& atm)` take references instead of values so `load` populates live objects and `save` avoids copies.
- **Minimal private-field accessors:** Added `Account::getAccountNumber()`, `Account::getCard()`, `Card::getCardNumber()`, and `Transaction` getters so `Bank` and `ATMSystem` can look up and inspect records without breaking private encapsulation.
- **Non-silent `TODO` stubs:** Unimplemented methods throw `std::logic_error("TODO ...")` instead of silently returning `false`, `""`, or `nullptr`; feature owners replace these stubs with normal return logic when implementing their tasks.

## 2. Unresolved UML / Interface Decisions for Team Agreement
1. **`Bank::createCustomer` parameters (`UC11`):** Class Diagram defines `createCustomer(name, initialPin)`, whereas `UC11` also collects initial balance and optional custom account/card numbers.
2. **`FileManager` data access & error reporting (`NFR04`, `NFR05`):** `FileManager::load`/`save` and `ATM::refill` return `void` in the UML, and `Bank`/`ATM` have no persistence setters/getters or `lastError` accessors yet. Agree whether to add `bool` returns, `getLastError()`, or `friend`/loader methods.
3. **Customer operations from `ATMSystem`:** Class Diagram exposes `deposit`, `transfer`, and `getMiniStatement` on `Bank`, while `ATM` only exposes `login`, `logout`, `withdraw`, `refill`, `getCash`, `printReceipt`. Agree whether `ATMSystem` calls `Bank` directly (using an active account/card lookup) or routes through `ATM`.
4. **Behavioral UML conflicts:**
   - `Deposit_Activity_Diagram` adds deposits to ATM cash, whereas `UC04` and the Class Diagram do not.
   - Sequence diagrams auto-logout (`ejectCard()`) after one withdrawal/transfer, whereas `UC01`/`UC09` keep the customer in the menu until explicit logout.
   - `withdraw_Activity_Diagram` writes `"remove amount from daily withdraw amount"` where adding to `withdrawnToday` is intended.
