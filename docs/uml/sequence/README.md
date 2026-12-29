# ATM Banking System: UML Sequence Diagrams

## Diagram 1: Cash Withdrawal

![Cash Withdrawal sequence diagram](atm_cash_withdrawal.svg)

### Flow

The customer authenticates, selects withdrawal and enters an amount. An `alt` fragment handles the five validation failures and the success path. Cash is dispensed and a receipt shown only if all saves succeed; otherwise the operation is rolled back.

## Diagram 2: Fund Transfer

![Fund Transfer sequence diagram](atm_fund_transfer.svg)

### Flow

The customer authenticates, then enters the destination account and amount. An `alt` fragment handles the four validation failures and the success path. The transfer is atomic: if any step fails, the snapshot is restored and the transaction removed.

## Fragments (both diagrams)

| Fragment | Purpose |
|---|---|
| `opt` account found | Checks blocked status only if the card exists |
| `alt` card status | Invalid, blocked or valid card |
| `loop` | PIN entry, up to 3 attempts |
| `alt` PIN result | Correct PIN resets the counter; wrong PIN increments it |
| `alt` attempt count | Error below 3; card blocked at 3 |
| `alt` authentication outcome | Eject card or show main menu |
| `alt` validations | Each failure shows an error and changes nothing |
| `alt` save result | Receipt on success; rollback on failure |

## Alignment Notes (ATM-30)

- No editable PlantUML/Draw.io source files exist in the repository for these `.svg` exports, so the exported SVGs are kept as historical reference.
- **Session behavior:** Step 70 shows `ejectCard() <<logout>>` immediately after one transaction; per `FR10`, `UC01`, and `UC09`, the customer remains in the menu until explicitly choosing Log Out.
- **Class names:** Implementation follows [class-diagram.pdf](../class/class-diagram.pdf) (`Bank`, `ATM`, `Account`, `Card`, `FileManager`) rather than the sequence-diagram participant split (`AuthService`, `WithdrawalService`, `TransferService`, `AccountRepository`, `TransactionRepository`).