# Storage (`src/storage/`)

See [docs/TEAM-WORK.md](../../docs/TEAM-WORK.md) and Jira for live statuses and assignments.

| Class | Responsibility | Depends On | Primary Jira Tasks |
| :--- | :--- | :--- | :--- |
| `FileManager` | Loads and saves `Bank` and `ATM` state as CSV files in `data/`, returning `bool` on success/failure | `Bank`, `ATM` | `ATM-28`, `ATM-29` (Ahmed) |
