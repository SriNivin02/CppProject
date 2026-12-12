#include <iostream>
#include <string>      
#include <vector>      
#include <queue>    
#include <stack>       
#include <map>         
#include <algorithm>   
#include <fstream>     
#include <stdexcept>   
#include <cstdlib>     
#include <cctype>      
using namespace std;

const double MAX_ACRES = 1000;  
const int MAX_LOAD = 3;         

string readLine() {
    string s;
    if (!getline(cin, s)) {              
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
    return s;
}

bool isNumber(const string& s, bool allowDot) {
    if (s.empty() || s.size() > 9) return false;
    int start = 0;
    if (s[0] == '-') start = 1;
    if ((int)s.size() == start) return false;      

    int dots = 0;
    for (int i = start; i < (int)s.size(); i++) {
        if (s[i] == '.' && allowDot) {
            dots++;
            if (dots > 1) return false;           
        }
        else if (s[i] < '0' || s[i] > '9') {
            return false;                    
        }
    }
    return true;
}

string readField(const string& label) {
    cout << label << ": ";
    string s = readLine();
    if (s.empty() || s.find('|') != string::npos)
        throw string(label + " cannot be blank or contain '|'!");
    return s;
}

int readInt(const string& prompt = "") {
    cout << prompt;
    string s = readLine();
    if (!isNumber(s, false))
        throw string("Please enter a valid number!");
    return atoi(s.c_str());
}

double readAcres(const string& label) {
    cout << label << ": ";
    string s = readLine();
    if (!isNumber(s, true))
        throw string("Acres must be a valid number!");
    double acres = atof(s.c_str());
    if (acres <= 0 || acres > MAX_ACRES)
        throw string("Acres must be greater than 0 and at most 1000!");
    return acres;
}

template <typename T>
int findById(const vector<T>& list, const string& id) {
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[i].getId() == id) return i;
    }
    return -1;
}

class Person {
protected:                      
    string id, name, location;
public:
    Person(string i = "", string n = "", string l = "") {
        id = i;
        name = n;
        location = l;
    }
    virtual ~Person() {}
    virtual void show() const = 0;
    virtual void modify() = 0;

    string getId() const { return id; }
    string getName() const { return name; }
    string getLocation() const { return location; }
};

class Farmer : public Person {
    string crop;
    double acres;
public:
    Farmer(string i = "", string n = "", string l = "", string c = "", double a = 0)
        : Person(i, n, l) {
        crop = c;
        acres = a;
    }

    string getCrop() const { return crop; }
    double getAcres() const { return acres; }

    void show() const override {
        cout << "[Farmer] ID: " << id << " | Name: " << name
             << " | Location: " << location << " | Crop: " << crop
             << " | Acres: " << acres << endl;
    }

    void modify() override {
        string n = readField("New Name");
        string l = readField("New Location");
        string c = readField("New Crop");
        double a = readAcres("New Acres");
        name = n;
        location = l;
        crop = c;
        acres = a;
    }
};

class Officer : public Person {
    string specialty;
    int load;
public:
    Officer(string i = "", string n = "", string l = "", string s = "")
        : Person(i, n, l) {
        specialty = s;
        load = 0;
    }

    string getSpecialty() const { return specialty; }
    bool isFull() const { return load >= MAX_LOAD; }
    void addLoad() { load++; }
    void removeLoad() { if (load > 0) load--; }

    void show() const override {
        cout << "[Officer] ID: " << id << " | Name: " << name
             << " | Zone: " << location << " | Specialty: " << specialty
             << " | Load: " << load << "/" << MAX_LOAD << endl;
    }

    void modify() override {
        string n = readField("New Name");
        string l = readField("New Zone");
        string s = readField("New Specialty");
        name = n;
        location = l;
        specialty = s;
    }
};

class DiseaseReport {
public:
    string reportId, farmerId, crop, location, symptoms;
    string severity, advisory, officerId, outcome, status;

    DiseaseReport(string r = "", string f = "", string c = "", string l = "",
                  string s = "", string sev = "Low") {
        reportId = r;
        farmerId = f;
        crop = c;
        location = l;
        symptoms = s;
        severity = sev;
        advisory = "Pending";          
        officerId = "Unassigned";      
        outcome = "Not visited";       
        status = "Pending";           
    }

