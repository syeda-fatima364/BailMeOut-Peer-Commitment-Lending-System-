# BailMeOut – Peer Commitment Lending System 💸

**When cash is tight, friends make it right.**

BailMeOut is a C++ console-based Peer Commitment Lending System developed as an Object-Oriented Programming (OOP) semester project. It provides a structured way for borrowers to manage bank loan installments with financial support from friends (contributors) through percentage-based pledges.

Instead of struggling to pay an installment alone, a borrower can receive commitments from multiple contributors, pay the bank, and repay their friends later using a selected repayment strategy.

The system maintains records of loans, installments, financial commitments, repayments, and transactions to promote transparency, accountability, and trust.

---

## 📌 Project Overview

| Detail | Description |
|---|---|
| Project Name | BailMeOut |
| Project Type | Peer Commitment Lending System |
| Course | Object-Oriented Programming |
| Programming Language | C++ |
| Interface | Console-Based |
| Storage | File Handling (.txt files) |
| Development Phase | Phase 2 |

## 🎯 Problem Statement

People often rely on friends and family for financial assistance when they cannot afford a bank installment. However, informal lending can create confusion regarding:

- Who contributed money?
- How much did each person pledge?
- Who should be repaid first?
- How much money is still outstanding?

BailMeOut addresses these challenges by maintaining a structured record of financial commitments and repayments.

## ✨ Key Features

### 1. User Management
- Register users as Borrowers or Contributors.
- Store user IDs, names, contact information, and passwords.
- Maintain separate user categories through inheritance.

### 2. Loan & Installment Management
- Create loans by entering loan ID, borrower ID, bank name, and total amount.
- Divide loans into multiple installments.
- Automatically calculate installment amounts.
- Assign due dates based on the entered year and month.
- Track installment payment and coverage status.

### 3. Percentage-Based Commitments
- Allow contributors to pledge a percentage of an installment.
- Validate percentages (greater than 0% and up to 100%).
- Automatically calculate the monetary value of each pledge.
- Prevent total commitments from exceeding 100%.
- Automatically adjust an oversized pledge to fit the remaining percentage.

### 4. Multiple Repayment Strategies

Borrowers can choose from four repayment strategies:

| Strategy | Description |
|---|---|
| Smallest Share First | Repays contributors with the smallest pledged percentage first. |
| Largest Share First | Prioritizes contributors with the largest pledged percentage. |
| Earliest First (FIFO) | Repays contributors according to their commitment sequence. |
| Proportional Split | Distributes available repayment money proportionally according to each contributor's remaining outstanding amount. |

**FIFO (First In, First Out)** is used as a tie-breaker when contributors have equal percentages in the first two strategies.

### 5. Partial Repayment Support
- Supports repayments even when the borrower cannot repay everyone at once.
- Updates each contributor's outstanding balance.
- Carries forward unpaid balances to future repayments.
- Prevents repayments from exceeding the outstanding amount.
- Keeps excess cash with the borrower once all contributors have been repaid.

### 6. Transaction History & Reports
- Records pledges, bank payments, and repayments.
- Assigns transaction IDs.
- Displays transaction types, amounts, parties involved, and descriptions.
- Generates loan and installment summaries.
- Shows pledged amounts, amounts paid, outstanding balances, and installment status.

### 7. File Handling & Data Persistence
The application supports saving and loading system data through text files:

- `users_data.txt` – Stores borrower and contributor information.
- `loans_data.txt` – Stores loans, installments, commitments, and repayment progress.

This allows important application data to be retained between program sessions.

---

## 🧠 Object-Oriented Programming Concepts

This project demonstrates the practical implementation of core OOP principles:

| OOP Concept | Implementation |
|---|---|
| Encapsulation | Private data members and public getter functions in classes such as Commitment, Loan, and Installment. |
| Inheritance | Borrower and Contributor inherit from the abstract User class. |
| Abstraction | User and RepaymentStrategy define abstract interfaces using pure virtual functions. |
| Polymorphism | Different repayment strategies are executed through a common RepaymentStrategy interface. |
| Composition | Loan contains Installments, while Installment contains Commitments. |
| Exception Handling | Custom exceptions handle invalid percentages, fully covered installments, and insufficient repayment funds. |
| File Handling | `ifstream` and `ofstream` are used to save and retrieve application data. |

