/*
 * ============================================
 *   PHARMACY MANAGEMENT SYSTEM
 *   Single File - Complete C++ Console App
 *   OOP Concepts: Classes, Inheritance,
 *   Polymorphism, Encapsulation, Friend Class
 * ============================================
 */

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ─────────────────────────────────────────────
//  BASE CLASS (Abstract)
// ─────────────────────────────────────────────
class Medicine {
private:
    string composition;       // Private - sirf Pharmacist access kar sakta

protected:
    int    id;
    string name;
    double price;
    int    quantity;
    string expiryDate;

public:
    Medicine() : id(0), name(""), price(0), quantity(0), expiryDate(""), composition("") {}

    Medicine(int id, string name, double price, int qty,
             string composition, string expiryDate)
        : id(id), name(name), price(price), quantity(qty),
          expiryDate(expiryDate), composition(composition) {}

    virtual ~Medicine() {}

    // Getters
    int    getId()       const { return id; }
    string getName()     const { return name; }
    string getExpiry()   const { return expiryDate; }
    double getPrice()    const { return price; }
    int    getQuantity() const { return quantity; }

    void addStock(int qty) {
        quantity += qty;
        cout << "  [+] Stock updated. New quantity: " << quantity << "\n";
    }

    bool isLowStock() const { return quantity <= 5; }

    void checkExpiry() const {
        string today = "2026-06-08";
        if (expiryDate < today)
            cout << "  [!!!] EXPIRED: " << name << " | Expiry: " << expiryDate << "\n";
        else if (expiryDate <= "2026-09-08")
            cout << "  [!] EXPIRING SOON: " << name << " | Expiry: " << expiryDate << "\n";
        else
            cout << "  [OK] " << name << " valid till " << expiryDate << "\n";
    }

    // Pure Virtual - subclass mein override karna zaroori
    virtual void   display()                    const = 0;
    virtual bool   dispense(int qty)                  = 0;
    virtual double calculateTotal(int qty)      const = 0;
    virtual string getType()                    const = 0;

    friend class Pharmacist;  // Friend class declaration
};

// ─────────────────────────────────────────────
//  DERIVED CLASS 1: Tablet
// ─────────────────────────────────────────────
class Tablet : public Medicine {
protected:
    int dosageMg;
    int pillsPerStrip;

public:
    Tablet() : Medicine(), dosageMg(0), pillsPerStrip(0) {}

    Tablet(int id, string name, double price, int qty,
           string composition, string expiryDate,
           int dosageMg, int pillsPerStrip)
        : Medicine(id, name, price, qty, composition, expiryDate),
          dosageMg(dosageMg), pillsPerStrip(pillsPerStrip) {}

    void display() const override {
        cout << "  [TABLET]     ID:" << setw(4) << id
             << "  |  " << setw(18) << left << name
             << "  | Rs." << setw(7) << right << price
             << "  | Qty:" << setw(4) << quantity
             << "  | " << dosageMg << "mg"
             << "  | Expiry: " << expiryDate;
        if (isLowStock()) cout << "  *** LOW STOCK ***";
        cout << "\n";
    }

    bool dispense(int qty) override {
        if (quantity < qty) {
            cout << "  [X] Insufficient stock! Available: " << quantity << "\n";
            return false;
        }
        quantity -= qty;
        cout << "  [OK] Dispensed " << qty << " tablet(s) of " << name << "\n";
        if (isLowStock()) cout << "  [!] Warning: Low stock (" << quantity << " left)\n";
        return true;
    }

    double calculateTotal(int qty) const override { return price * qty; }
    string getType() const override { return "TABLET"; }
};

// ─────────────────────────────────────────────
//  DERIVED CLASS 2: Syrup
// ─────────────────────────────────────────────
class Syrup : public Medicine {
private:
    int    volumeMl;
    double dosePerMl;

public:
    Syrup() : Medicine(), volumeMl(0), dosePerMl(0) {}

    Syrup(int id, string name, double price, int qty,
          string composition, string expiryDate,
          int volumeMl, double dosePerMl)
        : Medicine(id, name, price, qty, composition, expiryDate),
          volumeMl(volumeMl), dosePerMl(dosePerMl) {}

