#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;

// Helper to round money to 2 decimal places so tiny floating-point leftovers don't happen
double roundMoney(double val) {
    return round(val * 100.0) / 100.0;
}

// ==========================================
// 1. Custom Exception Classes
// ==========================================
class BailMeOutException {
protected:
    string message;
public:
    BailMeOutException(string msg) { 
	message = msg; }
    string what() {
	 return message; }
};

class InvalidPercentageException : public BailMeOutException {
public:
    InvalidPercentageException(string msg) : BailMeOutException(msg) {}
};

class InstallmentFullException : public BailMeOutException {
public:
    InstallmentFullException(string msg) : BailMeOutException(msg) {}
};

class InsufficientFundsException : public BailMeOutException {
public:
    InsufficientFundsException(string msg) : BailMeOutException(msg) {}
};

// ==========================================
// 2. User Hierarchy (Abstraction & Inheritance)
// ==========================================
class User {
protected:
    string userId;
    string name;
    string contact;
    string password;

public:
    User() {
        userId = "";
        name = "";
        contact = "";
        password = "";
    }

    User(string id, string n, string c, string pass) {
        userId = id;
        name = n;
        contact = c;
        password = pass;
    }

    string getId() { return userId; }
    string getName() { return name; }
    string getContact() { return contact; }
    bool checkPassword(string pass) { return password == pass; }

    virtual string getRole() = 0; // Pure virtual function -> Abstract class
    virtual void showProfile() {
        cout << "[" << getRole() << "] ID: " << userId << " | Name: " << name << " | Contact: " << contact << endl;
    }
    virtual ~User() {}
};

class Borrower : public User {
public:
    Borrower() : User() {}
    Borrower(string id, string n, string c, string pass) : User(id, n, c, pass) {}

    string getRole() override {
        return "Borrower";
    }
};

class Contributor : public User {
public:
    Contributor() : User() {}
    Contributor(string id, string n, string c, string pass) : User(id, n, c, pass) {}

    string getRole() override {
        return "Contributor";
    }
};

// ==========================================
// 3. Transaction Class (Audit Trail)
// ==========================================
class Transaction {
private:
    int txId;
    string type;       // "PLEDGE", "BANK_PAYMENT", "REPAYMENT"
    string fromUser;
    string toUser;
    double amount;
    string note;

public:
    Transaction() {
        txId = 0;
        amount = 0;
    }

    Transaction(int id, string t, string from, string to, double amt, string n) {
        txId = id;
        type = t;
        fromUser = from;
        toUser = to;
        amount = roundMoney(amt);
        note = n;
    }

    int getId() { return txId; }
    string getType() { return type; }
    string getFrom() { return fromUser; }
    string getTo() { return toUser; }
    double getAmount() { return amount; }
    string getNote() { return note; }

    void print() {
        cout << "  TX#" << txId << " [" << type << "] " << fromUser << " -> " << toUser
             << " | PKR " << amount << " (" << note << ")" << endl;
    }
};

// ==========================================
// 4. Commitment Class (Encapsulation)
// ==========================================
class Commitment {
private:
    string contributorId;
    string contributorName;
    double percentage;
    double pledgedAmount;
    double amountPaid;
    int sequenceNumber;

public:
    Commitment() {
        contributorId = "";
        contributorName = "";
        percentage = 0;
        pledgedAmount = 0;
        amountPaid = 0;
        sequenceNumber = 0;
    }

    Commitment(string id, string name, double pct, double totalInstallment, int seq) {
        contributorId = id;
        contributorName = name;
        percentage = pct;
        pledgedAmount = roundMoney((pct / 100.0) * totalInstallment);
        amountPaid = 0;
        sequenceNumber = seq;
    }

    // Used when loading back from file
    void loadState(string id, string name, double pct, double pledged, double paid, int seq) {
        contributorId = id;
        contributorName = name;
        percentage = pct;
        pledgedAmount = pledged;
        amountPaid = paid;
        sequenceNumber = seq;
    }

    string getContributorId() { return contributorId; }
    string getName() { return contributorName; }
    double getPercentage() { return percentage; }
    double getPledgedAmount() { return pledgedAmount; }
    double getAmountPaid() { return amountPaid; }
    double getRemaining() { return roundMoney(pledgedAmount - amountPaid); }
    int getSequenceNumber() { return sequenceNumber; }

