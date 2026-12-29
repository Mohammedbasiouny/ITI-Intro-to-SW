# Domain Models (`src/models/`)

> **Jira Ownership Note:** No Jira task-to-teammate assignment table exists in the repository; ownership below maps classes to documented Requirements (`FR`) and Use Cases (`UC`). Confirm Jira ticket IDs and assignees on the team board.

| Class | Represents & Owns | Depends On | Feature Scope |
| :--- | :--- | :--- | :--- |
| `User` | Abstract base user (`id`, `name`, pure virtual `getRole()`) | — | Base identity (`ATM-30`) |
| `Customer` | Bank customer (`accountNumber`) | `User` | `FR12` / `UC11` |
| `Admin` | Bank admin (`username`, `password`, `authenticate`) | `User` | `FR11` / `UC10` |
| `Card` | Bank card (`cardNumber`, `pin`, `failedAttempts`, `blocked`) | — | `FR01`–`FR02`, `FR07`, `FR13` (`UC01`, `UC06`, `UC12`, `UC16`) |
| `Account` | Customer account (`accountNumber`, `balance`, 1:1 `Card`, daily withdrawal limit) | `Card` | `FR03`–`FR06`, `FR16`–`FR17` (`UC02`–`UC05`, `UC08`, `UC17`) |
| `Transaction` | Transaction record (`id`, `TransactionType`, `amount`, `dateTime`, accounts) & `toReceipt()` | — | `FR08`–`FR09`, `FR15` (`UC07`, `UC14`, `UC18`) |