    string getId() const { return reportId; }

    bool isOpen() const { return status == "Pending" || status == "Assigned"; }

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

string classifySymptom(int level) {
    if (level == 1) return "Low";
    if (level == 2) return "Moderate";
    if (level == 3) return "Critical";
    return "Unknown";
}

string classifySymptom(string symptom) {
    for (int i = 0; i < (int)symptom.size(); i++)
        symptom[i] = (char)tolower(symptom[i]);

    if (symptom.find("rot") != string::npos || symptom.find("wilt") != string::npos)
        return "Critical";
    if (symptom.find("spot") != string::npos || symptom.find("yellow") != string::npos)
        return "Moderate";
    return "Low";
}

int severityRank(const string& s) {
    if (s == "Critical") return 3;
    if (s == "Moderate") return 2;
    return 1;
}

int countCritical(const vector<DiseaseReport>& list, int index = 0) {
    if (index >= (int)list.size()) return 0;          
    int mine = (list[index].severity == "Critical") ? 1 : 0;
    return mine + countCritical(list, index + 1);      
}

bool severityFirst(const DiseaseReport& a, const DiseaseReport& b) {
    if (severityRank(a.severity) != severityRank(b.severity))
        return severityRank(a.severity) > severityRank(b.severity);  
    return a.reportId < b.reportId;                                   
}

bool idFirst(const DiseaseReport& a, const DiseaseReport& b) {
    return a.reportId < b.reportId;
}

vector<Farmer> farmers;
vector<Officer> officers;
vector<DiseaseReport> reports;
queue<string> pendingQueue;      
stack<string> completedStack;    

int countStatus(const string& status) {
    int count = 0;
    for (int i = 0; i < (int)reports.size(); i++)
        if (reports[i].status == status) count++;
    return count;
}

void releaseOfficer(const string& officerId) {
    int idx = findById(officers, officerId);
    if (idx != -1) officers[idx].removeLoad();
}

void saveData() {
    ofstream fout("farmers.txt");
    if (!fout) throw runtime_error("Cannot open farmers.txt for writing");
    for (int i = 0; i < (int)farmers.size(); i++) {
        fout << farmers[i].getId() << "|" << farmers[i].getName() << "|"
             << farmers[i].getLocation() << "|" << farmers[i].getCrop() << "|"
             << farmers[i].getAcres() << endl;
    }
    fout.close();

    ofstream fout2("officers.txt");
    if (!fout2) throw runtime_error("Cannot open officers.txt for writing");
    for (int i = 0; i < (int)officers.size(); i++) {
        fout2 << officers[i].getId() << "|" << officers[i].getName() << "|"
              << officers[i].getLocation() << "|" << officers[i].getSpecialty() << endl;
    }
    fout2.close();

    ofstream fout3("reports.txt");
    if (!fout3) throw runtime_error("Cannot open reports.txt for writing");
    for (int i = 0; i < (int)reports.size(); i++) {
        DiseaseReport& r = reports[i];
        fout3 << r.reportId << "|" << r.farmerId << "|" << r.crop << "|"
              << r.location << "|" << r.symptoms << "|" << r.severity << "|"
              << r.advisory << "|" << r.officerId << "|" << r.outcome << "|"
              << r.status << endl;
    }
    fout3.close();

    cout << "Data saved successfully.\n";
}

vector<string> split(const string& line) {
    vector<string> parts;
    size_t start = 0;
    size_t pos = line.find('|', start);
    while (pos != string::npos) {
        parts.push_back(line.substr(start, pos - start));
        start = pos + 1;
        pos = line.find('|', start);
    }
    parts.push_back(line.substr(start));      
    return parts;
}

void loadFarmers() {
    ifstream fin("farmers.txt");
    if (!fin) throw runtime_error("farmers.txt not found");
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        vector<string> p = split(line);
        if (p.size() != 5 || !isNumber(p[4], true))
            throw runtime_error("farmers.txt is corrupted");
        farmers.push_back(Farmer(p[0], p[1], p[2], p[3], atof(p[4].c_str())));
    }
}

void loadOfficers() {
    ifstream fin("officers.txt");
    if (!fin) throw runtime_error("officers.txt not found");
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        vector<string> p = split(line);
        if (p.size() != 4) throw runtime_error("officers.txt is corrupted");
        officers.push_back(Officer(p[0], p[1], p[2], p[3]));
    }
}