    // Pays down this friend's pledge and returns leftover cash
    double payBack(double cash) {
        double owed = getRemaining();
        if (owed <= 0 || cash <= 0) {
            return cash;
        }
        if (cash >= owed) {
            amountPaid = roundMoney(amountPaid + owed);
            return roundMoney(cash - owed);
        } else {
            amountPaid = roundMoney(amountPaid + cash);
            return 0;
        }
    }
};

// ==========================================
// 5. RepaymentStrategy Hierarchy (Polymorphism)
// ==========================================
class RepaymentStrategy {
public:
    virtual string getName() = 0;
    virtual void sortCommitments(Commitment list[], int count) = 0;
    virtual bool isProportional() { return false; }
    virtual ~RepaymentStrategy() {}
};

// Strategy 1: Smallest Share First (FIFO tie-break)
class SmallestShareFirst : public RepaymentStrategy {
public:
    string getName() override { 
	return "Smallest Share First"; }

    void sortCommitments(Commitment list[], int count) override {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                bool swapNeeded = false;
                if (list[j].getPercentage() > list[j + 1].getPercentage()) {
                    swapNeeded = true;
                } else if (list[j].getPercentage() == list[j + 1].getPercentage() &&
                           list[j].getSequenceNumber() > list[j + 1].getSequenceNumber()) {
                    swapNeeded = true;
                }
                if (swapNeeded) {
                    Commitment temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
            }
        }
    }
};

// Strategy 2: Largest Share First (FIFO tie-break)
class LargestShareFirst : public RepaymentStrategy {
public:
    string getName() override { return "Largest Share First"; }

    void sortCommitments(Commitment list[], int count) override {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                bool swapNeeded = false;
                if (list[j].getPercentage() < list[j + 1].getPercentage()) {
                    swapNeeded = true;
                } else if (list[j].getPercentage() == list[j + 1].getPercentage() &&
                           list[j].getSequenceNumber() > list[j + 1].getSequenceNumber()) {
                    swapNeeded = true;
                }
                if (swapNeeded) {
                    Commitment temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
            }
        }
    }
};

// Strategy 3: Earliest First (Strict FIFO)
class EarliestFirst : public RepaymentStrategy {
public:
    string getName() override { return "Earliest First (FIFO)"; }

    void sortCommitments(Commitment list[], int count) override {
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (list[j].getSequenceNumber() > list[j + 1].getSequenceNumber()) {
                    Commitment temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
            }
        }
    }
};

// Strategy 4: Proportional (Splits available cash based on each friend's share of remaining debt)
class Proportional : public RepaymentStrategy {
public:
    string getName() override { return "Proportional Split"; }
    bool isProportional() override { return true; }

    void sortCommitments(Commitment list[], int count) override {
        // Keep FIFO order for any tiny rounding remainder
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                if (list[j].getSequenceNumber() > list[j + 1].getSequenceNumber()) {
                    Commitment temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
            }
        }
    }
};

// ==========================================
// 6. Installment Class (Composition)
// ==========================================
class Installment {
private:
    int installmentId;
    double totalAmount;
    string dueDate;
    string status;
    bool paidToBank;
    double coveredPercentage;
    Commitment commitments[20];
    int commitmentCount;

public:
    Installment() {
        installmentId = 0;
        totalAmount = 0;
        dueDate = "";
        status = "Pending";
        paidToBank = false;
        coveredPercentage = 0;
        commitmentCount = 0;
    }

    Installment(int id, double amount, string date) {
        installmentId = id;
        totalAmount = roundMoney(amount);
        dueDate = date;
        status = "Pending";
        paidToBank = false;
        coveredPercentage = 0;
        commitmentCount = 0;
    }

    int getId() { return installmentId; }
    double getTotalAmount() { return totalAmount; }
    string getDueDate() { return dueDate; }
    string getStatus() { return status; }
    bool isPaidToBank() { return paidToBank; }
    double getCoveredPercentage() { return coveredPercentage; }
    int getCommitmentCount() { return commitmentCount; }
    Commitment& getCommitment(int index) { return commitments[index]; }

    void loadState(int id, double amt, string date, string st, bool bankPaid, double covPct) {
        installmentId = id;
        totalAmount = amt;
        dueDate = date;
        status = st;
        paidToBank = bankPaid;
        coveredPercentage = covPct;
        commitmentCount = 0;
    }

