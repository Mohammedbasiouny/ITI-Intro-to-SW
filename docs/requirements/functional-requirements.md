# Functional Requirements & Business Rules

**Source:** [ATM & Banking System Requirements.pdf](ATM%20%26%20Banking%20System%20Requirements.pdf)

## Functional Requirements (FR01–FR19)

### Customer Authentication & Security
| ID | Requirement | User |
| :--- | :--- | :--- |
| **FR01** | Log in using a card number and 4-digit PIN. | Customer |
| **FR02** | Block a card after 3 consecutive incorrect PIN attempts. | System |
| **FR07** | Change the account PIN. | Customer |
| **FR10** | Log out of the system. | Customer, Admin |

### Customer Banking Operations
| ID | Requirement | User |
| :--- | :--- | :--- |
| **FR03** | Check account balance. | Customer |
| **FR04** | Withdraw cash from an account. | Customer |
| **FR05** | Deposit money into an account. | Customer |
| **FR06** | Transfer money to another account. | Customer |
| **FR08** | View a mini statement containing the last 5 transactions. | Customer |
| **FR09** | Display a transaction receipt after every successful money transaction. | System |
| **FR16** | View basic account information. | Customer |
| **FR17** | Validate transaction amounts and account balances before processing transactions. | System |

### Bank Admin Operations
| ID | Requirement | User |
| :--- | :--- | :--- |
| **FR11** | Log in using administrator credentials. | Admin |
| **FR12** | Create a new customer account and issue a card. | Admin |
| **FR13** | Block or unblock a customer card. | Admin |
| **FR14** | Refill the ATM cash balance. | Admin |
| **FR15** | View all system transactions. | Admin |
| **FR18** | View the remaining cash available in the ATM. | Admin |
| **FR19** | Search for a customer account using its account number. | Admin |

---

## Business Rules
1. Withdrawals must be multiples of 100 EGP, with a limit of 8,000 EGP per day.
2. A withdrawal needs enough money in both the account and the ATM.
3. Deposit and transfer amounts must be greater than zero.
4. A transfer needs enough balance and an existing destination account other than the sender's.
5. A new PIN must be 4 digits and differ from the old one.
6. A card is blocked after 3 consecutive incorrect PIN attempts. A blocked card cannot be used until the administrator unblocks it.
7. Failed transactions must not modify account balances.
8. The ATM cannot dispense more cash than its available balance.
9. Every successful money transaction must be recorded in the transaction history.
