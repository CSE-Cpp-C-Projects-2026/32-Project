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