    void addLoadedCommitment(Commitment c) {
        if (commitmentCount < 20) {
            commitments[commitmentCount] = c;
            commitmentCount++;
        }
    }

    double getShortfall() {
        double pledgedMoney = roundMoney((coveredPercentage / 100.0) * totalAmount);
        return roundMoney(totalAmount - pledgedMoney);
    }

    // Throws exceptions on invalid rules
    double addCommitment(string contribId, string contribName, double requestedPct) {
        if (requestedPct <= 0 || requestedPct > 100) {
            throw InvalidPercentageException("Percentage must be greater than 0 and at most 100.");
        }
        if (coveredPercentage >= 100) {
            throw InstallmentFullException("Installment is already 100% covered. No more pledges accepted.");
        }

        double roomLeft = roundMoney(100.0 - coveredPercentage);
        double acceptedPct = requestedPct;

        if (requestedPct > roomLeft) {
            acceptedPct = roomLeft;
            cout << "[Notice] " << contribName << "'s pledge trimmed from "
                 << requestedPct << "% to " << acceptedPct << "% to fit remaining room." << endl;
        }

        commitments[commitmentCount] = Commitment(contribId, contribName, acceptedPct, totalAmount, commitmentCount + 1);
        commitmentCount++;
        coveredPercentage = roundMoney(coveredPercentage + acceptedPct);

        if (coveredPercentage >= 100) {
            status = "Fully Covered";
        } else {
            status = "Partially Covered";
        }

        return roundMoney((acceptedPct / 100.0) * totalAmount);
    }

    void markPaidToBank() {
        paidToBank = true;
        cout << "[Bank Paid] Installment #" << installmentId << " (PKR " << totalAmount
             << ") paid to bank (Friends: PKR " << roundMoney(totalAmount - getShortfall())
             << ", Borrower Shortfall: PKR " << getShortfall() << ")." << endl;
    }

    double repayContributors(double cashAvailable, RepaymentStrategy* strategy) {
        if (cashAvailable <= 0) {
            throw InsufficientFundsException("Repayment amount must be greater than 0.");
        }
        if (commitmentCount == 0) {
            throw InsufficientFundsException("No friend pledges exist on this installment.");
        }

        cout << "\n--- Repaying PKR " << cashAvailable << " using [" << strategy->getName() << "] ---" << endl;
        strategy->sortCommitments(commitments, commitmentCount);

        double remainingCash = roundMoney(cashAvailable);

        if (strategy->isProportional()) {
            double totalOwed = 0;
            for (int i = 0; i < commitmentCount; i++) {
                totalOwed = roundMoney(totalOwed + commitments[i].getRemaining());
            }
            if (totalOwed > 0) {
                double poolToSplit = (remainingCash < totalOwed) ? remainingCash : totalOwed;
                for (int i = 0; i < commitmentCount; i++) {
                    double owed = commitments[i].getRemaining();
                    if (owed > 0 && remainingCash > 0) {
                        double share = roundMoney((owed / totalOwed) * poolToSplit);
                        if (share > remainingCash) share = remainingCash;
                        double before = commitments[i].getRemaining();
                        double unusedShare = commitments[i].payBack(share);
                        double paidNow = roundMoney(before - commitments[i].getRemaining());
                        remainingCash = roundMoney(remainingCash - paidNow);
                        cout << "  Paid PKR " << paidNow << " to " << commitments[i].getName()
                             << " (Still owed: PKR " << commitments[i].getRemaining() << ")" << endl;
                    }
                }
            }
        } else {
            for (int i = 0; i < commitmentCount; i++) {
                if (remainingCash <= 0) break;
                if (commitments[i].getRemaining() > 0) {
                    double before = commitments[i].getRemaining();
                    remainingCash = commitments[i].payBack(remainingCash);
                    double paidNow = roundMoney(before - commitments[i].getRemaining());
                    cout << "  Paid PKR " << paidNow << " to " << commitments[i].getName()
                         << " (Still owed: PKR " << commitments[i].getRemaining() << ")" << endl;
                }
            }
        }

        if (remainingCash > 0) {
            cout << "  All friends repaid! Excess cash kept by borrower: PKR " << remainingCash << endl;
        }

        // Update status to Repaid if all friends have 0 remaining
        bool allPaid = true;
        for (int i = 0; i < commitmentCount; i++) {
            if (commitments[i].getRemaining() > 0.01) {
                allPaid = false;
            }
        }
        if (allPaid && commitmentCount > 0) {
            status = "Repaid";
        }

        return remainingCash;
    }

