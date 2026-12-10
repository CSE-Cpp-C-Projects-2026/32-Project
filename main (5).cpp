class LostFoundSystem {
    vector<Person> people;
    vector<Location> locations;
    vector<unique_ptr<ItemReport>> items;
    vector<Claim> claims;
    vector<MatchReview> reviews;
    list<int> reviewOrder; 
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