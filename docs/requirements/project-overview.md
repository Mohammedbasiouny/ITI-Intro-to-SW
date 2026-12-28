# Project Overview

**Source:** [ATM & Banking System Requirements.pdf](ATM%20%26%20Banking%20System%20Requirements.pdf)

## Project Description
A C++ console application that simulates an ATM connected to a small bank. Customers sign in with a card number and PIN to manage their money, and a bank admin manages accounts and the machine.

## Problem It Solves
Routine banking at a branch means queues and limited working hours. An ATM lets customers do these operations themselves. This simulation models those operations and their safety rules without real money or a real bank.

## Target Users
- **Customer:** Holds an account and a card, and uses the ATM for daily transactions.
- **Bank Admin:** Creates accounts, blocks or unblocks cards, refills ATM cash, and reviews transactions.

## Scope & System Boundaries
- **In Scope:**
  - Console-based simulation of customer ATM operations (login, balance check, cash withdrawal, deposit, fund transfer, PIN change, mini statement, account info, receipt display, logout).
  - Console-based simulation of Bank Admin operations (admin login, account/card creation, card block/unblock, ATM cash refill, viewing ATM cash, searching accounts, viewing all transactions, logout).
  - File-based persistence for account, card, and transaction records.
- **Out of Scope:**
  - Real banking network integration, real money, or physical ATM hardware (card reader, cash dispenser, receipt printer).
