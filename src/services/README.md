# Services (`src/services/`)

> **Jira Ownership Note:** No Jira task-to-teammate assignment table exists in the repository; assign specific Jira tickets on the team board.

| Class | Responsibility | Depends On | Feature Scope |
| :--- | :--- | :--- | :--- |
| `Bank` | Owns `accounts`, `customers`, `admins`, `transactions`; enforces banking operations and lookups | `Account`, `Customer`, `Admin`, `Transaction` | `FR04`–`FR08`, `FR11`–`FR13`, `FR15`, `FR17`, `FR19` |
| `ATM` | Tracks `availableCash` and active `currentCardNo` session; handles cash withdrawal, refill, and receipts | `Bank`, `Transaction` | `FR01`–`FR02`, `FR04`, `FR09`–`FR10`, `FR14`, `FR17`–`FR18` |
