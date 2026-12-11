#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <limits>
using namespace std;

struct Person {
	int id;
	string name, phone, email;
};

struct Location {
	int id;
	string name, description;
};

struct Item {
	int id, personId;
	string type, category, description, features;
	string date, time, location, status;
};

struct Claim {
	int id, itemId, personId;
	string checklist, remarks, decision, handoverDate;
	bool handedOver;
};

struct Review {
	int lostId, foundId, score;
	string remarks;
	bool confirmed;
};

class LostFoundSystem {
private:
	vector<Person> people;
	vector<Location> locations;
	vector<Item> items;
	vector<Claim> claims;
	vector<Review> reviews;
	vector<string> recentActions;
	int nextPersonId = 1, nextLocationId = 1;
	int nextItemId = 1, nextClaimId = 1;

	string getText(string message) {
		string value;
		cout << message;
		getline(cin, value);
		while (value.empty()) {
			cout << "This field cannot be empty. Enter again: ";
			getline(cin, value);
		}
		return value;
	}

	int getNumber(string message, int low, int high) {
		int n;
		while (true) {
			cout << message;
			if (cin >> n && n >= low && n <= high) {
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				return n;
			}
			cout << "Enter a valid number between " << low << " and " << high << ".\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
	}

	int findPerson(int id) {
		for (int i = 0; i < (int)people.size(); i++)
			if (people[i].id == id) return i;
		return -1;
	}