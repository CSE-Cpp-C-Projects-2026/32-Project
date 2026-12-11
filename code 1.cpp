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
	[](unsigned char c) {
		return static_cast<char>(tolower(c));
	});
	return value;
}
bool validDate(const string& date) {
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
template <typename T> T* findById(vector<T>& records, int id) {
	for (auto& record : records)
		if (record.id == id) return &record;
	return nullptr;
}
template <typename T> void showCount(const string& label, const T& container) {
	cout << label << ": " << container.size() << '\n';
}
template <typename T> class RecordBox {
	vector<T> values;
public:
	void add(const T& value) {
		values.push_back(value);
	} size_t size() const {
		return values.size();
	} void display(const string& title) const {
		cout << title << '\n';
		if (values.empty()) cout << "No records available.\n";
		for (const auto& value : values) cout << "  " << value << '\n';
	}
};