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