    void display() const override {
        cout << "  [SYRUP]      ID:" << setw(4) << id
             << "  |  " << setw(18) << left << name
             << "  | Rs." << setw(7) << right << price
             << "  | Qty:" << setw(4) << quantity << " btl"
             << "  | " << volumeMl << "ml"
             << "  | Expiry: " << expiryDate;
        if (isLowStock()) cout << "  *** LOW STOCK ***";
        cout << "\n";
    }

    bool dispense(int qty) override {
        if (quantity < qty) {
            cout << "  [X] Insufficient stock! Available: " << quantity << "\n";
            return false;
        }
        quantity -= qty;
        cout << "  [OK] Dispensed " << qty << " bottle(s) of " << name << "\n";
        if (isLowStock()) cout << "  [!] Warning: Low stock (" << quantity << " left)\n";
        return true;
    }

    double calculateTotal(int qty) const override { return price * qty; }
    string getType() const override { return "SYRUP"; }
};

// ─────────────────────────────────────────────
//  DERIVED CLASS 3: Injection
// ─────────────────────────────────────────────
class Injection : public Medicine {
private:
    double concentration;
    double storageTemp;

public:
    Injection() : Medicine(), concentration(0), storageTemp(25) {}

    Injection(int id, string name, double price, int qty,
              string composition, string expiryDate,
              double concentration, double storageTemp)
        : Medicine(id, name, price, qty, composition, expiryDate),
          concentration(concentration), storageTemp(storageTemp) {}

    void display() const override {
        cout << "  [INJECTION]  ID:" << setw(4) << id
             << "  |  " << setw(18) << left << name
             << "  | Rs." << setw(7) << right << price
             << "  | Qty:" << setw(4) << quantity
             << "  | " << concentration << "mg/ml"
             << "  | Expiry: " << expiryDate;
        if (isLowStock()) cout << "  *** LOW STOCK ***";
        cout << "\n";
    }

    bool dispense(int qty) override {
        if (quantity < qty) {
            cout << "  [X] Insufficient stock! Available: " << quantity << "\n";
            return false;
        }
        if (storageTemp <= 8)
            cout << "  [!] Note: Refrigerator storage required (" << storageTemp << "C)\n";
        quantity -= qty;
        cout << "  [OK] Dispensed " << qty << " injection(s) of " << name << "\n";
        if (isLowStock()) cout << "  [!] Warning: Low stock (" << quantity << " left)\n";
        return true;
    }

    double calculateTotal(int qty) const override { return price * qty; }
    string getType() const override { return "INJECTION"; }
};

// ─────────────────────────────────────────────
//  MULTI-LEVEL DERIVED: ControlledMedicine
//  Tablet <- Medicine <- ControlledMedicine
// ─────────────────────────────────────────────
class ControlledMedicine : public Tablet {
private:
    int  scheduleClass;
    bool rxRequired;

public:
    ControlledMedicine() : Tablet(), scheduleClass(0), rxRequired(true) {}

    ControlledMedicine(int id, string name, double price, int qty,
                       string composition, string expiryDate,
                       int dosageMg, int pillsPerStrip,
                       int scheduleClass, bool rxRequired)
        : Tablet(id, name, price, qty, composition, expiryDate, dosageMg, pillsPerStrip),
          scheduleClass(scheduleClass), rxRequired(rxRequired) {}

    bool verifyRx(const string& rxId) const {
        if (!rxRequired) return true;
        if (rxId.empty()) {
            cout << "  [X] BLOCKED: Prescription required! (Schedule-" << scheduleClass << ")\n";
            return false;
        }
        cout << "  [OK] Prescription " << rxId << " verified.\n";
        return true;
    }

    void display() const override {
        cout << "  [CONTROLLED] ID:" << setw(4) << id
             << "  |  " << setw(18) << left << name
             << "  | Rs." << setw(7) << right << price
             << "  | Qty:" << setw(4) << quantity
             << "  | Sch-" << scheduleClass
             << "  | Rx:" << (rxRequired ? "YES" : "NO")
             << "  | Expiry: " << expiryDate;
        if (isLowStock()) cout << "  *** LOW STOCK ***";
        cout << "\n";
    }

    string getType() const override { return "CONTROLLED"; }
};

