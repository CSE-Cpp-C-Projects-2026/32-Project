bool operator<(const ItemReport& other) const { return id < other.id; }
    friend bool sameLocation(const ItemReport& first, const ItemReport& second) {
        return lowerText(first.location) == lowerText(second.location);
    }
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
