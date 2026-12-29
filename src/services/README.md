# Services (`src/services/`)

See [docs/TEAM-WORK.md](../../docs/TEAM-WORK.md) and Jira for live statuses and assignments.

| Class | Responsibility | Depends On | Primary Jira Tasks |
| :--- | :--- | :--- | :--- |
| `Bank` | Owns `accounts`, `customers`, `admins`, `transactions`; coordinates account operations and lookups | `Account`, `Customer`, `Admin`, `Transaction` | `ATM-21`/`ATM-27` (Eyad), `ATM-22`/`ATM-26` (Mohamed), `ATM-24`/`ATM-25` (Ahmed) |
| `ATM` | Tracks `availableCash` and active `currentCardNo` session; handles login/logout, withdrawals, refills, and receipts | `Bank`, `Transaction` | `ATM-21` (Eyad), `ATM-25` (Ahmed) |
