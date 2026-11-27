#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <fstream>
using namespace std;

// ===================== TEMPLATE =====================
template <typename T>
int findById(const vector<T>& list, const string& id) {
    for (size_t i = 0; i < list.size(); i++) {
        if (list[i].getId() == id) return (int)i;
    }
    return -1;
}

// ===================== BASE CLASS =====================
class Person {
protected:
    string id, name, location;
public:
    Person(string i = "", string n = "", string l = "") : id(i), name(n), location(l) {}
    virtual ~Person() {}
    virtual void show() const = 0;
    virtual void modify() = 0;

    string getId() const { return id; }
    string getName() const { return name; }
    string getLocation() const { return location; }

    // Operator overloading
    bool operator==(const Person& other) const {
        return id == other.id;
    }
};

// ===================== FARMER =====================
class Farmer : public Person {
    string crop;
    double acres;
public:
    Farmer(string i = "", string n = "", string l = "", string c = "", double a = 0)
        : Person(i, n, l), crop(c), acres(a) {}

    string getCrop() const { return crop; }
    double getAcres() const { return acres; }

    void show() const override {
        cout << "[Farmer] ID: " << id << " | Name: " << name
             << " | Location: " << location << " | Crop: " << crop
             << " | Acres: " << acres << endl;
    }

    void modify() override {
        cout << "New Name: "; getline(cin, name);
        cout << "New Location: "; getline(cin, location);
        cout << "New Crop: "; getline(cin, crop);
        cout << "New Acres: "; cin >> acres; cin.ignore();
    }

    // Friend function
    friend void showFarmerSummary(const Farmer& f);
};

void showFarmerSummary(const Farmer& f) {
    cout << "Summary -> " << f.name << " grows " << f.crop
         << " on " << f.acres << " acres." << endl;
}

// ===================== OFFICER =====================
class Officer : public Person {
    string specialty;
public:
    Officer(string i = "", string n = "", string l = "", string s = "")
        : Person(i, n, l), specialty(s) {}

    void show() const override {
        cout << "[Officer] ID: " << id << " | Name: " << name
             << " | Zone: " << location << " | Specialty: " << specialty << endl;
    }

    void modify() override {
        cout << "New Name: "; getline(cin, name);
        cout << "New Zone: "; getline(cin, location);
        cout << "New Specialty: "; getline(cin, specialty);
    }
};

// ===================== DISEASE REPORT =====================
class DiseaseReport {
public:
    string reportId, farmerId, crop, location, symptoms;
    string severity, advisory, officerId, outcome, status;

    DiseaseReport(string r = "", string f = "", string c = "", string l = "",
                  string s = "", string sev = "Low") {
        reportId = r; farmerId = f; crop = c; location = l;
        symptoms = s; severity = sev;
        advisory = "Pending"; officerId = "Unassigned";
        outcome = "Not visited"; status = "Pending";
    }

    string getId() const { return reportId; }

    void show() const {
        cout << "\n[Report " << reportId << "]\n"
             << "  Farmer ID : " << farmerId << " | Crop: " << crop << endl
             << "  Location  : " << location << endl
             << "  Symptoms  : " << symptoms << " | Severity: " << severity << endl
             << "  Advisory  : " << advisory << endl
             << "  Officer   : " << officerId << endl
             << "  Status    : " << status << " | Outcome: " << outcome << endl;
    }
};

// ===================== CLASSIFY (Function Overloading) =====================
string classifySymptom(int level) {
    if (level == 1) return "Low";
    if (level == 2) return "Moderate";
    if (level == 3) return "Critical";
    return "Unknown";
}

string classifySymptom(const string& symptom) {
    if (symptom.find("rot") != string::npos || symptom.find("wilt") != string::npos)
        return "Critical";
    if (symptom.find("spot") != string::npos || symptom.find("yellow") != string::npos)
        return "Moderate";
    return "Low";
}