    void showSummary() {
        cout << "  Installment #" << installmentId << " | Due: " << dueDate
             << " | Amount: PKR " << totalAmount
             << " | Status: " << status << " (" << coveredPercentage << "% covered)"
             << " | Bank Paid: " << (paidToBank ? "Yes" : "No")
             << " | Shortfall: PKR " << getShortfall() << endl;

        for (int i = 0; i < commitmentCount; i++) {
            cout << "     -> [#" << commitments[i].getSequenceNumber() << "] "
                 << commitments[i].getName() << " (" << commitments[i].getContributorId() << ")"
                 << " | Share: " << commitments[i].getPercentage() << "%"
                 << " | Pledged: PKR " << commitments[i].getPledgedAmount()
                 << " | Paid: PKR " << commitments[i].getAmountPaid()
                 << " | Owed: PKR " << commitments[i].getRemaining() << endl;
        }
    }
};

// ==========================================
// 7. Loan Class (Composition: owns Installments)
// ==========================================
class Loan {
private:
    string loanId;
    string borrowerId;
    string bankName;
    double totalAmount;
    Installment installments[12];
    int installmentCount;

public:
    Loan() {
        loanId = "";
        borrowerId = "";
        bankName = "";
        totalAmount = 0;
        installmentCount = 0;
    }

    Loan(string id, string bId, string bank, double total, int numInst, string startYearMonth) {
        loanId = id;
        borrowerId = bId;
        bankName = bank;
        totalAmount = roundMoney(total);
        installmentCount = (numInst > 12) ? 12 : numInst;

        double perInst = roundMoney(totalAmount / installmentCount);
        for (int i = 0; i < installmentCount; i++) {
            string due = startYearMonth + "-" + to_string(i + 1);
            installments[i] = Installment(i + 1, perInst, due);
        }
    }

    void loadState(string id, string bId, string bank, double total) {
        loanId = id;
        borrowerId = bId;
        bankName = bank;
        totalAmount = total;
        installmentCount = 0;
    }

    void addLoadedInstallment(Installment inst) {
        if (installmentCount < 12) {
            installments[installmentCount] = inst;
            installmentCount++;
        }
    }

    string getId() { return loanId; }
    string getBorrowerId() { return borrowerId; }
    string getBankName() { return bankName; }
    double getTotalAmount() { return totalAmount; }
    int getInstallmentCount() { return installmentCount; }
    Installment& getInstallment(int index) { return installments[index]; }

    void showLoanDetails() {
        cout << "\n========================================================" << endl;
        cout << "Loan ID: " << loanId << " | Bank: " << bankName
             << " | Total: PKR " << totalAmount << " | Borrower: " << borrowerId << endl;
        cout << "--------------------------------------------------------" << endl;
        for (int i = 0; i < installmentCount; i++) {
            installments[i].showSummary();
        }
        cout << "========================================================" << endl;
    }
};

// ==========================================
// 8. LendingSystem Manager (Menus, Operations & File Persistence)
// ==========================================
class LendingSystem {
private:
    Borrower borrowers[10];
    int borrowerCount;

    Contributor contributors[20];
    int contributorCount;

    Loan loans[10];
    int loanCount;

    Transaction transactions[100];
    int txCount;

public:
    LendingSystem() {
        borrowerCount = 0;
        contributorCount = 0;
        loanCount = 0;
        txCount = 0;
    }

    void recordTransaction(string type, string from, string to, double amt, string note) {
        if (txCount < 100) {
            transactions[txCount] = Transaction(txCount + 1, type, from, to, amt, note);
            txCount++;
        }
    }

    void registerBorrower(string id, string name, string contact, string pass) {
        if (borrowerCount < 10) {
            borrowers[borrowerCount] = Borrower(id, name, contact, pass);
            borrowerCount++;
        }
    }

    void registerContributor(string id, string name, string contact, string pass) {
        if (contributorCount < 20) {
            contributors[contributorCount] = Contributor(id, name, contact, pass);
            contributorCount++;
        }
    }

