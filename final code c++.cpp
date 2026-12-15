#include <iostream>

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <queue>
using namespace std;
// Simple record structures used by the system.
struct Person {
    int id;
    string name, phone, email;
};
struct Location {
    int id;
    string name;
};
struct Item {
    int id;
    int personId;
    string category, description, features;
    string date, time, location, type, status;
    string remarks;
};
struct Claim {
    int id;
    int itemId;
    int personId;
    string checklist, decision, date;
};
class LostFoundSystem {
private:
    vector<Person> people;
    vector<Location> locations;
    vector<Item> items;
    vector<Claim> claims;
    queue<int> waitingClaims;
    int nextPersonId = 1;
    int nextLocationId = 1;
    int nextItemId = 1;
    int nextClaimId = 1;
    int findPerson(int id) {
        for (int i = 0; i < (int)people.size(); i++)
            if (people[i].id == id) return i;
        return -1;
    }
    int findLocation(string name) {
        for (int i = 0; i < (int)locations.size(); i++)
            if (locations[i].name == name) return i;
        return -1;
    }
    int findItem(int id) {
        for (int i = 0; i < (int)items.size(); i++)
            if (items[i].id == id) return i;
        return -1;
    }
    int findClaim(int id) {
        for (int i = 0; i < (int)claims.size(); i++)
            if (claims[i].id == id) return i;
        return -1;
    }
    bool blank(string value) {
        return value.find_first_not_of(" \t\n") == string::npos;
    }
    string getLine(string message) {
        string value;
        cout << message;
        getline(cin, value);
        if (blank(value))
            throw invalid_argument("This field cannot be blank.");
        if (value.find('|') != string::npos)
            throw invalid_argument("Do not use the | symbol.");
        return value;
    }
    int getNumber(string message) {
        string value;
        cout << message;
        getline(cin, value);
        stringstream ss(value);
        int number;
        char extra;
        if (!(ss >> number) || (ss >> extra))
            throw invalid_argument("Please enter a valid whole number.");
        return number;
    }
    void showItem(const Item &item) {
        cout << "\nItem ID      : " << item.id;
        cout << "\nReport type  : " << item.type;
        cout << "\nCategory     : " << item.category;
        cout << "\nDescription  : " << item.description;
        cout << "\nFeatures     : " << item.features;
        cout << "\nDate and time: " << item.date << " " << item.time;
        cout << "\nLocation     : " << item.location;
        cout << "\nPerson ID    : " << item.personId;
        cout << "\nStatus       : " << item.status << "\n";
    }
    // These functions write each string separately to avoid saving raw structures.
    void writeString(ofstream &file, const string &value) {
        int length = (int)value.size();
        file.write((char*)&length, sizeof(length));
        file.write(value.c_str(), length);
    }
    bool readString(ifstream &file, string &value) {
        int length;
        file.read((char*)&length, sizeof(length));
        if (!file || length < 0 || length > 100000) return false;
        value.resize(length);
        if (length > 0) file.read(&value[0], length);
        return (bool)file;
    }
public:
    void registerPerson() {
        Person p;
        p.id = nextPersonId++;
        p.name = getLine("Enter name: ");
        p.phone = getLine("Enter phone number: ");
        p.email = getLine("Enter email: ");
        people.push_back(p);
        cout << "Person registered. Person ID: " << p.id << "\n";
    }
    void addLocation() {
        Location l;
        l.name = getLine("Enter location name: ");
        if (findLocation(l.name) != -1)
            throw invalid_argument("This location is already registered.");
        l.id = nextLocationId++;
        locations.push_back(l);
        cout << "Location added. Location ID: " << l.id << "\n";
    }
    void showPeopleAndLocations() {
        cout << "\n--- Registered People ---\n";
        if (people.empty()) cout << "No people found.\n";
        for (int i = 0; i < (int)people.size(); i++)
            cout << people[i].id << " - " << people[i].name << " - " << people[i].phone << "\n";
        cout << "\n--- Locations ---\n";
        if (locations.empty()) cout << "No locations found.\n";
        for (int i = 0; i < (int)locations.size(); i++)
            cout << locations[i].id << " - " << locations[i].name << "\n";
    }
    void registerItem() {
        if (people.empty()) throw runtime_error("Register a person before adding an item.");
        if (locations.empty()) throw runtime_error("Add a location before adding an item.");
        Item item;
        cout << "1. Lost item\n2. Found item\n";
        int choice = getNumber("Choose report type: ");
        if (choice != 1 && choice != 2) throw invalid_argument("Choose 1 or 2 only.");
        item.type = (choice == 1) ? "Lost" : "Found";
        item.personId = getNumber("Enter registered person ID: ");
        if (findPerson(item.personId) == -1)
            throw invalid_argument("Person ID does not exist.");
        item.location = getLine("Enter registered location name: ");
        if (findLocation(item.location) == -1)
            throw invalid_argument("Location does not exist. Add it first.");
        item.category = getLine("Enter item category: ");
        item.description = getLine("Enter description: ");
        item.features = getLine("Enter identifying features: ");
        item.date = getLine("Enter date (DD-MM-YYYY): ");
        item.time = getLine("Enter time: ");
        item.id = nextItemId++;
        item.status = "Open";
        item.remarks = "Not verified";
        items.push_back(item);
        cout << "Item report saved. Item ID: " << item.id << "\n";
    }
    void showAllItems() {
        if (items.empty()) {
            cout << "No item reports available.\n";
            return;
        }
        for (int i = 0; i < (int)items.size(); i++) showItem(items[i]);
    }
    void searchItem() {
        int id = getNumber("Enter item ID to search: ");
        int index = findItem(id);
        if (index == -1) cout << "Item not found.\n";
        else showItem(items[index]);
    }
    void updateItem() {
        int id = getNumber("Enter item ID to update: ");
        int index = findItem(id);
        if (index == -1) {
            cout << "Item not found.\n";
            return;
        }
        string newDescription = getLine("Enter the new description: ");
        items[index].description = newDescription;
        cout << "Item description updated.\n";
    }
    void findMatches() {
        bool found = false;
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].type != "Lost") continue;
            for (int j = 0; j < (int)items.size(); j++) {
                if (items[j].type == "Found" &&
                    items[i].category == items[j].category) {
                    cout << "Possible match: Lost item " << items[i].id
                         << " and Found item " << items[j].id << "\n";
                    items[i].status = "Potential Match";
                    items[j].status = "Potential Match";
                    found = true;
                }
            }
        }
        if (!found) cout << "No possible matches found.\n";
        else cout << "These are only possible matches. Staff must verify them.\n";
    }
    void reviewMatch() {
        int id = getNumber("Enter found item ID to review: ");
        int index = findItem(id);
        if (index == -1) throw invalid_argument("Item ID not found.");
        if (items[index].type != "Found" || items[index].status != "Potential Match")
            throw invalid_argument("This item is not waiting for match verification.");
        string answer = getLine("Type yes if the match is verified, otherwise type no: ");
        items[index].remarks = getLine("Enter staff verification remarks: ");
        if (answer == "yes" || answer == "YES") {
            items[index].status = "Under Verification";
            cout << "Match marked for ownership verification.\n";
        } else {
            items[index].status = "Open";
            cout << "Match was not confirmed. Status changed to Open.\n";
        }
    }
    void createClaim() {
        int itemId = getNumber("Enter found item ID: ");
        int itemIndex = findItem(itemId);
        if (itemIndex == -1) throw invalid_argument("Item ID not found.");
        if (items[itemIndex].type != "Found") throw invalid_argument("A claim can be made only for a found item.");
        if (items[itemIndex].status == "Returned") throw invalid_argument("This item was already handed over.");
        int personId = getNumber("Enter claimant person ID: ");
        if (findPerson(personId) == -1) throw invalid_argument("Claimant ID does not exist.");
        for (int i = 0; i < (int)claims.size(); i++)
            if (claims[i].itemId == itemId && claims[i].decision != "Rejected")
                throw invalid_argument("A claim is already registered for this item.");
        Claim c;
        c.id = nextClaimId++;
        c.itemId = itemId;
        c.personId = personId;
        c.checklist = getLine("Enter verification checklist/details: ");
        c.decision = "Pending";
        c.date = "Not handed over";
        claims.push_back(c);
        waitingClaims.push(c.id);
        items[itemIndex].status = "Under Verification";
        cout << "Claim registered. Claim ID: " << c.id << "\n";
    }
    void processClaim() {
        int id = getNumber("Enter claim ID: ");
        int index = findClaim(id);
        if (index == -1) throw invalid_argument("Claim ID not found.");
        if (claims[index].decision != "Pending")
            throw invalid_argument("This claim is not pending.");
        while (!waitingClaims.empty()) {
            int firstIndex = findClaim(waitingClaims.front());
            if (firstIndex != -1 && claims[firstIndex].decision == "Pending")
                break;
            waitingClaims.pop();
        }
        if (!waitingClaims.empty() && waitingClaims.front() != id)
            throw invalid_argument("Process the oldest pending claim first.");
        string answer = getLine("Enter staff decision (approve/reject): ");
        if (answer == "approve") {
            int itemIndex = findItem(claims[index].itemId);
            if (itemIndex == -1) throw runtime_error("Related item record is missing.");
            items[itemIndex].remarks = getLine("Enter staff verification remarks: ");
            items[itemIndex].status = "Under Verification";
            claims[index].decision = "Approved";
            cout << "Claim approved. You can now hand over the item.\n";
        } else if (answer == "reject") {
            claims[index].decision = "Rejected";
            int itemIndex = findItem(claims[index].itemId);
            if (itemIndex != -1) items[itemIndex].status = "Open";
            cout << "Claim rejected.\n";
        } else {
            throw invalid_argument("Enter approve or reject.");
        }
        if (!waitingClaims.empty() && waitingClaims.front() == id)
            waitingClaims.pop();
    }
    void handoverItem() {
        int claimId = getNumber("Enter approved claim ID: ");
        int index = findClaim(claimId);
        if (index == -1) throw invalid_argument("Claim ID not found.");
        if (claims[index].decision != "Approved") throw invalid_argument("Only an approved claim can be handed over.");
        int itemIndex = findItem(claims[index].itemId);
        if (itemIndex == -1) throw runtime_error("Related item record is missing.");
        if (items[itemIndex].status == "Returned") throw invalid_argument("Duplicate handover is not allowed.");
        if (blank(items[itemIndex].remarks) || items[itemIndex].remarks == "Not verified")
            throw invalid_argument("Staff verification remarks are required before handover.");
        claims[index].date = getLine("Enter handover date: ");
        claims[index].decision = "Completed";
        items[itemIndex].status = "Returned";
        cout << "Item handed over successfully.\n";
    }
    void updateStatus() {
        int id = getNumber("Enter item ID: ");
        int index = findItem(id);
        if (index == -1) throw invalid_argument("Item ID not found.");
        cout << "1. Open\n2. Unclaimed\n";
        int choice = getNumber("Choose new status: ");
        if (choice == 1) {
            if (items[index].status == "Returned") throw invalid_argument("Returned item cannot be reopened.");
            items[index].status = "Open";
        } else if (choice == 2) {
            if (items[index].type != "Found" || items[index].status == "Returned")
                throw invalid_argument("Only a not-returned found item can be unclaimed.");
            items[index].status = "Unclaimed";
        } else throw invalid_argument("Invalid status choice.");
        cout << "Status updated.\n";
    }
    void filterItems() {
        string category = getLine("Enter category to filter: ");
        string status = getLine("Enter status to filter (Open/Potential Match/Under Verification/Returned/Unclaimed): ");
        int count = 0;
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].category == category && items[i].status == status) {
                showItem(items[i]);
                count++;
            }
        }
        if (count == 0) cout << "No records match this filter.\n";
    }
    void sortItems() {
        sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
            return a.category < b.category;
        });
        cout << "Records sorted by category.\n";
        showAllItems();
    }
    void reports() {
        if (items.empty()) {
            cout << "No records available for the report.\n";
            return;
        }
        int lost = 0, found = 0, returned = 0, unclaimed = 0, pending = 0;
        cout << "\n--- Lost and Found Report ---\n";
        for (int i = 0; i < (int)items.size(); i++) {
            if (items[i].type == "Lost") lost++;
            if (items[i].type == "Found") found++;
            if (items[i].status == "Returned") returned++;
            if (items[i].status == "Unclaimed") unclaimed++;
            if (items[i].status == "Open" || items[i].status == "Under Verification") pending++;
        }
        cout << "Total reports : " << items.size() << "\n";
        cout << "Lost reports  : " << lost << "\n";
        cout << "Found reports : " << found << "\n";
        cout << "Returned      : " << returned << "\n";
        cout << "Unclaimed     : " << unclaimed << "\n";
        cout << "Pending       : " << pending << "\n";
    }
    void saveText() {
        ofstream file("lost_found.txt");
        if (!file) throw runtime_error("Could not open text file for writing.");
        file << people.size() << "\n";
        for (int i = 0; i < (int)people.size(); i++) {
            file << people[i].id << "|";
            file << people[i].name << "|";
            file << people[i].phone << "|";
            file << people[i].email << "\n";
        }
        file << locations.size() << "\n";
        for (int i = 0; i < (int)locations.size(); i++)
            file << locations[i].id << "|" << locations[i].name << "\n";
        file << items.size() << "\n";
        for (int i = 0; i < (int)items.size(); i++) {
            Item x = items[i];
            file << x.id << "|" << x.personId << "|";
            file << x.category << "|" << x.description << "|";
            file << x.features << "|" << x.date << "|";
            file << x.time << "|" << x.location << "|";
            file << x.type << "|" << x.status << "|";
            file << x.remarks << "\n";
        }
        file << claims.size() << "\n";
        for (int i = 0; i < (int)claims.size(); i++) {
            file << claims[i].id << "|" << claims[i].itemId << "|";
            file << claims[i].personId << "|";
            file << claims[i].checklist << "|";
            file << claims[i].decision << "|";
            file << claims[i].date << "\n";
        }
        if (!file) throw runtime_error("Error while writing text file.");
        cout << "Data saved in lost_found.txt\n";
    }
    void loadText() {
        ifstream file("lost_found.txt");
        if (!file) throw runtime_error("Text data file not found.");
        vector<Person> pList;
        vector<Location> lList;
        vector<Item> iList;
        vector<Claim> cList;
        string line;
        int total;
        if (!(file >> total)) throw runtime_error("Invalid text file.");
        getline(file, line);
        for (int i = 0; i < total; i++) {
            if (!getline(file, line)) throw runtime_error("Incomplete person data.");
            stringstream ss(line);
            string part;
            Person p;
            getline(ss, part, '|');
            p.id = stoi(part);
            getline(ss, p.name, '|');
            getline(ss, p.phone, '|');
            getline(ss, p.email, '|');
            pList.push_back(p);
        }
        if (!(file >> total)) throw runtime_error("Invalid location data.");
        getline(file, line);
        for (int i = 0; i < total; i++) {
            if (!getline(file, line)) throw runtime_error("Incomplete location data.");
            stringstream ss(line);
            string part;
            Location l;
            getline(ss, part, '|');
            l.id = stoi(part);
            getline(ss, l.name, '|');
            lList.push_back(l);
        }
        if (!(file >> total)) throw runtime_error("Invalid item data.");
        getline(file, line);
        for (int i = 0; i < total; i++) {
            if (!getline(file, line)) throw runtime_error("Incomplete item data.");
            stringstream ss(line);
            string part;
            Item x;
            getline(ss, part, '|');
            x.id = stoi(part);
            getline(ss, part, '|');
            x.personId = stoi(part);
            getline(ss, x.category, '|');
            getline(ss, x.description, '|');
            getline(ss, x.features, '|');
            getline(ss, x.date, '|');
            getline(ss, x.time, '|');
            getline(ss, x.location, '|');
            getline(ss, x.type, '|');
            getline(ss, x.status, '|');
            getline(ss, x.remarks, '|');
            iList.push_back(x);
        }
        if (!(file >> total)) throw runtime_error("Invalid claim data.");
        getline(file, line);
        for (int i = 0; i < total; i++) {
            if (!getline(file, line)) throw runtime_error("Incomplete claim data.");
            stringstream ss(line);
            string part;
            Claim c;
            getline(ss, part, '|');
            c.id = stoi(part);
            getline(ss, part, '|');
            c.itemId = stoi(part);
            getline(ss, part, '|');
            c.personId = stoi(part);
            getline(ss, c.checklist, '|');
            getline(ss, c.decision, '|');
            getline(ss, c.date, '|');
            cList.push_back(c);
        }
        people = pList; locations = lList; items = iList; claims = cList;
        nextPersonId = 1; nextLocationId = 1; nextItemId = 1; nextClaimId = 1;
        for (int i = 0; i < (int)people.size(); i++) nextPersonId = max(nextPersonId, people[i].id + 1);
        for (int i = 0; i < (int)locations.size(); i++) nextLocationId = max(nextLocationId, locations[i].id + 1);
        for (int i = 0; i < (int)items.size(); i++) nextItemId = max(nextItemId, items[i].id + 1);
        for (int i = 0; i < (int)claims.size(); i++) nextClaimId = max(nextClaimId, claims[i].id + 1);
        while (!waitingClaims.empty()) waitingClaims.pop();
        for (int i = 0; i < (int)claims.size(); i++)
            if (claims[i].decision == "Pending") waitingClaims.push(claims[i].id);
        cout << "Data loaded from lost_found.txt\n";
    }
    void saveBinary() {
        ofstream file("lost_found.dat", ios::binary);
        if (!file) throw runtime_error("Could not open binary file for writing.");
        int total = (int)people.size();
        file.write((char*)&total, sizeof(total));
        for (int i = 0; i < total; i++) {
            file.write((char*)&people[i].id, sizeof(int));
            writeString(file, people[i].name);
            writeString(file, people[i].phone);
            writeString(file, people[i].email);
        }
        total = (int)locations.size();
        file.write((char*)&total, sizeof(total));
        for (int i = 0; i < total; i++) {
            file.write((char*)&locations[i].id, sizeof(int));
            writeString(file, locations[i].name);
        }
        total = (int)items.size();
        file.write((char*)&total, sizeof(total));
        for (int i = 0; i < total; i++) {
            Item x = items[i];
            file.write((char*)&x.id, sizeof(int));
            file.write((char*)&x.personId, sizeof(int));
            writeString(file, x.category);
            writeString(file, x.description);
            writeString(file, x.features);
            writeString(file, x.date);
            writeString(file, x.time);
            writeString(file, x.location);
            writeString(file, x.type);
            writeString(file, x.status);
            writeString(file, x.remarks);
        }
        total = (int)claims.size();
        file.write((char*)&total, sizeof(total));
        for (int i = 0; i < total; i++) {
            file.write((char*)&claims[i].id, sizeof(int));
            file.write((char*)&claims[i].itemId, sizeof(int));
            file.write((char*)&claims[i].personId, sizeof(int));
            writeString(file, claims[i].checklist);
            writeString(file, claims[i].decision);
            writeString(file, claims[i].date);
        }
        if (!file) throw runtime_error("Error while writing binary file.");
        cout << "Data saved in lost_found.dat\n";
    }
    void loadBinary() {
        ifstream file("lost_found.dat", ios::binary);
        if (!file) throw runtime_error("Binary data file not found.");
        vector<Person> pList;
        vector<Location> lList;
        vector<Item> iList;
        vector<Claim> cList;
        int total;
        file.read((char*)&total, sizeof(total));
        if (!file || total < 0 || total > 100000) throw runtime_error("Invalid binary file.");
        for (int i = 0; i < total; i++) {
            Person p;
            file.read((char*)&p.id, sizeof(int));
            if (!readString(file, p.name) ||
                !readString(file, p.phone) ||
                !readString(file, p.email)) {
                throw runtime_error("Could not read person data.");
            }
            pList.push_back(p);
        }
        file.read((char*)&total, sizeof(total));
        if (!file || total < 0 || total > 100000) throw runtime_error("Invalid location data.");
        for (int i = 0; i < total; i++) {
            Location l;
            file.read((char*)&l.id, sizeof(int));
            if (!readString(file, l.name)) throw runtime_error("Could not read location data.");
            lList.push_back(l);
        }
        file.read((char*)&total, sizeof(total));
        if (!file || total < 0 || total > 100000) throw runtime_error("Invalid item data.");
        for (int i = 0; i < total; i++) {
            Item x;
            file.read((char*)&x.id, sizeof(int));
            file.read((char*)&x.personId, sizeof(int));
            if (!readString(file, x.category) ||
                !readString(file, x.description) ||
                !readString(file, x.features) ||
                !readString(file, x.date) ||
                !readString(file, x.time) ||
                !readString(file, x.location) ||
                !readString(file, x.type) ||
                !readString(file, x.status) ||
                !readString(file, x.remarks)) {
                throw runtime_error("Could not read item data.");
            }
            iList.push_back(x);
        }
        file.read((char*)&total, sizeof(total));
        if (!file || total < 0 || total > 100000) throw runtime_error("Invalid claim data.");
        for (int i = 0; i < total; i++) {
            Claim c;
            file.read((char*)&c.id, sizeof(int));
            file.read((char*)&c.itemId, sizeof(int));
            file.read((char*)&c.personId, sizeof(int));
            if (!readString(file, c.checklist) || !readString(file, c.decision) || !readString(file, c.date))
                throw runtime_error("Could not read claim data.");
            cList.push_back(c);
        }
        people = pList; locations = lList; items = iList; claims = cList;
        nextPersonId = 1; nextLocationId = 1; nextItemId = 1; nextClaimId = 1;
        for (int i = 0; i < (int)people.size(); i++) nextPersonId = max(nextPersonId, people[i].id + 1);
        for (int i = 0; i < (int)locations.size(); i++) nextLocationId = max(nextLocationId, locations[i].id + 1);
        for (int i = 0; i < (int)items.size(); i++) nextItemId = max(nextItemId, items[i].id + 1);
        for (int i = 0; i < (int)claims.size(); i++) nextClaimId = max(nextClaimId, claims[i].id + 1);
        while (!waitingClaims.empty()) waitingClaims.pop();
        for (int i = 0; i < (int)claims.size(); i++)
            if (claims[i].decision == "Pending") waitingClaims.push(claims[i].id);
        cout << "Data loaded from lost_found.dat\n";
    }
    void menu() {
        int choice;
        do {
            cout << "\n===== LOST AND FOUND SYSTEM =====\n";
            cout << "1. Register person\n";
            cout << "2. Add location\n";
            cout << "3. View people and locations\n";
            cout << "4. Register lost/found item\n";
            cout << "5. View all items\n";
            cout << "6. Search item\n";
            cout << "7. Update item description\n";
            cout << "8. Find possible matches\n";
            cout << "9. Review a match\n";
            cout << "10. Register claim\n";
            cout << "11. Process claim\n";
            cout << "12. Handover item\n";
            cout << "13. Update item status\n";
            cout << "14. Filter items\n";
            cout << "15. Sort items\n";
            cout << "16. Summary report\n";
            cout << "17. Save text file\n";
            cout << "18. Load text file\n";
            cout << "19. Save binary file\n";
            cout << "20. Load binary file\n";
            cout << "0. Exit\n";
            try {
                choice = getNumber("Enter choice: ");
                switch (choice) {
                    case 1: registerPerson(); break;
                    case 2: addLocation(); break;
                    case 3: showPeopleAndLocations(); break;
                    case 4: registerItem(); break;
                    case 5: showAllItems(); break;
                    case 6: searchItem(); break;
                    case 7: updateItem(); break;
                    case 8: findMatches(); break;
                    case 9: reviewMatch(); break;
                    case 10: createClaim(); break;
                    case 11: processClaim(); break;
                    case 12: handoverItem(); break;
                    case 13: updateStatus(); break;
                    case 14: filterItems(); break;
                    case 15: sortItems(); break;
                    case 16: reports(); break;
                    case 17: saveText(); break;
                    case 18: loadText(); break;
                    case 19: saveBinary(); break;
                    case 20: loadBinary(); break;
                    case 0: cout << "Thank you.\n"; break;
                    default: cout << "Invalid menu choice. Please try again.\n";
                }
            } catch (exception &e) {
                cout << "Error: " << e.what() << "\n";
                // Rethrow example: the menu catches the error and continues running.
                try { throw; }
                catch (exception &again) { cout << "Please try again. " << again.what() << "\n"; }
            }
        } while (choice != 0);
    }
};
int main() {
    LostFoundSystem system;
    system.menu();
    return 0;
}