// ─────────────────────────────────────────────
//  FRIEND CLASS: Pharmacist
// ─────────────────────────────────────────────
class Pharmacist {
private:
    string name;
    string licenseNo;

public:
    Pharmacist(string name, string licenseNo)
        : name(name), licenseNo(licenseNo) {}

    // Friend access: private 'composition' field directly readable
    void viewPrivateData(const Medicine& med) const {
        cout << "\n  ===== PHARMACIST PRIVATE ACCESS =====\n";
        cout << "  Pharmacist : " << name << " (License: " << licenseNo << ")\n";
        cout << "  Medicine   : " << med.name << "\n";
        cout << "  Composition: " << med.composition << "  [PRIVATE FIELD]\n";
        cout << "  Expiry     : " << med.expiryDate << "\n";
        cout << "  =====================================\n";
    }
};

// ─────────────────────────────────────────────
//  INVENTORY MANAGER
// ─────────────────────────────────────────────
const int MAX = 100;
Medicine* inv[MAX];
int       count = 0;

int findById(int id) {
    for (int i = 0; i < count; i++)
        if (inv[i]->getId() == id) return i;
    return -1;
}

void printLine() {
    cout << "  -------------------------------------------------------\n";
}

void printHeader(const string& t) {
    cout << "\n  =======================================================\n";
    cout << "   " << t << "\n";
    cout << "  =======================================================\n";
}

// ─────────────────────────────────────────────
//  MENU FUNCTIONS
// ─────────────────────────────────────────────

// 1. ADD MEDICINE
void addMedicine() {
    printHeader("ADD NEW MEDICINE");

    if (count >= MAX) { cout << "  [X] Inventory full!\n"; return; }

    cout << "  Medicine Type:\n";
    cout << "    1. Tablet\n    2. Syrup\n    3. Injection\n    4. Controlled Medicine\n";
    cout << "  Choice: ";
    int type; cin >> type;
    if (type < 1 || type > 4) { cout << "  [X] Invalid type.\n"; return; }

    int    id, qty;
    double price;
    string name, composition, expiry;

    cout << "\n  --- Basic Information ---\n";
    cout << "  Enter ID       : "; cin >> id;

    if (findById(id) != -1) {
        cout << "  [X] ID already exists!\n"; return;
    }

    cin.ignore();
    cout << "  Enter Name     : "; getline(cin, name);
    cout << "  Enter Price    : Rs."; cin >> price;
    cout << "  Enter Quantity : "; cin >> qty;
    cin.ignore();
    cout << "  Composition    : "; getline(cin, composition);
    cout << "  Expiry (YYYY-MM-DD): "; cin >> expiry;

    if (type == 1) {
        int dosage, strips;
        cout << "  Dosage (mg)    : "; cin >> dosage;
        cout << "  Pills/Strip    : "; cin >> strips;
        inv[count++] = new Tablet(id, name, price, qty, composition, expiry, dosage, strips);

    } else if (type == 2) {
        int vol; double dose;
        cout << "  Volume (ml)    : "; cin >> vol;
        cout << "  Dose per ml    : "; cin >> dose;
        inv[count++] = new Syrup(id, name, price, qty, composition, expiry, vol, dose);

    } else if (type == 3) {
        double conc, temp;
        cout << "  Concentration (mg/ml): "; cin >> conc;
        cout << "  Storage Temp (C)     : "; cin >> temp;
        inv[count++] = new Injection(id, name, price, qty, composition, expiry, conc, temp);

    } else {
        int dosage, strips, sch; bool rx;
        cout << "  Dosage (mg)    : "; cin >> dosage;
        cout << "  Pills/Strip    : "; cin >> strips;
        cout << "  Schedule Class : "; cin >> sch;
        cout << "  Rx Required? (1=Yes/0=No): "; cin >> rx;
        inv[count++] = new ControlledMedicine(id, name, price, qty,
                                               composition, expiry,
                                               dosage, strips, sch, rx);
    }

    cout << "  [OK] Medicine added successfully!\n";
}