    Borrower* findBorrower(string id) {
        for (int i = 0; i < borrowerCount; i++) {
            if (borrowers[i].getId() == id) return &borrowers[i];
        }
        return nullptr;
    }

    Contributor* findContributor(string id) {
        for (int i = 0; i < contributorCount; i++) {
            if (contributors[i].getId() == id) return &contributors[i];
        }
        return nullptr;
    }

    Loan* findLoan(string id) {
        for (int i = 0; i < loanCount; i++) {
            if (loans[i].getId() == id) return &loans[i];
        }
        return nullptr;
    }

    void addLoan(string loanId, string borrowerId, string bankName, double totalAmt, int numInst, string datePrefix) {
        if (loanCount < 10) {
            loans[loanCount] = Loan(loanId, borrowerId, bankName, totalAmt, numInst, datePrefix);
            loanCount++;
        }
    }

    void makePledge(string loanId, int instNum, string contribId, double pct) {
        Loan* l = findLoan(loanId);
        Contributor* c = findContributor(contribId);
        if (l == nullptr || c == nullptr) {
            cout << "[Error] Loan or Contributor not found." << endl;
            return;
        }
        if (instNum < 1 || instNum > l->getInstallmentCount()) {
            cout << "[Error] Invalid installment number." << endl;
            return;
        }
        Installment& inst = l->getInstallment(instNum - 1);
        double pledgedMoney = inst.addCommitment(c->getId(), c->getName(), pct);
        recordTransaction("PLEDGE", c->getName(), l->getBorrowerId(), pledgedMoney,
                          loanId + " Inst#" + to_string(instNum));
    }

    void payInstallmentToBank(string loanId, int instNum) {
        Loan* l = findLoan(loanId);
        if (l == nullptr || instNum < 1 || instNum > l->getInstallmentCount()) return;
        Installment& inst = l->getInstallment(instNum - 1);
        inst.markPaidToBank();
        recordTransaction("BANK_PAYMENT", l->getBorrowerId(), l->getBankName(), inst.getTotalAmount(),
                          loanId + " Inst#" + to_string(instNum));
    }

    void repayInstallment(string loanId, int instNum, double cash, RepaymentStrategy* strategy) {
        Loan* l = findLoan(loanId);
        if (l == nullptr || instNum < 1 || instNum > l->getInstallmentCount()) return;
        Installment& inst = l->getInstallment(instNum - 1);
        double leftover = inst.repayContributors(cash, strategy);
        double actuallyPaid = roundMoney(cash - leftover);
        if (actuallyPaid > 0) {
            recordTransaction("REPAYMENT", l->getBorrowerId(), "Contributors", actuallyPaid,
                              strategy->getName() + " on " + loanId + " Inst#" + to_string(instNum));
        }
    }

    void showAllReports() {
        cout << "\n================ SYSTEM REPORTS ================" << endl;
        for (int i = 0; i < loanCount; i++) {
            loans[i].showLoanDetails();
        }
        cout << "\n--- Transaction History (" << txCount << " records) ---" << endl;
        for (int i = 0; i < txCount; i++) {
            transactions[i].print();
        }
        cout << "================================================" << endl;
    }

    // Save all system state to text files
    void saveToFiles() {
        ofstream uFile("users_data.txt");
        uFile << borrowerCount << endl;
        for (int i = 0; i < borrowerCount; i++) {
            uFile << borrowers[i].getId() << "|" << borrowers[i].getName() << "|" << borrowers[i].getContact() << endl;
        }
        uFile << contributorCount << endl;
        for (int i = 0; i < contributorCount; i++) {
            uFile << contributors[i].getId() << "|" << contributors[i].getName() << "|" << contributors[i].getContact() << endl;
        }
        uFile.close();

        ofstream lFile("loans_data.txt");
        lFile << loanCount << endl;
        for (int i = 0; i < loanCount; i++) {
            lFile << loans[i].getId() << "|" << loans[i].getBorrowerId() << "|"
                  << loans[i].getBankName() << "|" << loans[i].getTotalAmount() << "|"
                  << loans[i].getInstallmentCount() << endl;
            for (int j = 0; j < loans[i].getInstallmentCount(); j++) {
                Installment& inst = loans[i].getInstallment(j);
                lFile << inst.getId() << "|" << inst.getTotalAmount() << "|" << inst.getDueDate() << "|"
                      << inst.getStatus() << "|" << inst.isPaidToBank() << "|"
                      << inst.getCoveredPercentage() << "|" << inst.getCommitmentCount() << endl;
                for (int k = 0; k < inst.getCommitmentCount(); k++) {
                    Commitment& c = inst.getCommitment(k);
                    lFile << c.getContributorId() << "|" << c.getName() << "|"
                          << c.getPercentage() << "|" << c.getPledgedAmount() << "|"
                          << c.getAmountPaid() << "|" << c.getSequenceNumber() << endl;
                }
            }
        }
        lFile.close();
        cout << "[File Save] Data saved successfully to users_data.txt and loans_data.txt." << endl;
    }