void loadReports() {
    ifstream fin("reports.txt");
    if (!fin) throw runtime_error("reports.txt not found");
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        vector<string> p = split(line);
        if (p.size() != 10) throw runtime_error("reports.txt is corrupted");

        DiseaseReport r(p[0], p[1], p[2], p[3], p[4], p[5]);
        r.advisory = p[6];
        r.officerId = p[7];
        r.outcome = p[8];
        r.status = p[9];
        reports.push_back(r);

        if (r.status == "Pending") pendingQueue.push(r.reportId);
        else if (r.status == "Completed") completedStack.push(r.reportId);
        else if (r.status == "Assigned") {
            int o = findById(officers, r.officerId);
            if (o != -1) officers[o].addLoad();
        }
    }
}

void loadData() {
    try { loadFarmers(); }
    catch (const exception& e) { cout << "Load warning: " << e.what() << endl; }

    try { loadOfficers(); }    
    catch (const exception& e) { cout << "Load warning: " << e.what() << endl; }

    try { loadReports(); }
    catch (const exception& e) { cout << "Load warning: " << e.what() << endl; }

    cout << "Loaded: " << farmers.size() << " farmers, " << officers.size()
         << " officers, " << reports.size() << " reports.\n";
}

void writeText(ofstream& f, const string& s) {
    size_t length = s.size();
    f.write((char*)&length, sizeof(length));
    f.write(s.c_str(), length);
}

string readText(ifstream& f) {
    size_t length = 0;
    f.read((char*)&length, sizeof(length));
    if (!f || length > 10000) throw runtime_error("Binary file is corrupted");
    string s(length, ' ');
    f.read(&s[0], length);
    if (!f) throw runtime_error("Binary file is corrupted");
    return s;
}

void binaryTest() {
    if (farmers.empty()) throw string("No farmers to test binary persistence!");

    ofstream out("farmers.dat", ios::binary);
    if (!out) throw runtime_error("Cannot open farmers.dat for writing");
    int count = (int)farmers.size();
    out.write((char*)&count, sizeof(count));
    for (int i = 0; i < count; i++) {
        writeText(out, farmers[i].getId());
        writeText(out, farmers[i].getName());
        writeText(out, farmers[i].getLocation());
        writeText(out, farmers[i].getCrop());
        double acres = farmers[i].getAcres();
        out.write((char*)&acres, sizeof(acres));
    }
    out.close();

    ifstream in("farmers.dat", ios::binary);
    if (!in) throw runtime_error("Cannot open farmers.dat for reading");
    int countBack = 0;
    in.read((char*)&countBack, sizeof(countBack));
    if (!in || countBack != count) throw runtime_error("Binary record count mismatch");

    bool allMatch = true;
    for (int i = 0; i < countBack; i++) {
        string id = readText(in);
        string name = readText(in);
        string loc = readText(in);
        string crop = readText(in);
        double acres = 0;
        in.read((char*)&acres, sizeof(acres));
        if (!in) throw runtime_error("Binary file is corrupted");

        if (id != farmers[i].getId() || name != farmers[i].getName() ||
            loc != farmers[i].getLocation() || crop != farmers[i].getCrop() ||
            acres != farmers[i].getAcres())
            allMatch = false;
    }

    if (allMatch) cout << "Binary persistence OK: " << countBack << " records restored match.\n";
    else cout << "Binary persistence FAILED: records do not match!\n";
}

void farmerMenu() {
    int c = readInt("1.Add  2.Display  3.Search\nChoice: ");

    if (c == 1) {                                   
        string id = readField("Farmer ID");
        if (findById(farmers, id) != -1)
            throw string("Duplicate Farmer ID!");   
        string name = readField("Name");
        string loc = readField("Location");
        string crop = readField("Crop");
        double acres = readAcres("Acres");
        farmers.push_back(Farmer(id, name, loc, crop, acres));
        cout << "Farmer registered!\n";
    }
    else if (c == 2) {                              
        if (farmers.empty()) cout << "No farmers.\n";
        for (int i = 0; i < (int)farmers.size(); i++) farmers[i].show();
    }
    else if (c == 3) {                              
        string id = readField("Enter ID");
        int idx = findById(farmers, id);
        if (idx == -1) throw string("Farmer not found!");
        farmers[idx].show();
    }
    else throw string("Invalid menu choice!");
}

