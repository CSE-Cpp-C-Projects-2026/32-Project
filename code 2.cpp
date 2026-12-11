template <> class RecordBox<string> {
	set<string> values;
public:
	void add(const string& value) {
		if (!isBlank(value)) values.insert(value);
	} size_t size() const {
		return values.size();
	}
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
	ItemReport() : id(0), ownerOrFinderId(0), status("Open") {} ItemReport(int itemId, int personId, string cat, string desc, string feature,
	        string itemDate, string itemTime, string place)
		: id(itemId), ownerOrFinderId(personId), category(move(cat)),
		  description(move(desc)), features(move(feature)), date(move(itemDate)), time(move(itemTime)), location(move(place)), status("Open") {}
	ItemReport(const ItemReport& other) = default;
	virtual ~ItemReport() = default;
	int getId() const {
		return id;
	}
	int getPersonId() const {
		return ownerOrFinderId;
	} string getCategory() const {
		return category;
	}
	string getDescription() const {
		return description;
	} string getFeatures() const {
		return features;
	} string getDate() const {
		return date;
	}
	string getTime() const {
		return time;
	} string getLocation() const {
		return location;
	} string getStatus() const {
		return status;
	}
	void setStatus(const string& newStatus) {
		this->status = newStatus;
	} virtual string reportType() const = 0;
	virtual unique_ptr<ItemReport> clone() const = 0;
	void display() const {
		cout << "\nID: " << id << " | Type: " << reportType()
		     << " | Category: " << category << "\nDescription: " << description << "\nIdentifying features: " << features
		     << "\nDate: " << date << " " << time << "\nLocation: " << location << "\nPerson ID: " << ownerOrFinderId
		     << "\nStatus: " << status << '\n';
	}
	bool operator<(const ItemReport& other) const {
		return id < other.id;
	}
	friend bool sameLocation(const ItemReport& first, const ItemReport& second) {
		return lowerText(first.location) == lowerText(second.location);
	}