# Glossary

**Source:** [ATM & Banking System Requirements.pdf](ATM%20%26%20Banking%20System%20Requirements.pdf)

| Term | Definition |
| :--- | :--- |
| **Account** | A customer's bank account holding a balance and linked 1:1 to a card and transaction history. |
| **Account Number** | A unique identifier for a customer account, used for transfers (`FR06`) and admin account searches (`FR19`). |
| **ATM** | Automated Teller Machine; the simulated console interface through which customers perform banking operations and admins manage cash and accounts. |
| **ATM Cash Balance** | The total simulated cash currently available inside the ATM for customer withdrawals (`FR14`, `FR18`). |
| **Bank Admin (Admin)** | An administrator who logs in with admin credentials to create accounts, issue/block/unblock cards, refill and view ATM cash, search accounts, and view all system transactions. |
| **Blocked Card** | A card disabled after 3 consecutive incorrect PIN attempts (`FR02`) or by a Bank Admin (`FR13`) that cannot be used until an Admin unblocks it. |
| **Card** | A simulated bank card identified by a unique card number and linked to a customer account and 4-digit PIN. |
| **Customer** | A target user who holds an account and a card and uses the ATM for daily transactions. |
| **Daily Withdrawal Limit** | The maximum total cash an account may withdraw in a single calendar day: **8,000 EGP** (in multiples of 100 EGP). |
| **Deposit** | A transaction that adds an amount greater than zero to a customer's account balance. |
| **Mini Statement** | A summary view displaying up to the last 5 transactions involving a customer's account (`FR08`). |
| **PIN** | Personal Identification Number; a 4-digit secret code entered with masked input (`NFR03`) to authenticate a customer's card. |
| **Receipt** | A confirmation summary displayed after every successful money transaction (`FR09`). |
| **Transaction** | A recorded financial operation (withdrawal, deposit, or transfer) on an account. |
| **Transfer** | A transaction that moves an amount greater than zero from the sender's account to a different, existing destination account. |
| **Withdrawal** | A transaction that deducts cash (in multiples of 100 EGP, up to 8,000 EGP/day) from both the customer's account and the ATM's available cash. |
