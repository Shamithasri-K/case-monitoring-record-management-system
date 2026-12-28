#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <algorithm>
#include <limits>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <utility>

using namespace std;
typedef struct LocationInfo
{
    string area;
    string landmark;
} LocationInfo;

typedef struct ContactInfo
{
    string primary;
    string alternate;
} ContactInfo;

typedef struct CaseTestInput
{
    int expectedScore;
    int actualScore;
} CaseTestInput;

typedef struct ProjectTestCase
{
    int testId;
    string description;
    CaseTestInput result;
    bool passed;
} ProjectTestCase;

class Person
{
	private:
    int age;
    float height;
    string name, gender, complexion, haircolour, idmarks, cloth;

protected:
    void savePersonData(ofstream &out) const
    {
        out << quoted(name) << ' ' << age << ' ' << quoted(gender) << ' '
            << height << ' ' << quoted(complexion) << ' '
            << quoted(haircolour) << ' ' << quoted(idmarks) << ' '
            << quoted(cloth) << '\n';
    }

    bool loadPersonData(ifstream &in)
    {
        return static_cast<bool>(in >> quoted(name) >> age >> quoted(gender)>> height >> quoted(complexion)>> quoted(haircolour) >> quoted(idmarks)>> quoted(cloth));
    }

public:
    static int objectsCreated;

    Person()
	{
		age=0;
		height=0.0f;
		name="Not Available";
		gender="Not Available";
		complexion="Not Available";
		haircolour="Not Available";
		idmarks="Not Available";
		cloth="Not Available";
        ++objectsCreated;
    }

    virtual ~Person() = default;

    static int getObjectsCreated()
    {
        return objectsCreated;
    }

    virtual string getRecordType() const = 0;

    virtual void getDetails()
    {
    	cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n-- Enter Personal Details --\n";
        cout << "Name: ";
        getline(cin, name);
        cout << "Age: ";
        cin >> age;
        cout << "Gender: ";
        cin >> ws;
        getline(cin, gender);
        cout << "Height: ";
        cin >> height;
        cout << "Skin complexion: ";
        cin >> ws;
        getline(cin, complexion);
        cout << "Hair colour: ";
        getline(cin, haircolour);
        cout << "Identification marks: ";
        getline(cin, idmarks);
        cout << "Clothing details: ";
        getline(cin, cloth);
    }

    virtual void displayDetails() const
    {
        cout << "Name: " << name << "\nAge: " << age
             << "\nGender: " << gender << "\nHeight: " << height
             << "\nSkin complexion: " << complexion
             << "\nHair colour: " << haircolour
             << "\nIdentification marks: " << idmarks
             << "\nClothing details: " << cloth << '\n';
    }

    void updateDetails(int choice)
    {
        switch (choice)
        {
        case 1:
            cout << "New name: "; cin >> ws; getline(cin, name); break;
        case 2:
            cout << "New age: "; cin >> age; break;
        case 3:
            cout << "New gender: "; cin >> ws; getline(cin, gender); break;
        case 4:
            cout << "New height: "; cin >> height; break;
        case 5:
            cout << "New complexion: "; cin >> ws; getline(cin, complexion); break;
        case 6:
            cout << "New hair colour: "; cin >> ws; getline(cin, haircolour); break;
        case 7:
            cout << "New identification marks: "; cin >> ws; getline(cin, idmarks); break;
        case 8:
            cout << "New clothing details: "; cin >> ws; getline(cin, cloth); break;
        default:
            throw invalid_argument("Invalid personal-detail choice.");
        }
    }

    void getMatchingDetails(int &a, string &g, float &h, string &s,
                            string &hc, string &id, string &cl) const
    {
        a = age; g = gender; h = height; s = complexion;
        hc = haircolour; id = idmarks; cl = cloth;
    }
};

int Person::objectsCreated = 0;

