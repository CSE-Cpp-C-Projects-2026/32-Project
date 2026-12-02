#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <list>
#include <set>
#include <map>
#include <queue>
#include <stack>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <memory>
#include <limits>
#include <ctime>
#include <stdexcept>
#include <cctype>

using namespace std;

// Lost and Found Property Registration & Tracking System
// Compile: g++ -std=c++17 main.cpp -o lost_found

const string TEXT_FILE = "lost_found_data.txt";
const string BINARY_FILE = "lost_found_data.dat";

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int readInt(const string& prompt, int minimum, int maximum) {
    while (true) {
        string input = readLine(prompt);
        try {
            size_t used = 0;
            int value = stoi(input, &used);
            if (used != input.size() || value < minimum || value > maximum)
                throw invalid_argument("Value is outside the allowed range.");
            return value;
        } catch (const exception&) {
            cout << "Please enter a valid number (" << minimum << "-" << maximum << ").\n";
        }
    }
}

inline bool isBlank(const string& value) {
    return value.find_first_not_of(" \t\r\n") == string::npos;
}

string lowerText(string value) {
    transform(value.begin(), value.end(), value.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return value;
}

bool validDate(const string& date) {
    // Expected format: YYYY-MM-DD
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
    for (size_t i = 0; i < date.size(); ++i)
        if (i != 4 && i != 7 && !isdigit(static_cast<unsigned char>(date[i]))) return false;
    int month = stoi(date.substr(5, 2));
    int day = stoi(date.substr(8, 2));
    int year = stoi(date.substr(0, 4));
    return year >= 2000 && month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

string readDate(const string& prompt) {
    while (true) {
        string date = readLine(prompt + " (YYYY-MM-DD): ");
        if (validDate(date)) return date;
        cout << "Invalid date format. Please try again.\n";
    }
}

template <typename T>
T* findById(vector<T>& records, int id) {
    for (auto& record : records)
        if (record.id == id) return &record;
    return nullptr;
}

template <typename T>
void showCount(const string& label, const T& container) {
    cout << label << ": " << container.size() << '\n';
}

// Class template for storing a small collection of audit/reference values.
template <typename T>
class RecordBox {
    vector<T> values;
public:
    void add(const T& value) { values.push_back(value); }
    size_t size() const { return values.size(); }
    void display(const string& title) const {
        cout << title << '\n';
        if (values.empty()) cout << "No records available.\n";
        for (const auto& value : values) cout << "  " << value << '\n';
    }
};

// Simple specialization for string references.
template <>
class RecordBox<string> {
    set<string> values;
public:
    void add(const string& value) { if (!isBlank(value)) values.insert(value); }
    size_t size() const { return values.size(); }
    void display(const string& title) const {
        cout << title << '\n';
        if (values.empty()) cout << "No records available.\n";
        for (const auto& value : values) cout << "  " << value << '\n';
    }
};

struct Person {
    int id{};
    string name, phone, email;
};

struct Location {
    int id{};
    string name, description;
};

class ItemReport {
protected:
    int id;
    int ownerOrFinderId;
    string category, description, features, date, time, location;
    string status;
public:
    ItemReport() : id(0), ownerOrFinderId(0), status("Open") {}
    ItemReport(int itemId, int personId, string cat, string desc, string feature,
               string itemDate, string itemTime, string place)
        : id(itemId), ownerOrFinderId(personId), category(move(cat)),
          description(move(desc)), features(move(feature)), date(move(itemDate)),
          time(move(itemTime)), location(move(place)), status("Open") {}
    ItemReport(const ItemReport& other) = default;
    virtual ~ItemReport() = default;

    int getId() const { return id; }
    int getPersonId() const { return ownerOrFinderId; }
    string getCategory() const { return category; }
    string getDescription() const { return description; }
    string getFeatures() const { return features; }
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getLocation() const { return location; }
    string getStatus() const { return status; }
    void setStatus(const string& newStatus) { this->status = newStatus; }
    virtual string reportType() const = 0;
    virtual unique_ptr<ItemReport> clone() const = 0;

    void display() const {
        cout << "\nID: " << id << " | Type: " << reportType()
             << " | Category: " << category << "\nDescription: " << description
             << "\nIdentifying features: " << features
             << "\nDate: " << date << " " << time
             << "\nLocation: " << location << "\nPerson ID: " << ownerOrFinderId
             << "\nStatus: " << status << '\n';
    }

    // Compare reports by ID, used by sorting and duplicate checks.
    bool operator<(const ItemReport& other) const { return id < other.id; }
    friend bool sameLocation(const ItemReport& first, const ItemReport& second) {
        return lowerText(first.location) == lowerText(second.location);
    }

    // Field-wise binary serialization.
    virtual void saveBinary(ostream& out) const {
        writeValue(out, id);
        writeValue(out, ownerOrFinderId);
        writeString(out, category); writeString(out, description);
        writeString(out, features); writeString(out, date);
        writeString(out, time); writeString(out, location);
        writeString(out, status);
        writeString(out, reportType());
    }

    static void writeValue(ostream& out, int value) {
        out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }
    static void writeString(ostream& out, const string& value) {
        size_t length = value.size();
        out.write(reinterpret_cast<const char*>(&length), sizeof(length));
        out.write(value.data(), static_cast<streamsize>(length));
    }
};

class LostReport : public ItemReport {
public:
    using ItemReport::ItemReport;
    string reportType() const override { return "Lost"; }
    unique_ptr<ItemReport> clone() const override { return make_unique<LostReport>(*this); }
};

class FoundReport : public ItemReport {
public:
    using ItemReport::ItemReport;
    string reportType() const override { return "Found"; }
    unique_ptr<ItemReport> clone() const override { return make_unique<FoundReport>(*this); }
};

struct Claim {
    int id{}, itemId{}, claimantId{}, staffId{};
    string checklist, remarks, decision, handoverDate;
    bool handedOver = false;
};

struct MatchReview {
    int lostId{}, foundId{};
    int score{};
    string staffRemarks;
    bool confirmed = false;
};

class Staff {
    int id;
    string name, role;
public:
    Staff(int staffId = 1, string staffName = "Main Staff", string staffRole = "Property Desk")
        : id(staffId), name(move(staffName)), role(move(staffRole)) {}
    int getId() const { return id; }
    string getName() const { return name; }
    void display() const { cout << "Staff ID: " << id << " | " << name << " | " << role << '\n'; }
};

class LostFoundSystem {
    vector<Person> people;
    vector<Location> locations;
    vector<unique_ptr<ItemReport>> items;
    vector<Claim> claims;
    vector<MatchReview> reviews;
    list<int> reviewOrder; // keeps the order in which match reviews were created
    vector<Staff> staff;
    queue<int> pendingClaims;
    stack<string> recentActions;
    set<int> usedItemIds;
    map<string, int> categoryCount;
    RecordBox<string> locationReferences;
    int nextPersonId = 1, nextLocationId = 1, nextItemId = 1, nextClaimId = 1;
    int nextStaffId = 1;

    ItemReport* itemById(int id) {
        for (auto& item : items) if (item->getId() == id) return item.get();
        return nullptr;
    }
    const ItemReport* itemById(int id) const {
        for (const auto& item : items) if (item->getId() == id) return item.get();
        return nullptr;
    }
    bool personExists(int id) const { return find_if(people.begin(), people.end(),
        [id](const Person& p) { return p.id == id; }) != people.end(); }
    bool locationExists(const string& name) const {
        return find_if(locations.begin(), locations.end(), [&](const Location& l) {
            return lowerText(l.name) == lowerText(name);
        }) != locations.end();
    }
    bool validTransition(const string& oldStatus, const string& newStatus) const {
        if (oldStatus == newStatus) return true;
        if (oldStatus == "Open") return newStatus == "Potential Match" || newStatus == "Under Verification" || newStatus == "Unclaimed";
        if (oldStatus == "Potential Match") return newStatus == "Under Verification" || newStatus == "Open" || newStatus == "Unclaimed";
        if (oldStatus == "Under Verification") return newStatus == "Returned" || newStatus == "Unclaimed" || newStatus == "Open";
        return false;
    }
    void logAction(const string& action) {
        recentActions.push(action);
        if (recentActions.size() > 20) {
            stack<string> temp;
            while (recentActions.size() > 1) { temp.push(recentActions.top()); recentActions.pop(); }
            recentActions.pop();
            while (!temp.empty()) { recentActions.push(temp.top()); temp.pop(); }
        }
    }

    // Meaningful recursion: search reports from a given position by keyword.
    void recursiveKeywordSearch(size_t index, const string& keyword, bool& found) const {
        if (index >= items.size()) return;
        const ItemReport& item = *items[index];
        string data = lowerText(item.getCategory() + " " + item.getDescription() + " " + item.getFeatures());
        if (data.find(keyword) != string::npos) { item.display(); found = true; }
        recursiveKeywordSearch(index + 1, keyword, found);
    }

    static bool categoryFilter(const ItemReport* item, const string& value) {
        return lowerText(item->getCategory()) == lowerText(value);
    }
    static bool statusFilter(const ItemReport* item, const string& value) {
        return lowerText(item->getStatus()) == lowerText(value);
    }
    void listByFunctionPointer(bool (*filter)(const ItemReport*, const string&), const string& value) const {
        bool found = false;
        for (const auto& item : items) if (filter(item.get(), value)) { item->display(); found = true; }
        if (!found) cout << "No matching records found.\n";
    }

    void saveString(ostream& out, const string& value) const {
        size_t length = value.size();
        out.write(reinterpret_cast<const char*>(&length), sizeof(length));
        out.write(value.data(), static_cast<streamsize>(length));
    }
    bool loadString(istream& in, string& value) {
        size_t length = 0;
        in.read(reinterpret_cast<char*>(&length), sizeof(length));
        if (!in || length > 100000) return false;
        value.assign(length, '\0');
        if (length) in.read(&value[0], static_cast<streamsize>(length));
        return static_cast<bool>(in);
    }

public:
    LostFoundSystem() {
        staff.emplace_back(nextStaffId++, "Main Staff", "Property Desk");
    }
    ~LostFoundSystem() = default;

    void registerPerson() {
        Person p;
        p.id = nextPersonId++;
        p.name = readLine("Enter claimant/finder name: ");
        p.phone = readLine("Enter contact number: ");
        p.email = readLine("Enter email address: ");
        if (isBlank(p.name) || isBlank(p.phone)) throw invalid_argument("Name and contact number are required.");
        people.push_back(p);
        logAction("Registered person " + to_string(p.id));
        cout << "Person registered. Person ID: " << p.id << '\n';
    }

    void addLocation() {
        Location location;
        location.id = nextLocationId++;
        location.name = readLine("Enter location name: ");
        location.description = readLine("Enter location description: ");
        if (isBlank(location.name)) throw invalid_argument("Location name is required.");
        if (locationExists(location.name)) throw invalid_argument("This location already exists.");
        locations.push_back(location);
        locationReferences.add(location.name);
        logAction("Added location " + location.name);
        cout << "Location added. Location ID: " << location.id << '\n';
    }

    void listPeople() const {
        if (people.empty()) { cout << "No people registered.\n"; return; }
        for (const auto& p : people)
            cout << "Person ID: " << p.id << " | Name: " << p.name
                 << " | Phone: " << p.phone << " | Email: " << p.email << '\n';
    }
    void listLocations() const {
        if (locations.empty()) { cout << "No locations registered.\n"; return; }
        for (const auto& l : locations)
            cout << "Location ID: " << l.id << " | " << l.name << " | " << l.description << '\n';
    }

    void registerItem() {
        cout << "\n1. Lost item\n2. Found item\n";
        int type = readInt("Choose report type: ", 1, 2);
        if (people.empty()) throw runtime_error("Register a claimant/finder before adding an item.");
        if (locations.empty()) throw runtime_error("Add a location before adding an item.");
        listPeople();
        int personId = readInt("Enter person ID: ", 1, numeric_limits<int>::max());
        if (!personExists(personId)) throw invalid_argument("Person ID does not exist.");
        listLocations();
        string place = readLine("Enter exact location name: ");
        if (!locationExists(place)) throw invalid_argument("Location does not exist. Add it first.");
        string category = readLine("Enter item category: ");
        string description = readLine("Enter item description: ");
        string features = readLine("Enter identifying features: ");
        string date = readDate("Enter date");
        string time = readLine("Enter time (e.g. 10:30 AM): ");
        if (isBlank(category) || isBlank(description) || isBlank(features) || isBlank(time))
            throw invalid_argument("All item fields are mandatory.");
        int id = nextItemId++;
        if (usedItemIds.count(id)) throw invalid_argument("Duplicate item ID.");
        if (type == 1)
            items.push_back(make_unique<LostReport>(id, personId, category, description, features, date, time, place));
        else
            items.push_back(make_unique<FoundReport>(id, personId, category, description, features, date, time, place));
        usedItemIds.insert(id);
        categoryCount[category]++;
        logAction("Registered " + string(type == 1 ? "Lost" : "Found") + " item " + to_string(id));
        cout << "Item report registered successfully. Item ID: " << id << '\n';
    }

    void showAllItems() const {
        if (items.empty()) { cout << "No item reports available.\n"; return; }
        // Pointer arithmetic is used to visit the dynamically allocated array of vector elements.
        const unique_ptr<ItemReport>* current = items.data();
        for (size_t i = 0; i < items.size(); ++i) (current + i)->get()->display();
    }

    void searchItems() const {
        if (items.empty()) { cout << "No item reports available.\n"; return; }
        cout << "\nSearch by:\n1. Category\n2. Date range\n3. Location\n4. Description/features keyword\n5. Status\n";
        int choice = readInt("Choose: ", 1, 5);
        bool found = false;
        if (choice == 1) {
            string value = readLine("Enter category: ");
            for (const auto& item : items) if (categoryFilter(item.get(), value)) { item->display(); found = true; }
        } else if (choice == 2) {
            string from = readDate("From date"), to = readDate("To date");
            if (from > to) throw invalid_argument("From date must not be later than to date.");
            for (const auto& item : items) if (item->getDate() >= from && item->getDate() <= to) { item->display(); found = true; }
        } else if (choice == 3) {
            string value = lowerText(readLine("Enter location: "));
            for (const auto& item : items) if (lowerText(item->getLocation()) == value) { item->display(); found = true; }
        } else if (choice == 4) {
            string keyword = lowerText(readLine("Enter keyword: "));
            recursiveKeywordSearch(0, keyword, found);
        } else {
            string value = readLine("Enter status (Open/Potential Match/Under Verification/Returned/Unclaimed): ");
            listByFunctionPointer(statusFilter, value);
            return;
        }
        if (!found) cout << "No matching records found.\n";
    }

    int calculateMatchScore(const ItemReport& lost, const ItemReport& found) const {
        int score = 0;
        if (lowerText(lost.getCategory()) == lowerText(found.getCategory())) score += 40;
        if (sameLocation(lost, found)) score += 20;
        if (lost.getDate() == found.getDate()) score += 15;
        string lostWords = lowerText(lost.getDescription() + " " + lost.getFeatures());
        string foundWords = lowerText(found.getDescription() + " " + found.getFeatures());
        istringstream words(lostWords);
        string word;
        while (words >> word) if (word.size() > 2 && foundWords.find(word) != string::npos) score += 5;
        return min(score, 100);
    }

    void findPotentialMatches() {
        bool any = false;
        for (auto& lost : items) {
            if (lost->reportType() != "Lost" || lost->getStatus() == "Returned") continue;
            for (auto& found : items) {
                if (found->reportType() != "Found" || found->getStatus() == "Returned") continue;
                int score = calculateMatchScore(*lost, *found);
                if (score >= 40) {
                    any = true;
                    cout << "\nPossible match (score " << score << "%)\n";
                    lost->display(); found->display();
                    auto existing = find_if(reviews.begin(), reviews.end(), [&](const MatchReview& r) {
                        return r.lostId == lost->getId() && r.foundId == found->getId();
                    });
                    if (existing == reviews.end()) {
                        reviews.push_back({lost->getId(), found->getId(), score, "Waiting for staff review", false});
                        reviewOrder.push_back(lost->getId());
                        if (lost->getStatus() == "Open") lost->setStatus("Potential Match");
                        if (found->getStatus() == "Open") found->setStatus("Potential Match");
                    }
                }
            }
        }
        if (!any) cout << "No potential matches found.\n";
        else cout << "\nPotential matches are suggestions only. Staff must verify them.\n";
    }

    void reviewMatches() {
        if (reviews.empty()) { cout << "No potential matches to review. Run matching first.\n"; return; }
        for (size_t i = 0; i < reviews.size(); ++i) {
            const auto& r = reviews[i];
            cout << i + 1 << ". Lost ID: " << r.lostId << " | Found ID: " << r.foundId
                 << " | Score: " << r.score << "% | "
                 << (r.confirmed ? "Confirmed" : "Pending staff verification") << '\n';
        }
        int number = readInt("Choose review number: ", 1, static_cast<int>(reviews.size()));
        MatchReview& r = reviews[number - 1];
        string remarks = readLine("Enter staff verification remarks: ");
        if (isBlank(remarks)) throw invalid_argument("Verification remarks are required.");
        int decision = readInt("1. Confirm match  2. Reject match: ", 1, 2);
        r.staffRemarks = remarks;
        r.confirmed = (decision == 1);
        if (r.confirmed) {
            ItemReport* lost = itemById(r.lostId);
            ItemReport* found = itemById(r.foundId);
            if (!lost || !found) throw runtime_error("Related item record is missing.");
            lost->setStatus("Under Verification");
            found->setStatus("Under Verification");
        } else {
            if (ItemReport* lost = itemById(r.lostId)) lost->setStatus("Open");
            if (ItemReport* found = itemById(r.foundId)) found->setStatus("Open");
        }
        logAction("Staff reviewed match " + to_string(r.lostId) + "/" + to_string(r.foundId));
        cout << "Staff review saved.\n";
    }

    void createClaim() {
        if (items.empty() || people.empty()) throw runtime_error("Item and person records are required before a claim.");
        showAllItems();
        int itemId = readInt("Enter found item ID to claim: ", 1, numeric_limits<int>::max());
        ItemReport* item = itemById(itemId);
        if (!item || item->reportType() != "Found") throw invalid_argument("Valid found item ID is required.");
        if (item->getStatus() == "Returned") throw invalid_argument("This item has already been handed over.");
        listPeople();
        int personId = readInt("Enter claimant person ID: ", 1, numeric_limits<int>::max());
        if (!personExists(personId)) throw invalid_argument("Claimant ID does not exist.");
        for (const auto& claim : claims)
            if (claim.itemId == itemId && !claim.handedOver && claim.decision != "Rejected")
                throw invalid_argument("A pending claim already exists for this item.");
        Claim claim;
        claim.id = nextClaimId++;
        claim.itemId = itemId;
        claim.claimantId = personId;
        claim.checklist = readLine("Enter ownership verification checklist (e.g. colour/serial number): ");
        claim.remarks = readLine("Enter initial claim remarks: ");
        if (isBlank(claim.checklist) || isBlank(claim.remarks))
            throw invalid_argument("Verification checklist and remarks are required.");
        claim.decision = "Pending";
        claims.push_back(claim);
        pendingClaims.push(claim.id);
        item->setStatus("Under Verification");
        logAction("Created claim " + to_string(claim.id));
        cout << "Claim registered. Claim ID: " << claim.id << '\n';
    }

    void processClaim() {
        if (claims.empty()) { cout << "No claims available.\n"; return; }
        cout << "\nClaims:\n";
        for (const auto& c : claims)
            cout << "Claim ID: " << c.id << " | Item ID: " << c.itemId
                 << " | Claimant ID: " << c.claimantId << " | Decision: " << c.decision << '\n';
        int id = readInt("Enter claim ID to process: ", 1, numeric_limits<int>::max());
        Claim* selected = nullptr;
        for (auto& c : claims) if (c.id == id) selected = &c;
        if (!selected) throw invalid_argument("Claim ID not found.");
        if (selected->handedOver) throw invalid_argument("This claim is already completed.");
        cout << "Available staff:\n";
        for (const auto& s : staff) s.display();
        selected->staffId = staff.front().getId();
        string remarks = readLine("Enter staff decision remarks: ");
        if (isBlank(remarks)) throw invalid_argument("Staff decision remarks are mandatory.");
        int decision = readInt("1. Approve  2. Reject: ", 1, 2);
        selected->remarks += " | Staff: " + remarks;
        selected->decision = decision == 1 ? "Approved" : "Rejected";
        if (decision == 1) {
            ItemReport* item = itemById(selected->itemId);
            if (!item) throw runtime_error("Item record not found.");
            item->setStatus("Under Verification");
            cout << "Claim approved. Use handover option after checking ownership.\n";
        } else {
            if (ItemReport* item = itemById(selected->itemId)) item->setStatus("Open");
            cout << "Claim rejected.\n";
        }
        logAction("Processed claim " + to_string(id));
    }

    void handoverItem() {
        if (claims.empty()) throw runtime_error("No claim records available.");
        int id = readInt("Enter approved claim ID: ", 1, numeric_limits<int>::max());
        Claim* claim = nullptr;
        for (auto& c : claims) if (c.id == id) claim = &c;
        if (!claim) throw invalid_argument("Claim not found.");
        if (claim->decision != "Approved") throw invalid_argument("Only an approved claim can be handed over.");
        if (claim->handedOver) throw invalid_argument("Duplicate handover is prevented.");
        ItemReport* item = itemById(claim->itemId);
        if (!item || item->reportType() != "Found") throw runtime_error("Found item record is missing.");
        string finalRemarks = readLine("Enter final handover verification remarks: ");
        if (isBlank(finalRemarks)) throw invalid_argument("Handover remarks are required.");
        claim->remarks += " | Handover: " + finalRemarks;
        claim->handoverDate = readDate("Enter handover date");
        claim->handedOver = true;
        item->setStatus("Returned");
        logAction("Handed over item " + to_string(item->getId()));
        cout << "Handover completed. Item status changed to Returned.\n";
    }

    void updateItemStatus() {
        showAllItems();
        int id = readInt("Enter item ID: ", 1, numeric_limits<int>::max());
        ItemReport* item = itemById(id);
        if (!item) throw invalid_argument("Item ID not found.");
        cout << "Current status: " << item->getStatus() << '\n';
        cout << "1. Open  2. Potential Match  3. Under Verification  4. Unclaimed\n";
        int choice = readInt("Choose new status: ", 1, 4);
        const string statuses[] = {"", "Open", "Potential Match", "Under Verification", "Unclaimed"};
        string newStatus = statuses[choice];
        if (!validTransition(item->getStatus(), newStatus))
            throw invalid_argument("This status transition is not permitted.");
        item->setStatus(newStatus);
        logAction("Updated item status " + to_string(id));
        cout << "Item status updated.\n";
    }

    void generateReports() const {
        cout << "\nREPORTS\n1. Recent lost reports\n2. Found inventory\n3. Potential matches\n4. Returned items\n5. Unclaimed items\n6. By date range\n7. By location\n8. Summary\n";
        int choice = readInt("Choose report: ", 1, 8);
        bool found = false;
        string from, to, place;
        if (choice == 6) {
            from = readDate("From date"); to = readDate("To date");
            if (from > to) throw invalid_argument("Invalid date range.");
        }
        if (choice == 7) place = lowerText(readLine("Enter location: "));
        for (const auto& item : items) {
            bool include = false;
            switch (choice) {
                case 1: include = item->reportType() == "Lost"; break;
                case 2: include = item->reportType() == "Found"; break;
                case 3: include = item->getStatus() == "Potential Match"; break;
                case 4: include = item->getStatus() == "Returned"; break;
                case 5: include = item->getStatus() == "Unclaimed"; break;
                case 6: include = item->getDate() >= from && item->getDate() <= to; break;
                case 7: include = lowerText(item->getLocation()) == place; break;
                case 8: include = true; break;
            }
            if (include) { item->display(); found = true; }
        }
        if (!found) cout << "No records match this report.\n";
        if (choice == 8) {
            cout << "\nTotal people: " << people.size() << "\nLocations: " << locations.size()
                 << "\nItems: " << items.size() << "\nClaims: " << claims.size()
                 << "\nMatch reviews: " << reviews.size() << '\n';
            int lost = 0, foundItems = 0, returned = 0, unclaimed = 0;
            for (const auto& item : items) {
                if (item->reportType() == "Lost") ++lost; else ++foundItems;
                if (item->getStatus() == "Returned") ++returned;
                if (item->getStatus() == "Unclaimed") ++unclaimed;
            }
            cout << "Lost reports: " << lost << "\nFound reports: " << foundItems
                 << "\nReturned: " << returned << "\nUnclaimed: " << unclaimed << '\n';
            int returnedCount = static_cast<int>(count_if(items.begin(), items.end(), [](const unique_ptr<ItemReport>& item) { return item->getStatus() == "Returned"; }));
            cout << "Returned count (STL count_if): " << returnedCount << '\n';
            if (!items.empty()) {
                auto latest = max_element(items.begin(), items.end(), [](const unique_ptr<ItemReport>& a, const unique_ptr<ItemReport>& b) { return a->getDate() < b->getDate(); });
                cout << "Latest report date: " << (*latest)->getDate() << '\n';
            }
            for (const auto& pair : categoryCount)
                cout << "Category " << pair.first << ": " << pair.second << '\n';
        }
    }

    void sortItems() {
        sort(items.begin(), items.end(), [](const unique_ptr<ItemReport>& a, const unique_ptr<ItemReport>& b) {
            return *a < *b;
        });
        cout << "Item reports sorted by item ID.\n";
        showAllItems();
    }

    void showRecentActions() const {
        if (recentActions.empty()) { cout << "No recent actions in this session.\n"; return; }
        stack<string> copy = recentActions;
        cout << "Recent actions (latest first):\n";
        while (!copy.empty()) { cout << "- " << copy.top() << '\n'; copy.pop(); }
    }

    void saveText() const {
        ofstream out(TEXT_FILE);
        if (!out) throw runtime_error("Unable to open text file for writing.");
        out << people.size() << '\n';
        for (const auto& p : people) out << p.id << '\n' << quoted(p.name) << '\n' << quoted(p.phone) << '\n' << quoted(p.email) << '\n';
        out << locations.size() << '\n';
        for (const auto& l : locations) out << l.id << '\n' << quoted(l.name) << '\n' << quoted(l.description) << '\n';
        out << items.size() << '\n';
        for (const auto& item : items)
            out << item->getId() << '\n' << quoted(item->reportType()) << '\n' << item->getPersonId() << '\n'
                << quoted(item->getCategory()) << '\n' << quoted(item->getDescription()) << '\n'
                << quoted(item->getFeatures()) << '\n' << quoted(item->getDate()) << '\n'
                << quoted(item->getTime()) << '\n' << quoted(item->getLocation()) << '\n'
                << quoted(item->getStatus()) << '\n';
        out << claims.size() << '\n';
        for (const auto& c : claims)
            out << c.id << '\n' << c.itemId << '\n' << c.claimantId << '\n' << c.staffId << '\n'
                << quoted(c.checklist) << '\n' << quoted(c.remarks) << '\n' << quoted(c.decision) << '\n'
                << quoted(c.handoverDate) << '\n' << c.handedOver << '\n';
        out << reviews.size() << '\n';
        for (const auto& r : reviews)
            out << r.lostId << '\n' << r.foundId << '\n' << r.score << '\n'
                << quoted(r.staffRemarks) << '\n' << r.confirmed << '\n';
        if (!out) throw runtime_error("Error while writing text data.");
        cout << "Data saved to " << TEXT_FILE << '\n';
    }

    void loadText() {
        ifstream in(TEXT_FILE);
        if (!in) throw runtime_error("Text data file not found. Save data first.");
        vector<Person> newPeople;
        vector<Location> newLocations;
        vector<unique_ptr<ItemReport>> newItems;
        vector<Claim> newClaims;
        vector<MatchReview> newReviews;
        size_t count;
        if (!(in >> count) || count > 100000) throw runtime_error("Invalid text file.");
        for (size_t i = 0; i < count; ++i) {
            Person p; in >> p.id >> quoted(p.name) >> quoted(p.phone) >> quoted(p.email); newPeople.push_back(p);
        }
        in >> count;
        for (size_t i = 0; i < count; ++i) {
            Location l; in >> l.id >> quoted(l.name) >> quoted(l.description); newLocations.push_back(l);
        }
        in >> count;
        for (size_t i = 0; i < count; ++i) {
            int id, personId; string type, cat, desc, features, date, time, place, status;
            in >> id >> quoted(type) >> personId >> quoted(cat) >> quoted(desc) >> quoted(features)
               >> quoted(date) >> quoted(time) >> quoted(place) >> quoted(status);
            unique_ptr<ItemReport> item;
            if (type == "Lost") item = make_unique<LostReport>(id, personId, cat, desc, features, date, time, place);
            else if (type == "Found") item = make_unique<FoundReport>(id, personId, cat, desc, features, date, time, place);
            else throw runtime_error("Unknown item type in text file.");
            item->setStatus(status); newItems.push_back(move(item));
        }
        in >> count;
        for (size_t i = 0; i < count; ++i) {
            Claim c; in >> c.id >> c.itemId >> c.claimantId >> c.staffId >> quoted(c.checklist)
                >> quoted(c.remarks) >> quoted(c.decision) >> quoted(c.handoverDate) >> c.handedOver;
            newClaims.push_back(c);
        }
        in >> count;
        for (size_t i = 0; i < count; ++i) {
            MatchReview r; in >> r.lostId >> r.foundId >> r.score >> quoted(r.staffRemarks) >> r.confirmed;
            newReviews.push_back(r);
        }
        if (!in) throw runtime_error("Text file is incomplete or damaged.");
        people = move(newPeople); locations = move(newLocations); items = move(newItems);
        claims = move(newClaims); reviews = move(newReviews);
        rebuildIndexes();
        cout << "Text data loaded successfully.\n";
    }

    void saveBinary() const {
        ofstream out(BINARY_FILE, ios::binary);
        if (!out) throw runtime_error("Unable to open binary file for writing.");
        auto writeCount = [&](size_t n) { out.write(reinterpret_cast<const char*>(&n), sizeof(n)); };
        writeCount(people.size());
        for (const auto& p : people) {
            out.write(reinterpret_cast<const char*>(&p.id), sizeof(p.id));
            saveString(out, p.name); saveString(out, p.phone); saveString(out, p.email);
        }
        writeCount(locations.size());
        for (const auto& l : locations) {
            out.write(reinterpret_cast<const char*>(&l.id), sizeof(l.id));
            saveString(out, l.name); saveString(out, l.description);
        }
        writeCount(items.size());
        for (const auto& item : items) item->saveBinary(out);
        writeCount(claims.size());
        for (const auto& c : claims) {
            out.write(reinterpret_cast<const char*>(&c.id), sizeof(c.id));
            out.write(reinterpret_cast<const char*>(&c.itemId), sizeof(c.itemId));
            out.write(reinterpret_cast<const char*>(&c.claimantId), sizeof(c.claimantId));
            out.write(reinterpret_cast<const char*>(&c.staffId), sizeof(c.staffId));
            saveString(out, c.checklist); saveString(out, c.remarks); saveString(out, c.decision); saveString(out, c.handoverDate);
            out.write(reinterpret_cast<const char*>(&c.handedOver), sizeof(c.handedOver));
        }
        writeCount(reviews.size());
        for (const auto& r : reviews) {
            out.write(reinterpret_cast<const char*>(&r.lostId), sizeof(r.lostId));
            out.write(reinterpret_cast<const char*>(&r.foundId), sizeof(r.foundId));
            out.write(reinterpret_cast<const char*>(&r.score), sizeof(r.score));
            saveString(out, r.staffRemarks);
            out.write(reinterpret_cast<const char*>(&r.confirmed), sizeof(r.confirmed));
        }
        if (!out) throw runtime_error("Error while writing binary data.");
        cout << "Data saved to " << BINARY_FILE << '\n';
    }

    void loadBinary() {
        ifstream in(BINARY_FILE, ios::binary);
        if (!in) throw runtime_error("Binary data file not found. Save data first.");
        auto readCount = [&](size_t& n) {
            in.read(reinterpret_cast<char*>(&n), sizeof(n));
            if (!in || n > 100000) throw runtime_error("Invalid binary file.");
        };
        vector<Person> newPeople;
        vector<Location> newLocations;
        vector<unique_ptr<ItemReport>> newItems;
        vector<Claim> newClaims;
        vector<MatchReview> newReviews;
        size_t count = 0;
        readCount(count);
        for (size_t i = 0; i < count; ++i) {
            Person p; in.read(reinterpret_cast<char*>(&p.id), sizeof(p.id));
            if (!loadString(in, p.name) || !loadString(in, p.phone) || !loadString(in, p.email)) throw runtime_error("Damaged binary file.");
            newPeople.push_back(p);
        }
        readCount(count);
        for (size_t i = 0; i < count; ++i) {
            Location l; in.read(reinterpret_cast<char*>(&l.id), sizeof(l.id));
            if (!loadString(in, l.name) || !loadString(in, l.description)) throw runtime_error("Damaged binary file.");
            newLocations.push_back(l);
        }
        readCount(count);
        for (size_t i = 0; i < count; ++i) {
            int id, personId; string cat, desc, features, date, time, place, status, type;
            in.read(reinterpret_cast<char*>(&id), sizeof(id));
            in.read(reinterpret_cast<char*>(&personId), sizeof(personId));
            if (!loadString(in, cat) || !loadString(in, desc) || !loadString(in, features) ||
                !loadString(in, date) || !loadString(in, time) || !loadString(in, place) ||
                !loadString(in, status) || !loadString(in, type)) throw runtime_error("Damaged binary file.");
            unique_ptr<ItemReport> item;
            if (type == "Lost") item = make_unique<LostReport>(id, personId, cat, desc, features, date, time, place);
            else if (type == "Found") item = make_unique<FoundReport>(id, personId, cat, desc, features, date, time, place);
            else throw runtime_error("Unknown item type in binary file.");
            item->setStatus(status); newItems.push_back(move(item));
        }
        readCount(count);
        for (size_t i = 0; i < count; ++i) {
            Claim c;
            in.read(reinterpret_cast<char*>(&c.id), sizeof(c.id));
            in.read(reinterpret_cast<char*>(&c.itemId), sizeof(c.itemId));
            in.read(reinterpret_cast<char*>(&c.claimantId), sizeof(c.claimantId));
            in.read(reinterpret_cast<char*>(&c.staffId), sizeof(c.staffId));
            if (!loadString(in, c.checklist) || !loadString(in, c.remarks) ||
                !loadString(in, c.decision) || !loadString(in, c.handoverDate)) throw runtime_error("Damaged binary file.");
            in.read(reinterpret_cast<char*>(&c.handedOver), sizeof(c.handedOver));
            newClaims.push_back(c);
        }
        readCount(count);
        for (size_t i = 0; i < count; ++i) {
            MatchReview r;
            in.read(reinterpret_cast<char*>(&r.lostId), sizeof(r.lostId));
            in.read(reinterpret_cast<char*>(&r.foundId), sizeof(r.foundId));
            in.read(reinterpret_cast<char*>(&r.score), sizeof(r.score));
            if (!loadString(in, r.staffRemarks)) throw runtime_error("Damaged binary file.");
            in.read(reinterpret_cast<char*>(&r.confirmed), sizeof(r.confirmed));
            newReviews.push_back(r);
        }
        if (!in) throw runtime_error("Binary file is incomplete or damaged.");
        people = move(newPeople); locations = move(newLocations); items = move(newItems);
        claims = move(newClaims); reviews = move(newReviews);
        rebuildIndexes();
        cout << "Binary data loaded successfully.\n";
    }

    void rebuildIndexes() {
        usedItemIds.clear(); categoryCount.clear(); locationReferences = RecordBox<string>();
        nextPersonId = nextLocationId = nextItemId = nextClaimId = 1;
        for (const auto& p : people) nextPersonId = max(nextPersonId, p.id + 1);
        for (const auto& l : locations) { nextLocationId = max(nextLocationId, l.id + 1); locationReferences.add(l.name); }
        for (const auto& item : items) {
            usedItemIds.insert(item->getId()); nextItemId = max(nextItemId, item->getId() + 1);
            categoryCount[item->getCategory()]++;
        }
        for (const auto& c : claims) nextClaimId = max(nextClaimId, c.id + 1);
        while (!pendingClaims.empty()) pendingClaims.pop();
        reviewOrder.clear();
        for (const auto& r : reviews) reviewOrder.push_back(r.lostId);
        for (const auto& c : claims) if (c.decision == "Pending") pendingClaims.push(c.id);
    }

    void menu() {
        while (true) {
            cout << "\n========== LOST AND FOUND SYSTEM ==========\n"
                 << "1. Register claimant/finder\n2. Add location\n3. View people and locations\n"
                 << "4. Register lost/found item\n5. View all item reports\n6. Search items\n"
                 << "7. Find potential matches\n8. Staff review potential matches\n"
                 << "9. Register ownership claim\n10. Process claim\n11. Handover item\n"
                 << "12. Update item status\n13. Generate reports\n14. Sort item reports\n"
                 << "15. Save to text file\n16. Load from text file\n"
                 << "17. Save to binary file\n18. Load from binary file\n"
                 << "19. View recent actions\n0. Exit\n";
            int choice = readInt("Enter your choice: ", 0, 19);
            try {
                switch (choice) {
                    case 1: registerPerson(); break;
                    case 2: addLocation(); break;
                    case 3: listPeople(); listLocations(); break;
                    case 4: registerItem(); break;
                    case 5: showAllItems(); break;
                    case 6: searchItems(); break;
                    case 7: findPotentialMatches(); break;
                    case 8: reviewMatches(); break;
                    case 9: createClaim(); break;
                    case 10: processClaim(); break;
                    case 11: handoverItem(); break;
                    case 12: updateItemStatus(); break;
                    case 13: generateReports(); break;
                    case 14: sortItems(); break;
                    case 15: saveText(); break;
                    case 16: loadText(); break;
                    case 17: saveBinary(); break;
                    case 18: loadBinary(); break;
                    case 19: showRecentActions(); break;
                    case 0: cout << "Thank you for using the system.\n"; return;
                }
            } catch (const exception& e) {
                cerr << "Error: " << e.what() << '\n';
                // Rethrow is demonstrated and caught here to keep the menu running.
                try { throw; }
                catch (const runtime_error& error) { cerr << "System message: " << error.what() << '\n'; }
                catch (const exception& error) { cerr << "Please correct the input and try again: " << error.what() << '\n'; }
            }
        }
    }
};

int main() {
    cout << "LOST AND FOUND PROPERTY REGISTRATION & TRACKING SYSTEM\n";
    LostFoundSystem system;
    system.menu();
    return 0;
}
