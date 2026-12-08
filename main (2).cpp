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