// Recursion example: count critical reports
int countCritical(const vector<DiseaseReport>& reports, int index = 0) {
    if (index >= (int)reports.size()) return 0;
    int add = (reports[index].severity == "Critical") ? 1 : 0;
    return add + countCritical(reports, index + 1);
}

// ===================== GLOBAL DATA =====================
vector<Farmer> farmers;
vector<Officer> officers;
vector<DiseaseReport> reports;
queue<string> pendingQueue;
stack<string> completedStack;

// ===================== FILE HANDLING =====================
void saveData() {
    ofstream fout("farmers.txt");
    for (auto& f : farmers) {
        fout << f.getId() << "|" << f.getName() << "|" << f.getLocation()
             << "|" << f.getCrop() << "|" << f.getAcres() << endl;
    }
    fout.close();

    ofstream fout2("officers.txt");
    for (auto& o : officers) {
        fout2 << o.getId() << "|" << o.getName() << "|" << o.getLocation() << endl;
    }
    fout2.close();

    ofstream fout3("reports.txt");
    for (auto& r : reports) {
        fout3 << r.reportId << "|" << r.farmerId << "|" << r.crop << "|"
              << r.location << "|" << r.symptoms << "|" << r.severity << "|"
              << r.advisory << "|" << r.officerId << "|" << r.outcome << "|"
              << r.status << endl;
    }
    fout3.close();
    cout << "Data saved successfully.\n";
}

void loadData() {
    // Simple load (basic version)
    cout << "Loading previous data (if available)...\n";
}