// 2. REMOVE MEDICINE
void removeMedicine() {
    printHeader("REMOVE MEDICINE");

    cout << "  Enter Medicine ID to remove: "; int id; cin >> id;
    int idx = findById(id);

    if (idx == -1) { cout << "  [X] Medicine not found.\n"; return; }

    cout << "\n  Found:\n";
    inv[idx]->display();
    cout << "\n  Confirm delete? (1=Yes / 0=No): "; int confirm; cin >> confirm;

    if (confirm == 1) {
        string name = inv[idx]->getName();
        delete inv[idx];
        // Shift array
        for (int i = idx; i < count - 1; i++)
            inv[i] = inv[i + 1];
        count--;
        cout << "  [OK] '" << name << "' removed from inventory.\n";
    } else {
        cout << "  [--] Deletion cancelled.\n";
    }
}

// 3. VIEW ALL
void viewAll() {
    printHeader("COMPLETE MEDICINE INVENTORY");

    if (count == 0) { cout << "  No medicines in inventory.\n"; return; }

    int tablets = 0, syrups = 0, injections = 0, controlled = 0;
    double totalValue = 0;

    for (int i = 0; i < count; i++) {
        inv[i]->display();
        totalValue += inv[i]->getPrice() * inv[i]->getQuantity();
        if      (inv[i]->getType() == "TABLET")     tablets++;
        else if (inv[i]->getType() == "SYRUP")      syrups++;
        else if (inv[i]->getType() == "INJECTION")  injections++;
        else if (inv[i]->getType() == "CONTROLLED") controlled++;
    }

    printLine();
    cout << "  Total Medicines : " << count << "\n";
    cout << "  Tablets         : " << tablets << "\n";
    cout << "  Syrups          : " << syrups << "\n";
    cout << "  Injections      : " << injections << "\n";
    cout << "  Controlled      : " << controlled << "\n";
    cout << fixed << setprecision(2);
    cout << "  Inventory Value : Rs." << totalValue << "\n";
}

// 4. SEARCH
void searchMedicine() {
    printHeader("SEARCH MEDICINE");

    cout << "  1. By ID\n  2. By Name\n  Choice: "; int ch; cin >> ch;

    int idx = -1;
    if (ch == 1) {
        cout << "  Enter ID: "; int id; cin >> id;
        idx = findById(id);
    } else {
        cin.ignore();
        cout << "  Enter Name: "; string n; getline(cin, n);
        for (int i = 0; i < count; i++)
            if (inv[i]->getName() == n) { idx = i; break; }
    }

    if (idx == -1) cout << "  [X] Not found.\n";
    else {
        inv[idx]->display();
        inv[idx]->checkExpiry();
    }
}

// 5. DISPENSE + BILL
void dispenseMedicine() {
    printHeader("DISPENSE MEDICINE & GENERATE BILL");

    cout << "  Patient Name : "; string patient; cin.ignore(); getline(cin, patient);
    cout << "  Medicine ID  : "; int id; cin >> id;
    int idx = findById(id);

    if (idx == -1) { cout << "  [X] Medicine not found.\n"; return; }

    inv[idx]->display();
    inv[idx]->checkExpiry();

    // If Controlled — verify Rx
    ControlledMedicine* cm = dynamic_cast<ControlledMedicine*>(inv[idx]);
    string rxId = "";
    if (cm) {
        cout << "  Prescription ID : "; cin >> rxId;
        if (!cm->verifyRx(rxId)) return;
    }

    cout << "  Quantity : "; int qty; cin >> qty;
    double total = inv[idx]->calculateTotal(qty);
    bool ok = inv[idx]->dispense(qty);

    if (ok) {
        printLine();
        cout << "  ========== RECEIPT ==========\n";
        cout << "  Patient   : " << patient << "\n";
        cout << "  Medicine  : " << inv[idx]->getName() << "\n";
        cout << "  Type      : " << inv[idx]->getType() << "\n";
        cout << "  Quantity  : " << qty << "\n";
        cout << fixed << setprecision(2);
        cout << "  Unit Price: Rs." << inv[idx]->getPrice() << "\n";
        cout << "  TOTAL     : Rs." << total << "\n";
        if (!rxId.empty()) cout << "  Rx ID     : " << rxId << "\n";
        cout << "  =============================\n";
    }
}

// 6. ADD STOCK
void addStock() {
    printHeader("ADD STOCK");

    cout << "  Enter Medicine ID: "; int id; cin >> id;
    int idx = findById(id);

    if (idx == -1) { cout << "  [X] Not found.\n"; return; }

    inv[idx]->display();
    cout << "  Quantity to add: "; int qty; cin >> qty;
    inv[idx]->addStock(qty);
}