void officerMenu() {
    int c = readInt("1.Add  2.Display\nChoice: ");

    if (c == 1) {
        string id = readField("Officer ID");
        if (findById(officers, id) != -1)
            throw string("Duplicate Officer ID!");
        string name = readField("Name");
        string zone = readField("Zone");
        string spec = readField("Specialty");
        officers.push_back(Officer(id, name, zone, spec));
        cout << "Officer registered!\n";
    }
    else if (c == 2) {
        if (officers.empty()) cout << "No officers.\n";
        for (int i = 0; i < (int)officers.size(); i++) officers[i].show();
    }
    else throw string("Invalid menu choice!");
}

void addReport() {
    string rId = readField("Report ID");
    if (findById(reports, rId) != -1)
        throw string("Duplicate Report ID!");

    string fId = readField("Farmer ID");
    int fIdx = findById(farmers, fId);
    if (fIdx == -1)
        throw string("Farmer not found!");          

    string symptoms = readField("Symptoms");
    int sev = readInt("Severity (1/2/3 or 0=auto): ");
    if (sev < 0 || sev > 3)
        throw string("Severity must be 0, 1, 2 or 3!");

    string severity;
    if (sev == 0) severity = classifySymptom(symptoms);
    else severity = classifySymptom(sev);

    reports.push_back(DiseaseReport(rId, fId, farmers[fIdx].getCrop(),
                                    farmers[fIdx].getLocation(), symptoms, severity));
    pendingQueue.push(rId);                       
    cout << "Report recorded as " << severity << endl;
}

void assignOfficer() {
    if (pendingQueue.empty())
        throw string("No pending reports!");

    string rId = pendingQueue.front();             
    int rIdx = findById(reports, rId);
    cout << "Next Report: " << rId << endl;

    string offId = readField("Officer ID");
    int oIdx = findById(officers, offId);
    if (oIdx == -1)
        throw string("Officer not found!");
    if (officers[oIdx].isFull())
        throw string("Officer is at full capacity (3 reports)!");

    string advice = readField("Advisory");

    reports[rIdx].officerId = offId;
    reports[rIdx].advisory = advice;
    reports[rIdx].status = "Assigned";
    officers[oIdx].addLoad();                      
    pendingQueue.pop();                            
    cout << "Assigned successfully!\n";
}

void updateOutcome() {
    string rId = readField("Report ID");
    int rIdx = findById(reports, rId);
    if (rIdx == -1)
        throw string("Report not found!");

    if (reports[rIdx].status != "Assigned")
        throw string("Invalid status change: report is " + reports[rIdx].status +
                     ", it must be Assigned first!");

    string outcome = readField("Outcome");
    reports[rIdx].outcome = outcome;
    reports[rIdx].status = "Completed";
    releaseOfficer(reports[rIdx].officerId);        
    completedStack.push(rId);                       
    cout << "Updated!\n";
}

void viewReports() {
    if (reports.empty()) cout << "No reports.\n";
    for (int i = 0; i < (int)reports.size(); i++) reports[i].show();

    int open = countStatus("Pending") + countStatus("Assigned");
    cout << "\nTotal: " << reports.size()
         << " | Critical: " << countCritical(reports)
         << " | Pending follow-ups: " << open
         << " | Completed: " << countStatus("Completed")
         << " | Cancelled: " << countStatus("Cancelled") << endl;

    if (!completedStack.empty())
        cout << "Last completed report: " << completedStack.top() << endl;
}

void searchAny() {
    string id = readField("Enter any ID");
    int f = findById(farmers, id);
    int o = findById(officers, id);
    int r = findById(reports, id);

    if (f != -1) farmers[f].show();
    else if (o != -1) officers[o].show();
    else if (r != -1) reports[r].show();
    else throw string("ID not found!");
}

void modifyRecord() {
    string id = readField("Farmer/Officer ID to modify");
    int f = findById(farmers, id);
    int o = findById(officers, id);

    Person* p = NULL;
    if (f != -1) p = &farmers[f];
    else if (o != -1) p = &officers[o];
    else throw string("Record not found!");

    p->modify();
    cout << "Modified!\n";
}