class MissingPerson : public Person
{
private:
    int caseid;
    string location, date, contact, case_status;

public:
    MissingPerson() : caseid(0), location("Not Available"),
        date("Not Available"), contact("Not Available"),
        case_status("Searching") {}

    string getRecordType() const override { return "Missing Person"; }

    void getDetails() override
    {
        Person::getDetails();
        cout << "\n-- Missing Person Case Details --\nCase ID: ";
        cin >> caseid;
        cout << "Last seen location: "; cin >> ws; getline(cin, location);
        cout << "Date of missing: "; getline(cin, date);
        cout << "Contact details: "; getline(cin, contact);
        cout << "Case status (Searching/Person Found/Case Closed): ";
        getline(cin, case_status);
    }

    void displayDetails() const override
    {
        Person::displayDetails();
        cout << "Record type: " << getRecordType()
             << "\nCase ID: " << caseid
             << "\nLast seen location: " << location
             << "\nDate of missing: " << date
             << "\nContact: " << contact
             << "\nCase status: " << case_status << '\n';
    }

    void updateMissingDetails(int choice)
    {
        switch (choice)
        {
        case 9: cout << "New last seen location: "; cin >> ws; getline(cin, location); break;
        case 10: cout << "New date of missing: "; cin >> ws; getline(cin, date); break;
        case 11: cout << "New contact details: "; cin >> ws; getline(cin, contact); break;
        case 12: cout << "New case status: "; cin >> ws; getline(cin, case_status); break;
        default: throw invalid_argument("Invalid case-detail choice.");
        }
    }

    bool operator==(int id) const { return caseid == id; }
    int getCaseId() const { return caseid; }
    string getCaseStatus() const { return case_status; }
    string getLocation() const { return location; }

    void updateStatus()
    {
        int choice;
        cout << "1. Searching\n2. Person Found\n3. Case Closed\nChoose: ";
        cin >> choice;
        switch (choice)
        {
        case 1: this->case_status = "Searching"; break;
        case 2: this->case_status = "Person Found"; break;
        case 3: this->case_status = "Case Closed"; break;
        default: cout << "Invalid status choice.\n"; return;
        }
        cout << "Case status updated.\n";
    }

    void saveMissingData(ofstream &out) const
    {
        savePersonData(out);
        out << caseid << ' ' << quoted(location) << ' ' << quoted(date)
            << ' ' << quoted(contact) << ' ' << quoted(case_status) << '\n';
    }

    bool loadMissingData(ifstream &in)
    {
        if (!loadPersonData(in)) return false;
        return static_cast<bool>(in >> caseid >> quoted(location)
                                   >> quoted(date) >> quoted(contact)
                                   >> quoted(case_status));
    }

    friend bool checkCaseID(const MissingPerson &, int);
};

bool checkCaseID(const MissingPerson &m, int id)
{
    return id == m.caseid;
}

class FoundPerson : public Person
{
private:
    int caseid;
    string date, location;

public:
    FoundPerson() : caseid(0), date("Not Available"), location("Not Available") {}

    string getRecordType() const override { return "Found Person"; }

    void getDetails() override
    {
        Person::getDetails();
        cout << "\n-- Found Person Details --\nCase ID: ";
        cin >> caseid;
        cout << "Location found: "; cin >> ws; getline(cin, location);
        cout << "Date found: "; getline(cin, date);
    }

    void displayDetails() const override
    {
        Person::displayDetails();
        cout << "Record type: " << getRecordType()
             << "\nCase ID: " << caseid
             << "\nLocation found: " << location
             << "\nDate found: " << date << '\n';
    }

    int getCaseId() const { return caseid; }

    void saveFoundData(ofstream &out) const
    {
        savePersonData(out);
        out << caseid << ' ' << quoted(location) << ' '
            << quoted(date) << '\n';
    }

    bool loadFoundData(ifstream &in)
    {
        if (!loadPersonData(in)) return false;
        return static_cast<bool>(in >> caseid >> quoted(location) >> quoted(date));
    }
};

vector<MissingPerson> missingrecords;
vector<FoundPerson> foundrecords;