// 7. EXPIRY REPORT
void expiryReport() {
    printHeader("EXPIRY STATUS — ALL MEDICINES");
    for (int i = 0; i < count; i++)
        inv[i]->checkExpiry();
}

// 8. LOW STOCK REPORT
void lowStockReport() {
    printHeader("LOW STOCK REPORT (Qty <= 5)");
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (inv[i]->isLowStock()) {
            inv[i]->display();
            found = true;
        }
    }
    if (!found) cout << "  All medicines have sufficient stock.\n";
}

// 9. TOTAL SUMMARY
void totalSummary() {
    printHeader("TOTAL INVENTORY SUMMARY");

    if (count == 0) { cout << "  Inventory is empty.\n"; return; }

    int    totalQty   = 0;
    double totalValue = 0;
    int    expired    = 0;
    int    lowStock   = 0;
    string today      = "2026-06-08";

    for (int i = 0; i < count; i++) {
        totalQty   += inv[i]->getQuantity();
        totalValue += inv[i]->getPrice() * inv[i]->getQuantity();
        if (inv[i]->getExpiry() < today) expired++;
        if (inv[i]->isLowStock()) lowStock++;
    }

    cout << fixed << setprecision(2);
    cout << "  Total Medicine Types : " << count       << "\n";
    cout << "  Total Units in Stock : " << totalQty    << "\n";
    cout << "  Total Inventory Value: Rs." << totalValue << "\n";
    cout << "  Expired Medicines    : " << expired     << "\n";
    cout << "  Low Stock Medicines  : " << lowStock    << "\n";
}

// 10. PHARMACIST PANEL (Friend Class Demo)
void pharmacistPanel() {
    printHeader("PHARMACIST PANEL — PRIVATE DATA ACCESS");

    string name, license;
    cin.ignore();
    cout << "  Pharmacist Name   : "; getline(cin, name);
    cout << "  License Number    : "; getline(cin, license);

    Pharmacist ph(name, license);

    cout << "  Enter Medicine ID : "; int id; cin >> id;
    int idx = findById(id);

    if (idx == -1) { cout << "  [X] Not found.\n"; return; }

    ph.viewPrivateData(*inv[idx]);
}

// ─────────────────────────────────────────────
//  MAIN MENU
// ─────────────────────────────────────────────
void showMenu() {
    cout << "\n  =======================================================\n";
    cout << "         PHARMACY MANAGEMENT SYSTEM\n";
    cout << "  =======================================================\n";
    cout << "   1.  Add Medicine\n";
    cout << "   2.  Remove Medicine\n";
    cout << "   3.  View All Medicines\n";
    cout << "   4.  Search Medicine\n";
    cout << "   5.  Dispense Medicine & Generate Bill\n";
    cout << "   6.  Add Stock\n";
    cout << "   7.  Expiry Report\n";
    cout << "   8.  Low Stock Report\n";
    cout << "   9.  Total Inventory Summary\n";
    cout << "   10. Pharmacist Panel (Friend Class Demo)\n";
    cout << "   0.  Exit\n";
    cout << "  -------------------------------------------------------\n";
    cout << "  Choice: ";
}

int main() {
    cout << "\n  Welcome to Pharmacy Management System!\n";
    cout << "  Inventory is empty — add medicines to begin.\n";

    int ch;
    do {
        showMenu();
        cin >> ch;

        switch (ch) {
            case 1:  addMedicine();      break;
            case 2:  removeMedicine();   break;
            case 3:  viewAll();          break;
            case 4:  searchMedicine();   break;
            case 5:  dispenseMedicine(); break;
            case 6:  addStock();         break;
            case 7:  expiryReport();     break;
            case 8:  lowStockReport();   break;
            case 9:  totalSummary();     break;
            case 10: pharmacistPanel();  break;
            case 0:  cout << "\n  Goodbye!\n\n"; break;
            default: cout << "  [X] Invalid choice.\n";
        }
    } while (ch != 0);

    // Memory cleanup
    for (int i = 0; i < count; i++) delete inv[i];
    return 0;
}
