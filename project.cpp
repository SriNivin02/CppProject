#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

// Template function to find any record by ID
template <typename T>
int findIndex(const vector<T>& list, const string& id) {
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[i].getId() == id) return i;
    }
    return -1;
}

// Function Overloading: classify severity by number or keyword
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

// Base Class (Inheritance & Polymorphism)
class Person {
protected:
    string id, name, location;
public:
    Person(string id, string name, string loc) : id(id), name(name), location(loc) {
        if (id.empty() || name.empty() || loc.empty())
            throw string("Fields cannot be empty!");
    }
    virtual ~Person() {}
    virtual void show() const = 0; // Pure virtual function

    string getId() const { return id; }
    string getName() const { return name; }
    string getLocation() const { return location; }
};

// Derived Class 1: Farmer & Farm
class Farmer : public Person {
    string crop;
    double acres;
public:
    Farmer(string id, string name, string loc, string crop, double ac)
        : Person(id, name, loc), crop(crop), acres(ac) {
        if (crop.empty() || ac <= 0) throw string("Invalid crop or acreage!");
    }
    string getCrop() const { return crop; }
    void show() const override {
        cout << "[Farmer] " << id << " | " << name << " | " << location
             << " | Farm: " << crop << " (" << acres << " acres)\n";
    }
};

// Derived Class 2: Agricultural Officer
class Officer : public Person {
    string specialty;
public:
    Officer(string id, string name, string loc, string spec)
        : Person(id, name, loc), specialty(spec) {
        if (spec.empty()) throw string("Specialty cannot be empty!");
    }
    void show() const override {
        cout << "[Officer] " << id << " | " << name << " | Zone: " << location
             << " | Specialty: " << specialty << "\n";
    }
};

// Disease Observation, Advisory & Follow-up Record
class DiseaseReport {
public:
    string reportId, farmerId, crop, location, symptoms, severity, advisory, officerId, outcome, status;

    DiseaseReport(string rId, string fId, string cr, string loc, string sym, string sev)
        : reportId(rId), farmerId(fId), crop(cr), location(loc), symptoms(sym),
          severity(sev), advisory("Pending advisory"), officerId("Unassigned"),
          outcome("Not visited yet"), status("Pending") {
        if (rId.empty() || sym.empty()) throw string("Report ID and symptoms are required!");
    }

    string getId() const { return reportId; }

    void show() const {
        cout << "[Report " << reportId << "] Farmer: " << farmerId
             << " | Crop: " << crop << " | Location: " << location
             << "\n  Symptoms: " << symptoms << " | Severity: " << severity
             << "\n  Advisory: " << advisory << " | Officer: " << officerId
             << "\n  Status  : " << status << " | Outcome: " << outcome << "\n";
    }
};

// Helper functions for STL algorithms
bool sortByName(const Farmer& a, const Farmer& b) { return a.getName() < b.getName(); }
bool isCritical(const DiseaseReport& r) { return r.severity == "Critical"; }