struct MatchAlert
{
    int missingcaseid{};
    int foundcaseid{};
    int score{};
    string casestatus;
};

list<MatchAlert> match;
set<pair<int, int>> existingMatches;
map<string, int> areaStatistics;

int calculateScoreValues(int age1, int age2, const string &gender1,
                         const string &gender2, float height1, float height2,
                         const string &skin1, const string &skin2,
                         const string &hair1, const string &hair2,
                         const string &marks1, const string &marks2,
                         const string &cloth1, const string &cloth2)
{
    int score = 0;
    const int weights[7] = {20, 15, 15, 10, 10, 20, 10};

    if (age1 > 0 && age2 > 0 && abs(age1 - age2) <= 5) score += weights[0];
    if (gender1 != "Not Available" && gender2 != "Not Available" && gender1 == gender2) score += weights[1];
    if (height1 > 0 && height2 > 0 && fabs(height1 - height2) <= 5.0f) score += weights[2];
    if (skin1 != "Not Available" && skin2 != "Not Available" && skin1 == skin2) score += weights[3];
    if (hair1 != "Not Available" && hair2 != "Not Available" && hair1 == hair2) score += weights[4];
    if (marks1 != "Not Available" && marks2 != "Not Available" && marks1 == marks2) score += weights[5];
    if (cloth1 != "Not Available" && cloth2 != "Not Available" && cloth1 == cloth2) score += weights[6];
    return score;
}

int calculateMatchScore(const MissingPerson &m, const FoundPerson &f)
{
    int age1, age2;
    float height1, height2;
    string gender1, gender2, skin1, skin2, hair1, hair2, marks1, marks2, cloth1, cloth2;
    m.getMatchingDetails(age1, gender1, height1, skin1, hair1, marks1, cloth1);
    f.getMatchingDetails(age2, gender2, height2, skin2, hair2, marks2, cloth2);
    return calculateScoreValues(age1, age2, gender1, gender2, height1, height2,
                                skin1, skin2, hair1, hair2, marks1, marks2,
                                cloth1, cloth2);
}

MissingPerson *findMissingById(int id)
{
    for (MissingPerson &record : missingrecords)
        if (checkCaseID(record, id)) return &record;
    return nullptr;
}

void displayPerson(const Person *person)
{
    if (person != nullptr) person->displayDetails();
}

int recursiveRecordCount(int index)
{
    if (index >= static_cast<int>(missingrecords.size())) return 0;
    return 1 + recursiveRecordCount(index + 1);
}

bool compareCaseIdAscending(const MissingPerson &a, const MissingPerson &b)
{
    return a.getCaseId() < b.getCaseId();
}

void sortMissingRecords(bool (*comparison)(const MissingPerson &, const MissingPerson &))
{
    sort(missingrecords.begin(), missingrecords.end(), comparison);
}

void addMissing()
{
    MissingPerson *record = new MissingPerson;
    try
    {
        record->getDetails();
        missingrecords.push_back(*record);
        delete record;
        cout << "Missing person record added.\n";
    }
    catch (...)
    {
        delete record;
        throw;
    }
}

void addFound()
{
    FoundPerson *record = new FoundPerson;
    try
    {
        record->getDetails();
        foundrecords.push_back(*record);
        delete record;
        cout << "Found person record added.\n";
    }
    catch (...)
    {
        delete record;
        throw;
    }
}

void viewMissing()
{
    if (missingrecords.empty()) { cout << "No missing records found.\n"; return; }
    for (const MissingPerson &record : missingrecords)
    {
        cout << "\n----------------------------------------\n";
        displayPerson(&record);
    }
}

void viewFound()
{
    if (foundrecords.empty()) { cout << "No found-person records.\n"; return; }
    for (const FoundPerson &record : foundrecords)
    {
        cout << "\n----------------------------------------\n";
        displayPerson(&record);
    }
}