### Custom Exception Classes

- `InvalidPercentageException`
- `InstallmentFullException`
- `InsufficientFundsException`

These exceptions help enforce business rules and handle invalid operations.

---

## ⚙️ Business Rules

1. A commitment percentage must be greater than 0 and cannot exceed 100%.
2. The total accepted commitments cannot exceed 100% of an installment.
3. If a pledge exceeds the remaining percentage, it is automatically adjusted.
4. If commitments cover less than 100%, the borrower is responsible for the remaining shortfall.
5. Contributors are repaid according to the selected strategy.
6. Equal percentage commitments follow FIFO priority.
7. No interest is charged on contributor repayments.
8. Partial repayments preserve the remaining outstanding balances.
9. All monetary calculations are rounded to two decimal places.

## 🖥️ Application Menu

The console application provides the following operations:

| Option | Operation |
|---|---|
| 2 | Register Borrower / Contributor |
| 3 | Add New Loan |
| 4 | Pledge to an Installment |
| 5 | Pay Installment to Bank |
| 6 | Repay Contributors (Choose Strategy) |
| 7 | View All Loans & Transaction Reports |
| 8 | Save Data to Files |
| 9 | Load Data from Files |
| 0 | Exit |

## 🚀 Getting Started

### Prerequisites

- C++ compiler (GCC, MinGW, or another compatible compiler).
- C++11 or later.
- Any C++ IDE or code editor (Visual Studio Code, Code::Blocks, or Visual Studio).

### Installation & Execution

**1. Clone the repository**

```bash
git clone <YOUR-GITHUB-REPOSITORY-URL>
```

**2. Navigate to the project directory**

```bash
cd BailMeOut
```

**3. Compile the source code**

```bash
g++ -std=c++11 "Project Phase 2(25i-5524, 25i-5531, 25i-5505).cpp" -o BailMeOut
```

**4. Run the application**

On Windows:

```bash
BailMeOut.exe
```

On Linux/macOS:

```bash
./BailMeOut
```

---

## 📂 Project Structure

```text
BailMeOut/
│
├── Project Phase 2(25i-5524, 25i-5531, 25i-5505).cpp
│
├── users_data.txt       # Generated user records
├── loans_data.txt       # Generated loan and commitment records
│
└── README.md
```

*Note: The text files are generated when the application saves data.*

---

## 👥 Team Members

This project was developed collaboratively by:

| Team Member | Student ID |
|---|---|
| Syeda Fatima Kazmi | 25i-5524 |
| Haadia Burhan | 25i-5531 |
| Jahanzaib Yasir | 25i-5505 |

### Team Contributions

- **Syeda Fatima Kazmi:** Core classes (User, Borrower, Contributor, Loan, Installment) and main menu.
- **Haadia Burhan:** Commitment management, validation, exception handling, transaction history, and reports.
- **Jahanzaib Yasir:** Repayment strategy hierarchy, repayment logic, and file handling.

All team members contributed to testing, documentation, and final project preparation.

---

## 🔮 Future Improvements

Potential extensions to the current console-based system include:

- Graphical user interface (GUI).
- Real-time bank and payment gateway integration.
- Enhanced authentication and password security.
- Automated installment reminders.
- Contributor trust and reliability scores.
- Online and mobile application support.
- Extended transaction history persistence.

---

## 📚 Academic Context

Developed as a semester project for the **Object-Oriented Programming** course.

The primary objective is to demonstrate how object-oriented programming principles can be applied to solve a practical financial management problem through structured classes, inheritance, abstraction, polymorphism, exception handling, and file management.

**BailMeOut – Because financial difficulties are easier when friends make commitments together.** 🤝