int main() {
    vector<Farmer> farmers;
    vector<Officer> officers;
    vector<DiseaseReport> reports;
    queue<string> pendingQueue; // Queue to process pending reports in order

    cout << "=========================================================\n";
    cout << " CROP DISEASE REPORTING & FARMER ADVISORY SYSTEM\n";
    cout << " Note: Educational record system; not a medical diagnosis.\n";
    cout << "=========================================================\n";

    while (true) {
        cout << "\n1. Register Farmer & Farm\n"
             << "2. Register Agricultural Officer\n"
             << "3. View Farmers & Officers (Polymorphism)\n"
             << "4. Record Disease Observation & Classify Symptoms\n"
             << "5. Assign Officer & Set Advisory (Next in Queue)\n"
             << "6. Update Follow-Up Outcome\n"
             << "7. View All Reports & Summary (STL Algorithms)\n"
             << "0. Exit\nChoice: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a valid number!\n";
            continue;
        }
        cin.ignore(1000, '\n');
        if (choice == 0) break;

        try {
            if (choice == 1) {
                string id, name, loc, crop;
                double ac;
                cout << "Farmer ID: "; getline(cin, id);
                if (findIndex(farmers, id) != -1) throw string("Duplicate Farmer ID!");
                cout << "Name: "; getline(cin, name);
                cout << "Location: "; getline(cin, loc);
                cout << "Crop: "; getline(cin, crop);
                cout << "Farm Acres: "; cin >> ac; cin.ignore(1000, '\n');
                farmers.push_back(Farmer(id, name, loc, crop, ac));
                cout << "Farmer registered!\n";
            }
            else if (choice == 2) {
                string id, name, loc, spec;
                cout << "Officer ID: "; getline(cin, id);
                if (findIndex(officers, id) != -1) throw string("Duplicate Officer ID!");
                cout << "Name: "; getline(cin, name);
                cout << "Zone/Location: "; getline(cin, loc);
                cout << "Specialty: "; getline(cin, spec);
                officers.push_back(Officer(id, name, loc, spec));
                cout << "Officer registered!\n";
            }
            else if (choice == 3) {
                sort(farmers.begin(), farmers.end(), sortByName); // STL sort
                vector<const Person*> people; // Base class pointers
                for (int i = 0; i < (int)farmers.size(); i++) people.push_back(&farmers[i]);
                for (int i = 0; i < (int)officers.size(); i++) people.push_back(&officers[i]);

                if (people.empty()) cout << "No people registered yet.\n";
                for (int i = 0; i < (int)people.size(); i++) people[i]->show();
            }
            else if (choice == 4) {
                string rId, fId, sym;
                int sevChoice;
                cout << "Report ID: "; getline(cin, rId);
                if (findIndex(reports, rId) != -1) throw string("Duplicate Report ID!");
                cout << "Farmer ID: "; getline(cin, fId);
                int fIdx = findIndex(farmers, fId);
                if (fIdx == -1) throw string("Farmer ID not found!");

                cout << "Observed Symptoms: "; getline(cin, sym);
                cout << "Severity (1=Low, 2=Moderate, 3=Critical, 0=Auto-classify): ";
                cin >> sevChoice; cin.ignore(1000, '\n');

                string sev = (sevChoice == 0) ? classifySymptom(sym) : classifySymptom(sevChoice);
                reports.push_back(DiseaseReport(rId, fId, farmers[fIdx].getCrop(),
                                                farmers[fIdx].getLocation(), sym, sev));
                pendingQueue.push(rId);
                cout << "Observation recorded! Classified as: " << sev << "\n";
            }
            else if (choice == 5) {
                if (pendingQueue.empty()) throw string("No pending reports in queue!");
                string rId = pendingQueue.front();
                int rIdx = findIndex(reports, rId);

                string offId, adv;
                cout << "Processing Next Report: " << rId << "\nOfficer ID: ";
                getline(cin, offId);
                if (findIndex(officers, offId) == -1) throw string("Officer ID not found!");
                cout << "Advisory Guidance: "; getline(cin, adv);

                reports[rIdx].officerId = offId;
                reports[rIdx].advisory = adv;
                reports[rIdx].status = "Assigned";
                pendingQueue.pop();
                cout << "Officer assigned and advisory saved!\n";
            }
            else if (choice == 6) {
                string rId, out;
                cout << "Report ID: "; getline(cin, rId);
                int rIdx = findIndex(reports, rId);
                if (rIdx == -1) throw string("Report ID not found!");
                cout << "Follow-up Outcome: "; getline(cin, out);
                reports[rIdx].outcome = out;
                reports[rIdx].status = "Completed";
                cout << "Follow-up outcome updated!\n";
            }
            else if (choice == 7) {
                if (reports.empty()) cout << "No disease reports recorded.\n";
                for (int i = 0; i < (int)reports.size(); i++) reports[i].show();
                int crit = count_if(reports.begin(), reports.end(), isCritical); // STL count_if
                cout << "Total Reports: " << reports.size() << " | Critical Cases: " << crit << "\n";
            }
            else {
                cout << "Invalid choice! Select 0 to 7.\n";
            }
        } catch (const string& err) {
            cout << "Error: " << err << "\n";
        }
    }

    return 0;
}