void searchMissing()
{
    int id;
    cout << "Enter missing case ID: ";
    cin >> id;
    MissingPerson *record = findMissingById(id);
    if (record) { cout << "Record found.\n"; displayPerson(record); }
    else cout << "No matching record found.\n";
}

void updateMissing()
{
    int id, choice;
    cout << "Enter case ID to update: ";
    cin >> id;
    MissingPerson *record = findMissingById(id);
    if (!record) { cout << "No matching record found.\n"; return; }

    cout << "\n1.Name  2.Age  3.Gender  4.Height\n"
         << "5.Complexion  6.Hair colour  7.Identification marks  8.Clothing\n"
         << "9.Last seen location  10.Date  11.Contact  12.Case status\nChoice: ";
    cin >> choice;
    if (choice >= 1 && choice <= 8) record->updateDetails(choice);
    else if (choice >= 9 && choice <= 12) record->updateMissingDetails(choice);
    else { cout << "Invalid choice.\n"; return; }
    cout << "Record updated.\n";
}

void deleteMissing()
{
    int id;
    char confirmation;
    cout << "Enter case ID to delete: ";
    cin >> id;
    auto it = find(missingrecords.begin(), missingrecords.end(), id);
    if (it == missingrecords.end()) { cout << "No matching record found.\n"; return; }

    it->displayDetails();
    cout << "Confirm deletion (Y/N): ";
    cin >> confirmation;
    if (confirmation == 'Y' || confirmation == 'y')
    {
        missingrecords.erase(it);
        cout << "Record deleted. Historical match alerts are retained.\n";
    }
    else cout << "Deletion cancelled.\n";
}

void findPotentialMatches()
{
    if (missingrecords.empty() || foundrecords.empty())
    {
        cout << "Insufficient records to find matches.\n";
        return;
    }

    int newAlerts = 0;
    for (const MissingPerson &m : missingrecords)
    {
        for (const FoundPerson &f : foundrecords)
        {
            int score = calculateMatchScore(m, f);
            pair<int, int> key = {m.getCaseId(), f.getCaseId()};
            if (score >= 50 && existingMatches.insert(key).second)
            {
                match.push_back({m.getCaseId(), f.getCaseId(), score, "Pending Verification"});
                ++newAlerts;
            }
        }
    }
    cout << newAlerts << " new match alert(s) generated. Existing alerts were retained.\n";
}

void viewMatchAlerts()
{
    if (match.empty()) { cout << "No match alerts found.\n"; return; }
    for (const MatchAlert &alert : match)
    {
        cout << "\nMissing Case ID: " << alert.missingcaseid
             << "\nFound Case ID: " << alert.foundcaseid
             << "\nSimilarity score: " << alert.score << "/100"
             << "\nVerification status: " << alert.casestatus << '\n';
    }
}

void updateCaseStatus()
{
    int id;
    cout << "Enter missing case ID: ";
    cin >> id;
    MissingPerson *record = findMissingById(id);
    if (!record) { cout << "No matching record found.\n"; return; }
    record->updateStatus();
}

void displayStatistics()
{
    areaStatistics.clear();
    for (const MissingPerson &record : missingrecords)
        ++areaStatistics[record.getLocation()];

    int searching = 0, personFound = 0, closed = 0;
    for (const MissingPerson &record : missingrecords)
    {
        if (record.getCaseStatus() == "Searching") ++searching;
        else if (record.getCaseStatus() == "Person Found") ++personFound;
        else if (record.getCaseStatus() == "Case Closed") ++closed;
    }

    cout << "\n========== CASE STATISTICS ==========\n"
         << "Missing records: " << missingrecords.size()
         << "\nFound records: " << foundrecords.size()
         << "\nHistorical match alerts: " << match.size()
         << "\nSearching: " << searching
         << "\nPersons found: " << personFound
         << "\nCases closed: " << closed
         << "\nTotal objects constructed: " << Person::getObjectsCreated()
         << "\nMissing records counted recursively: " << recursiveRecordCount(0)
         << "\n\nArea-wise missing reports:\n";
    for (const auto &entry : areaStatistics)
        cout << entry.first << ": " << entry.second << '\n';

    if (!match.empty())
    {
        vector<int> scores;
        for (const MatchAlert &alert : match) scores.push_back(alert.score);
        cout << "Highest match score: " << *max_element(scores.begin(), scores.end())
             << "\nLowest match score: " << *min_element(scores.begin(), scores.end())
             << "\nAlerts with score >= 70: "
             << count_if(scores.begin(), scores.end(), [](int s) { return s >= 70; })
             << "\nPerfect-score alerts: " << count(scores.begin(), scores.end(), 100)
             << '\n';
        reverse(scores.begin(), scores.end());
        cout << "Match scores in reverse alert order: ";
        for (int score : scores) cout << score << ' ';
        cout << '\n';
    }
    cout << "=====================================\n";
}