    // Load system state back from text files
    void loadFromFiles() {
        ifstream uFile("users_data.txt");
        if (!uFile.is_open()) {
            cout << "[File Load] No existing save files found." << endl;
            return;
        }
        borrowerCount = 0;
        contributorCount = 0;
        int bCount = 0, cCount = 0;
        string line;

        getline(uFile, line);
        bCount = stoi(line);
        for (int i = 0; i < bCount; i++) {
            getline(uFile, line);
            int p1 = line.find('|');
            int p2 = line.find('|', p1 + 1);
            registerBorrower(line.substr(0, p1), line.substr(p1 + 1, p2 - p1 - 1), line.substr(p2 + 1), "1234");
        }
        getline(uFile, line);
        cCount = stoi(line);
        for (int i = 0; i < cCount; i++) {
            getline(uFile, line);
            int p1 = line.find('|');
            int p2 = line.find('|', p1 + 1);
            registerContributor(line.substr(0, p1), line.substr(p1 + 1, p2 - p1 - 1), line.substr(p2 + 1), "1234");
        }
        uFile.close();

        ifstream lFile("loans_data.txt");
        if (lFile.is_open()) {
            loanCount = 0;
            getline(lFile, line);
            int lCount = stoi(line);
            for (int i = 0; i < lCount; i++) {
                getline(lFile, line);
                int p1 = line.find('|');
                int p2 = line.find('|', p1 + 1);
                int p3 = line.find('|', p2 + 1);
                int p4 = line.find('|', p3 + 1);
                string lId = line.substr(0, p1);
                string bId = line.substr(p1 + 1, p2 - p1 - 1);
                string bank = line.substr(p2 + 1, p3 - p2 - 1);
                double tot = stod(line.substr(p3 + 1, p4 - p3 - 1));
                int instCnt = stoi(line.substr(p4 + 1));

                loans[loanCount].loadState(lId, bId, bank, tot);
                for (int j = 0; j < instCnt; j++) {
                    getline(lFile, line);
                    int a1 = line.find('|');
                    int a2 = line.find('|', a1 + 1);
                    int a3 = line.find('|', a2 + 1);
                    int a4 = line.find('|', a3 + 1);
                    int a5 = line.find('|', a4 + 1);
                    int a6 = line.find('|', a5 + 1);

                    Installment inst;
                    inst.loadState(
                        stoi(line.substr(0, a1)),
                        stod(line.substr(a1 + 1, a2 - a1 - 1)),
                        line.substr(a2 + 1, a3 - a2 - 1),
                        line.substr(a3 + 1, a4 - a3 - 1),
                        stoi(line.substr(a4 + 1, a5 - a4 - 1)) == 1,
                        stod(line.substr(a5 + 1, a6 - a5 - 1))
                    );

                    int commCnt = stoi(line.substr(a6 + 1));
                    for (int k = 0; k < commCnt; k++) {
                        getline(lFile, line);
                        int c1 = line.find('|');
                        int c2 = line.find('|', c1 + 1);
                        int c3 = line.find('|', c2 + 1);
                        int c4 = line.find('|', c3 + 1);
                        int c5 = line.find('|', c4 + 1);

                        Commitment c;
                        c.loadState(
                            line.substr(0, c1),
                            line.substr(c1 + 1, c2 - c1 - 1),
                            stod(line.substr(c2 + 1, c3 - c2 - 1)),
                            stod(line.substr(c3 + 1, c4 - c3 - 1)),
                            stod(line.substr(c4 + 1, c5 - c4 - 1)),
                            stoi(line.substr(c5 + 1))
                        );
                        inst.addLoadedCommitment(c);
                    }
                    loans[loanCount].addLoadedInstallment(inst);
                }
                loanCount++;
            }
            lFile.close();
        }
        cout << "[File Load] Data loaded successfully from files!" << endl;
    }

    
    void startMenu() {
        int choice = -1;
        while (choice != 0) {
            cout << "\n================ BAILMEOUT MAIN MENU ================" << endl;
            
            cout << "2. Register Borrower / Contributor" << endl;
            cout << "3. Add New Loan (Borrower)" << endl;
            cout << "4. Pledge to an Installment (Contributor)" << endl;
            cout << "5. Pay Installment to Bank" << endl;
            cout << "6. Repay Contributors (Choose Strategy)" << endl;
            cout << "7. View All Loans & Transaction Reports" << endl;
            cout << "8. Save Data to Files" << endl;
            cout << "9. Load Data from Files" << endl;
            cout << "0. Exit" << endl;
            cout << "Enter choice: ";
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                continue;
            }

            try {
                    if (choice == 2) {
                    int role;
                    string id, name, contact, pass;
                    cout << "1 = Borrower, 2 = Contributor: ";
                    cin >> role;
                    cout << "Enter ID (e.g. B02 or C05): "; cin >> id;
                    cout << "Enter Name: "; cin >> name;
                    cout << "Enter Contact: "; cin >> contact;
                    cout << "Enter Password: "; cin >> pass;
                    if (role == 1) registerBorrower(id, name, contact, pass);
                    else registerContributor(id, name, contact, pass);
                    cout << "Registered successfully!" << endl;
                } else if (choice == 3) {
                    string lId, bId, bank, ym;
                    double amt;
                    int n;
                    cout << "Loan ID (e.g. L02): "; cin >> lId;
                    cout << "Borrower ID: "; cin >> bId;
                    cout << "Bank Name: "; cin >> bank;
                    cout << "Total Amount: "; cin >> amt;
                    cout << "Number of Installments: "; cin >> n;
                    cout << "Start Year-Month (e.g. 2026-12): "; cin >> ym;
                    addLoan(lId, bId, bank, amt, n, ym);
                    cout << "Loan added!" << endl;
                } else if (choice == 4) {
                    string lId, cId;
                    int instNum;
                    double pct;
                    cout << "Loan ID: "; cin >> lId;
                    cout << "Installment #: "; cin >> instNum;
                    cout << "Contributor ID: "; cin >> cId;
                    cout << "Percentage (1-100): "; cin >> pct;
                    makePledge(lId, instNum, cId, pct);
                    cout << "Pledge recorded!" << endl;
                } else if (choice == 5) {
                    string lId;
                    int instNum;
                    cout << "Loan ID: "; cin >> lId;
                    cout << "Installment #: "; cin >> instNum;
                    payInstallmentToBank(lId, instNum);
                } else if (choice == 6) {
                    string lId;
                    int instNum, stratChoice;
                    double cash;
                    cout << "Loan ID: "; cin >> lId;
                    cout << "Installment #: "; cin >> instNum;
                    cout << "Cash Available: "; cin >> cash;
                    cout << "Choose Strategy (1=Smallest Share, 2=Largest Share, 3=Earliest FIFO, 4=Proportional): ";
                    cin >> stratChoice;

                    SmallestShareFirst s1;
                    LargestShareFirst s2;
                    EarliestFirst s3;
                    Proportional s4;

                    if (stratChoice == 1) repayInstallment(lId, instNum, cash, &s1);
                    else if (stratChoice == 2) repayInstallment(lId, instNum, cash, &s2);
                    else if (stratChoice == 3) repayInstallment(lId, instNum, cash, &s3);
                    else repayInstallment(lId, instNum, cash, &s4);
                } else if (choice == 7) {
                    showAllReports();
                } else if (choice == 8) {
                    saveToFiles();
                } else if (choice == 9) {
                    loadFromFiles();
                }
            } catch (BailMeOutException& e) {
                cout << "[Error] " << e.what() << endl;
            }
        }
    
	}
};

int main() {
    LendingSystem app;
   

    app.startMenu();
    return 0;
}
