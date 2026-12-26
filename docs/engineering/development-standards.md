# C++14 Development Standards

## Language & Build
- Target **C++14** (`-std=c++14`).
- Compile with warnings enabled: `-Wall -Wextra -Wpedantic`.
- Keep dependencies minimal—use the C++14 standard library.

## Architecture & Design
- **Separation of concerns:**
  - `src/models/`: Domain entities (`User`, `Customer`, `Admin`, `BankAccount`, `Transaction`).
  - `src/services/`: Business logic (`Bank`, `ATM`, `AuthenticationService`).
  - `src/storage/`: CSV persistence (`FileStorage`). Keep file I/O separate from business logic.
  - `src/ui/`: Console interaction (`ConsoleUI`).
- Use private data members with controlled public interfaces.
- Avoid unnecessary global state and duplicated business logic.

## Reliability & Security
- Validate all user input and handle invalid input gracefully without crashing.
- Keep financial calculations precise (avoid floating-point rounding bugs where possible).
- **Never** commit real banking credentials, secrets, or personal customer data.