void sortAndShowMissing()
{
    sortMissingRecords(compareCaseIdAscending);
    cout << "Missing records sorted by case ID.\n";
    viewMissing();
}

void searchWithSTLFind()
{
    int id;
    cout << "Enter case ID: ";
    cin >> id;
    auto it = find(missingrecords.begin(), missingrecords.end(), id);
    if (it != missingrecords.end()) it->displayDetails();
    else cout << "Record not found.\n";
}

void saveData()
{
    ofstream missingFile("missing_records.txt");
    ofstream foundFile("found_records.txt");
    ofstream matchFile("match_alerts.txt");

    if (!missingFile.is_open() || !foundFile.is_open() || !matchFile.is_open())
        throw runtime_error("Unable to open one or more files for saving.");

    for (const MissingPerson &record : missingrecords) record.saveMissingData(missingFile);
    for (const FoundPerson &record : foundrecords) record.saveFoundData(foundFile);
    for (const MatchAlert &alert : match)
        matchFile << alert.missingcaseid << ' ' << alert.foundcaseid << ' '
                  << alert.score << ' ' << quoted(alert.casestatus) << '\n';

    if (!missingFile.good() || !foundFile.good() || !matchFile.good())
        throw runtime_error("A file write operation failed.");

    cout << "All records saved successfully.\n";
}

void loadData()
{
    vector<MissingPerson> loadedMissing;
    vector<FoundPerson> loadedFound;
    list<MatchAlert> loadedAlerts;
    set<pair<int, int>> loadedPairs;

    ifstream missingFile("missing_records.txt");
    if (missingFile.is_open())
    {
        MissingPerson record;
        while (record.loadMissingData(missingFile))
        {
            loadedMissing.push_back(record);
            record = MissingPerson();
        }
        if (!missingFile.eof()) throw runtime_error("Error reading missing_records.txt");
    }

    ifstream foundFile("found_records.txt");
    if (foundFile.is_open())
    {
        FoundPerson record;
        while (record.loadFoundData(foundFile))
        {
            loadedFound.push_back(record);
            record = FoundPerson();
        }
        if (!foundFile.eof()) throw runtime_error("Error reading found_records.txt");
    }

    ifstream matchFile("match_alerts.txt");
    if (matchFile.is_open())
    {
        MatchAlert alert;
        while (matchFile >> alert.missingcaseid >> alert.foundcaseid
                         >> alert.score >> quoted(alert.casestatus))
        {
            loadedAlerts.push_back(alert);
            loadedPairs.insert({alert.missingcaseid, alert.foundcaseid});
        }
        if (!matchFile.eof()) throw runtime_error("Error reading match_alerts.txt");
    }

    missingrecords.swap(loadedMissing);
    foundrecords.swap(loadedFound);
    match.swap(loadedAlerts);
    existingMatches.swap(loadedPairs);

    cout << "Data loading completed. Missing: " << missingrecords.size()
         << ", Found: " << foundrecords.size()
         << ", Alerts: " << match.size() << '\n';
}

