virtual void saveBinary(ostream& out) const {
	writeValue(out, id);
	writeValue(out, ownerOrFinderId);
	writeString(out, category);
	writeString(out, description);
	writeString(out, features);
	writeString(out, date);
	writeString(out, time);
	writeString(out, location);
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
	string reportType() const override {
		return "Lost";
	}
	unique_ptr<ItemReport> clone() const override {
		return make_unique<LostReport>(*this);
	}
};
class FoundReport : public ItemReport {
public:
	using ItemReport::ItemReport;
	string reportType() const override {
		return "Found";
	}
	unique_ptr<ItemReport> clone() const override {
		return make_unique<FoundReport>(*this);
	}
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
	int getId() const {
		return id;
	} string getName() const {
		return name;
	}
	void display() const {
		cout << "Staff ID: " << id << " | " << name << " | " << role << '\n';
	}
};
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
	bool personExists(int id) const {
		return find_if(people.begin(), people.end(),
		[id](const Person& p) {
			return p.id == id;
		}) != people.end();
	}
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