# Domain Models (`src/models/`)

See [docs/TEAM-WORK.md](../../docs/TEAM-WORK.md) and Jira for live statuses and assignments.

| Class | Represents & Owns | Depends On | Primary Jira Tasks |
| :--- | :--- | :--- | :--- |
| `User` | Abstract base user (`id`, `name`, pure virtual `getRole()`) | — | `ATM-30` (Abdelrahman) |
| `Customer` | Bank customer linked to an account (`accountNumber`) | `User` | `ATM-22` (Mohamed) |
| `Admin` | Bank admin (`username`, `password`, `authenticate`) | `User` | `ATM-21` (Eyad) |
| `Card` | Bank card (`cardNumber`, `pin`, `failedAttempts`, `blocked`) | — | `ATM-21` (Eyad), `ATM-22` (Mohamed) |
| `Account` | Customer account (`accountNumber`, `balance`, 1:1 `Card`, daily withdrawal limit) | `Card` | `ATM-23` (Ola), `ATM-24`/`ATM-25` (Ahmed), `ATM-22`/`ATM-26` (Mohamed) |
| `Transaction` | Transaction record (`id`, `TransactionType`, `amount`, `dateTime`, accounts) & `toReceipt()` | — | `ATM-23` (Ola) |