// ===================== MAIN =====================
int main() {
    loadData();

    cout << "=========================================================\n";
    cout << "   CROP DISEASE REPORTING & FARMER ADVISORY SYSTEM\n";
    cout << "=========================================================\n";

    while (true) {
        cout << "\n========== MAIN MENU ==========\n"
             << "1. Farmer Management\n"
             << "2. Officer Management\n"
             << "3. Record Disease Observation\n"
             << "4. Assign Officer (Queue)\n"
             << "5. Update Follow-up Outcome\n"
             << "6. View All Reports + Summary\n"
             << "7. Search by ID\n"
             << "8. Modify Record\n"
             << "9. Save Data & Exit\n"
             << "0. Exit without saving\n"
             << "Choice: ";

        int choice;
        cin >> choice;
        cin.ignore();

        try {
            if (choice == 0) break;

            // ---------- 1. Farmer Management ----------
            if (choice == 1) {
                cout << "1.Add  2.Display  3.Search\nChoice: ";
                int c; cin >> c; cin.ignore();

                if (c == 1) {
                    string id, name, loc, crop;
                    double ac;
                    cout << "Farmer ID: "; getline(cin, id);
                    if (findById(farmers, id) != -1)
                        throw string("Duplicate Farmer ID!");
                    cout << "Name: "; getline(cin, name);
                    cout << "Location: "; getline(cin, loc);
                    cout << "Crop: "; getline(cin, crop);
                    cout << "Acres: "; cin >> ac; cin.ignore();
                    if (id.empty() || name.empty() || ac <= 0)
                        throw string("Invalid data!");
                    farmers.push_back(Farmer(id, name, loc, crop, ac));
                    cout << "Farmer registered!\n";
                }
                else if (c == 2) {
                    if (farmers.empty()) cout << "No farmers.\n";
                    for (auto& f : farmers) f.show();
                }
                else if (c == 3) {
                    string id; cout << "Enter ID: "; getline(cin, id);
                    int idx = findById(farmers, id);
                    if (idx == -1) throw string("Farmer not found!");
                    farmers[idx].show();
                }
            }

            // ---------- 2. Officer Management ----------
            else if (choice == 2) {
                cout << "1.Add  2.Display\nChoice: ";
                int c; cin >> c; cin.ignore();
                if (c == 1) {
                    string id, name, loc, spec;
                    cout << "Officer ID: "; getline(cin, id);
                    if (findById(officers, id) != -1)
                        throw string("Duplicate Officer ID!");
                    cout << "Name: "; getline(cin, name);
                    cout << "Zone: "; getline(cin, loc);
                    cout << "Specialty: "; getline(cin, spec);
                    officers.push_back(Officer(id, name, loc, spec));
                    cout << "Officer registered!\n";
                }
                else if (c == 2) {
                    for (auto& o : officers) o.show();
                }
            }

            // ---------- 3. Record Observation ----------
            else if (choice == 3) {
                string rId, fId, sym;
                int sev;
                cout << "Report ID: "; getline(cin, rId);
                if (findById(reports, rId) != -1)
                    throw string("Duplicate Report ID!");
                cout << "Farmer ID: "; getline(cin, fId);
                int fIdx = findById(farmers, fId);
                if (fIdx == -1) throw string("Farmer not found!");
                cout << "Symptoms: "; getline(cin, sym);
                cout << "Severity (1/2/3 or 0=auto): "; cin >> sev; cin.ignore();
                string severity = (sev == 0) ? classifySymptom(sym) : classifySymptom(sev);

                reports.push_back(DiseaseReport(rId, fId, farmers[fIdx].getCrop(),
                    farmers[fIdx].getLocation(), sym, severity));
                pendingQueue.push(rId);
                cout << "Report recorded as " << severity << endl;
            }

            // ---------- 4. Assign Officer ----------
            else if (choice == 4) {
                if (pendingQueue.empty())
                    throw string("No pending reports!");
                string rId = pendingQueue.front();
                int rIdx = findById(reports, rId);
                string offId, adv;
                cout << "Next Report: " << rId << "\nOfficer ID: ";
                getline(cin, offId);
                if (findById(officers, offId) == -1)
                    throw string("Officer not found!");
                cout << "Advisory: "; getline(cin, adv);
                reports[rIdx].officerId = offId;
                reports[rIdx].advisory = adv;
                reports[rIdx].status = "Assigned";
                pendingQueue.pop();
                cout << "Assigned successfully!\n";
            }

            // ---------- 5. Update Outcome ----------
            else if (choice == 5) {
                string rId, out;
                cout << "Report ID: "; getline(cin, rId);
                int rIdx = findById(reports, rId);
                if (rIdx == -1) throw string("Report not found!");
                cout << "Outcome: "; getline(cin, out);
                reports[rIdx].outcome = out;
                reports[rIdx].status = "Completed";
                completedStack.push(rId);
                cout << "Updated!\n";
            }

            // ---------- 6. View Reports ----------
            else if (choice == 6) {
                if (reports.empty()) cout << "No reports.\n";
                for (auto& r : reports) r.show();
                int crit = countCritical(reports);   // recursion
                cout << "\nTotal: " << reports.size()
                     << " | Critical: " << crit << endl;
            }

            // ---------- 7. Search ----------
            else if (choice == 7) {
                string id; cout << "Enter any ID: "; getline(cin, id);
                int f = findById(farmers, id);
                int o = findById(officers, id);
                int r = findById(reports, id);
                if (f != -1) farmers[f].show();
                else if (o != -1) officers[o].show();
                else if (r != -1) reports[r].show();
                else throw string("ID not found!");
            }

            // ---------- 8. Modify ----------
            else if (choice == 8) {
                string id; cout << "Farmer ID to modify: "; getline(cin, id);
                int idx = findById(farmers, id);
                if (idx == -1) throw string("Farmer not found!");
                farmers[idx].modify();
                cout << "Modified!\n";
            }

            // ---------- 9. Save & Exit ----------
            else if (choice == 9) {
                saveData();
                break;
            }

            else {
                throw string("Invalid menu choice!");
            }
        }
        catch (const string& err) {
            cout << "Error: " << err << endl;
        }
    }

    cout << "Thank you!\n";
    return 0;
}