void cancelReport() {
    string rId = readField("Report ID to cancel");
    int rIdx = findById(reports, rId);
    if (rIdx == -1)
        throw string("Report not found!");
    if (!reports[rIdx].isOpen())
        throw string("Cannot cancel a " + reports[rIdx].status + " report!");

    if (reports[rIdx].status == "Assigned") {
        releaseOfficer(reports[rIdx].officerId);    
    }
    else {
        queue<string> newLine;
        while (!pendingQueue.empty()) {
            if (pendingQueue.front() != rId) newLine.push(pendingQueue.front());
            pendingQueue.pop();
        }
        pendingQueue = newLine;
    }

    reports[rIdx].status = "Cancelled";
    cout << "Report cancelled!\n";
}


void summaryMenu() {
    int c = readInt("1.By Crop  2.By Location  3.By Severity  4.Pending Follow-ups\nChoice: ");

    if (c >= 1 && c <= 3) {
        if (reports.empty()) {
            cout << "No data available.\n";
            return;
        }
        map<string, int> tally;
        for (int i = 0; i < (int)reports.size(); i++) {
            if (c == 1) tally[reports[i].crop]++;
            else if (c == 2) tally[reports[i].location]++;
            else tally[reports[i].severity]++;
        }
        map<string, int>::iterator it;
        for (it = tally.begin(); it != tally.end(); ++it)
            cout << it->first << " : " << it->second << endl;
    }
    else if (c == 4) {
        bool found = false;
        for (int i = 0; i < (int)reports.size(); i++) {
            if (reports[i].isOpen()) {
                reports[i].show();
                found = true;
            }
        }
        if (!found) cout << "No pending follow-ups.\n";
    }
    else throw string("Invalid menu choice!");
}

void filterSortMenu() {
    int c = readInt("1.Filter by Crop  2.Filter by Severity  3.Sort by Severity  4.Sort by Report ID\nChoice: ");

    if (c == 1 || c == 2) {
        string key;
        if (c == 1) key = readField("Crop");
        else key = readField("Severity (Low/Moderate/Critical)");

        bool found = false;
        for (int i = 0; i < (int)reports.size(); i++) {
            string value = (c == 1) ? reports[i].crop : reports[i].severity;
            if (value == key) {
                reports[i].show();
                found = true;
            }
        }
        if (!found) cout << "No matching records.\n";
    }
    else if (c == 3 || c == 4) {
        if (reports.empty()) {
            cout << "No reports.\n";
            return;
        }
        vector<DiseaseReport> copy = reports;
        if (c == 3) sort(copy.begin(), copy.end(), severityFirst);
        else sort(copy.begin(), copy.end(), idFirst);
        for (int i = 0; i < (int)copy.size(); i++) copy[i].show();
    }
    else throw string("Invalid menu choice!");
}

int main() {

    cout << "=========================================================\n";
    cout << "   CROP DISEASE REPORTING & FARMER ADVISORY SYSTEM\n";
    cout << "=========================================================\n";

    loadData();                        

    bool running = true;
    while (running) {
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
             << "10. Cancel Report\n"
             << "11. Summary / Pending Reports\n"
             << "12. Filter / Sort Reports\n"
             << "13. Binary File Test\n"
             << "0. Exit without saving\n";

        try {
            int choice = readInt("Choice: ");

            switch (choice) {
                case 0:  running = false; break;
                case 1:  farmerMenu(); break;
                case 2:  officerMenu(); break;
                case 3:  addReport(); break;
                case 4:  assignOfficer(); break;
                case 5:  updateOutcome(); break;
                case 6:  viewReports(); break;
                case 7:  searchAny(); break;
                case 8:  modifyRecord(); break;
                case 9:  saveData(); running = false; break;
                case 10: cancelReport(); break;
                case 11: summaryMenu(); break;
                case 12: filterSortMenu(); break;
                case 13: binaryTest(); break;
                default: throw string("Invalid menu choice!");
            }
        }
        catch (const string& message) {           
            cout << "Error: " << message << endl;
        }
        catch (const exception& e) {              
            cout << "Error: " << e.what() << endl;
        }
    }

    cout << "Thank you!\n";
    return 0;
}