void showTestCaseOverview()
{
    const string na = "Not Available";
    int actualScores[4] = {
        calculateScoreValues(0, 0, na, na, 0, 0, na, na, na, na, na, na, na, na),
        calculateScoreValues(20, 23, na, na, 0, 0, na, na, na, na, na, na, na, na),
        calculateScoreValues(0, 0, "Female", "Female", 0, 0, na, na, na, na, na, na, na, na),
        calculateScoreValues(20, 40, "Male", "Female", 0, 0, na, na, na, na, na, na, na, na)
    };
    const int expectedScores[4] = {0, 20, 15, 0};

    ProjectTestCase tests[4] = {
        {1, "All details unavailable", {expectedScores[0], actualScores[0]}, false},
        {2, "Age within five years", {expectedScores[1], actualScores[1]}, false},
        {3, "Matching gender", {expectedScores[2], actualScores[2]}, false},
        {4, "No matching details", {expectedScores[3], actualScores[3]}, false}
    };
    int testMatrix[4][2];
    int passed = 0, failed = 0;
    cout << "\n========== TEST CASE OVERVIEW ==========\n";
    for (int i = 0; i < 4; ++i)
    {
        testMatrix[i][0] = tests[i].result.expectedScore;
        testMatrix[i][1] = tests[i].result.actualScore;
        tests[i].passed = (testMatrix[i][0] == testMatrix[i][1]);
        if (tests[i].passed) ++passed; else ++failed;
        cout << "Test " << tests[i].testId << ": " << tests[i].description
             << " | Expected: " << testMatrix[i][0]
             << " | Actual: " << testMatrix[i][1]
             << " | " << (tests[i].passed ? "PASS" : "FAIL") << '\n';
    }
    cout << "Number of test cases: " << (passed + failed);
	cout<< " | Passed: " << passed << " | Failed: " << failed << '\n';
    cout << "========================================\n";
}

void showMenu()
{
    cout << "\n===== MISSING PERSON ALERT AND MATCH SYSTEM =====\n"
         << "1. Add missing person record\n"
         << "2. View missing person records\n"
         << "3. Search missing person\n"
         << "4. Update missing person details\n"
         << "5. Delete missing person record\n"
         << "6. Register found person\n"
         << "7. View found person records\n"
         << "8. Find potential matches\n"
         << "9. View match alerts\n"
         << "10. Update case status\n"
         << "11. Display case statistics\n"
         << "12. Save all records\n"
         << "13. Load saved records\n"
         << "14. Sort missing records by case ID\n"
         << "15. Search\n"
         << "16. Show test-case overview\n"
         << "17. Exit\n";
}

int main()
{
    int choice = 0;
    do
    {
        try
        {
            showMenu();
            cout << "Enter your choice: ";
            if (!(cin >> choice))
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                throw runtime_error("Please enter a valid numeric menu choice.");
            }

            switch (choice)
            {
            case 1:
				addMissing();
				break;
            case 2:
				viewMissing();
				break;
            case 3:
				searchMissing();
				break;
            case 4:
				updateMissing();
				break;
            case 5:
				deleteMissing();
				break;
            case 6:
				addFound();
				break;
            case 7:
				viewFound();
				break;
            case 8:
				findPotentialMatches();
				break;
            case 9:
				viewMatchAlerts();
				break;
            case 10:
				updateCaseStatus();
				break;
            case 11:
				displayStatistics();
				break;
            case 12:
				saveData();
				break;
            case 13:
				loadData();
				break;
            case 14:
				sortAndShowMissing();
				break;
            case 15:
				searchWithSTLFind();
				break;
            case 16:
				showTestCaseOverview();
				break;
            case 17:
                saveData();
                cout << "Program closed. Records saved.\n";
                break;
            default:
                cout << "Invalid menu choice. Choose 1-17.\n";
            }
        }
        catch (const exception &error)
        {
            cout << "Error: " << error.what() << '\n';
        }
    } while (choice != 17);

    return 0;
}
