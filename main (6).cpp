public:
LostFoundSystem() {
	staff.emplace_back(nextStaffId++, "Main Staff", "Property Desk");
}
~LostFoundSystem() = default;

void registerPerson() {
	Person p;
	p.id = nextPersonId++;
	p.name = readLine("Enter claimant/finder name: ");
	p.phone = readLine("Enter contact number: ");
	p.email = readLine("Enter email address: ");
	if (isBlank(p.name) || isBlank(p.phone)) throw invalid_argument("Name and contact number are required.");
	people.push_back(p);
	logAction("Registered person " + to_string(p.id));
	cout << "Person registered. Person ID: " << p.id << '\n';
}

void addLocation() {
	Location location;
	location.id = nextLocationId++;
	location.name = readLine("Enter location name: ");
	location.description = readLine("Enter location description: ");
	if (isBlank(location.name)) throw invalid_argument("Location name is required.");
	if (locationExists(location.name)) throw invalid_argument("This location already exists.");
	locations.push_back(location);
	locationReferences.add(location.name);
	logAction("Added location " + location.name);
	cout << "Location added. Location ID: " << location.id << '\n';
}

void listPeople() const {
	if (people.empty()) {
		cout << "No people registered.\n";
		return;
	}
	for (const auto& p : people)
		cout << "Person ID: " << p.id << " | Name: " << p.name
		     << " | Phone: " << p.phone << " | Email: " << p.email << '\n';
}
void listLocations() const {
	if (locations.empty()) {
		cout << "No locations registered.\n";
		return;
	}
	for (const auto& l : locations)
		cout << "Location ID: " << l.id << " | " << l.name << " | " << l.description << '\n';
}

void registerItem() {
	cout << "\n1. Lost item\n2. Found item\n";
	int type = readInt("Choose report type: ", 1, 2);
	if (people.empty()) throw runtime_error("Register a claimant/finder before adding an item.");
	if (locations.empty()) throw runtime_error("Add a location before adding an item.");
	listPeople();
	int personId = readInt("Enter person ID: ", 1, numeric_limits<int>::max());
	if (!personExists(personId)) throw invalid_argument("Person ID does not exist.");
	listLocations();
	string place = readLine("Enter exact location name: ");
	if (!locationExists(place)) throw invalid_argument("Location does not exist. Add it first.");
	string category = readLine("Enter item category: ");
	string description = readLine("Enter item description: ");
	string features = readLine("Enter identifying features: ");
	string date = readDate("Enter date");
	string time = readLine("Enter time (e.g. 10:30 AM): ");
	if (isBlank(category) || isBlank(description) || isBlank(features) || isBlank(time))
		throw invalid_argument("All item fields are mandatory.");
	int id = nextItemId++;
	if (usedItemIds.count(id)) throw invalid_argument("Duplicate item ID.");
	if (type == 1)
		items.push_back(make_unique<LostReport>(id, personId, category, description, features, date, time, place));
	else
		items.push_back(make_unique<FoundReport>(id, personId, category, description, features, date, time, place));
	usedItemIds.insert(id);
	categoryCount[category]++;
	logAction("Registered " + string(type == 1 ? "Lost" : "Found") + " item " + to_string(id));
	cout << "Item report registered successfully. Item ID: " << id << '\n';
}

void showAllItems() const {
	if (items.empty()) {
		cout << "No item reports available.\n";
		return;
	}
	const unique_ptr<ItemReport>* current = items.data();
	for (size_t i = 0; i < items.size(); ++i) (current + i)->get()->display();
}

void searchItems() const {
	if (items.empty()) {
		cout << "No item reports available.\n";
		return;
	}
	cout << "\nSearch by:\n1. Category\n2. Date range\n3. Location\n4. Description/features keyword\n5. Status\n";
	int choice = readInt("Choose: ", 1, 5);
	bool found = false;
	if (choice == 1) {
		string value = readLine("Enter category: ");
		for (const auto& item : items) if (categoryFilter(item.get(), value)) {
				item->display();
				found = true;
			}
	} else if (choice == 2) {
		string from = readDate("From date"), to = readDate("To date");
		if (from > to) throw invalid_argument("From date must not be later than to date.");
		for (const auto& item : items) if (item->getDate() >= from && item->getDate() <= to) {
				item->display();
				found = true;
			}
	} else if (choice == 3) {
		string value = lowerText(readLine("Enter location: "));
		for (const auto& item : items) if (lowerText(item->getLocation()) == value) {
				item->display();
				found = true;
			}
	} else if (choice == 4) {
		string keyword = lowerText(readLine("Enter keyword: "));
		recursiveKeywordSearch(0, keyword, found);
	} else {
		string value = readLine("Enter status (Open/Potential Match/Under Verification/Returned/Unclaimed): ");
		listByFunctionPointer(statusFilter, value);
		return;
	}
	if (!found) cout << "No matching records found.\n";
}

int calculateMatchScore(const ItemReport& lost, const ItemReport& found) const {
	int score = 0;
	if (lowerText(lost.getCategory()) == lowerText(found.getCategory())) score += 40;
	if (sameLocation(lost, found)) score += 20;
	if (lost.getDate() == found.getDate()) score += 15;
	string lostWords = lowerText(lost.getDescription() + " " + lost.getFeatures());
	string foundWords = lowerText(found.getDescription() + " " + found.getFeatures());
	istringstream words(lostWords);
	string word;
	while (words >> word) if (word.size() > 2 && foundWords.find(word) != string::npos) score += 5;
	return min(score, 100);
}

void findPotentialMatches() {
	bool any = false;
	for (auto& lost : items) {
		if (lost->reportType() != "Lost" || lost->getStatus() == "Returned") continue;
		for (auto& found : items) {
			if (found->reportType() != "Found" || found->getStatus() == "Returned") continue;
			int score = calculateMatchScore(*lost, *found);
			if (score >= 40) {
				any = true;
				cout << "\nPossible match (score " << score << "%)\n";
				lost->display();
				found->display();
				auto existing = find_if(reviews.begin(), reviews.end(), [&](const MatchReview& r) {
					return r.lostId == lost->getId() && r.foundId == found->getId();
				});
				if (existing == reviews.end()) {
					reviews.push_back({lost->getId(), found->getId(), score, "Waiting for staff review", false});
					reviewOrder.push_back(lost->getId());
					if (lost->getStatus() == "Open") lost->setStatus("Potential Match");
					if (found->getStatus() == "Open") found->setStatus("Potential Match");
				}
			}
		}
	}
	if (!any) cout << "No potential matches found.\n";
	else cout << "\nPotential matches are suggestions only. Staff must verify them.\n";
}

void reviewMatches() {
	if (reviews.empty()) {
		cout << "No potential matches to review. Run matching first.\n";
		return;
	}
	for (size_t i = 0; i < reviews.size(); ++i) {
		const auto& r = reviews[i];
		cout << i + 1 << ". Lost ID: " << r.lostId << " | Found ID: " << r.foundId
		     << " | Score: " << r.score << "% | "
		     << (r.confirmed ? "Confirmed" : "Pending staff verification") << '\n';
	}
	int number = readInt("Choose review number: ", 1, static_cast<int>(reviews.size()));
	MatchReview& r = reviews[number - 1];
	string remarks = readLine("Enter staff verification remarks: ");
	if (isBlank(remarks)) throw invalid_argument("Verification remarks are required.");
	int decision = readInt("1. Confirm match  2. Reject match: ", 1, 2);
	r.staffRemarks = remarks;
	r.confirmed = (decision == 1);
	if (r.confirmed) {
		ItemReport* lost = itemById(r.lostId);
		ItemReport* found = itemById(r.foundId);
		if (!lost || !found) throw runtime_error("Related item record is missing.");
		lost->setStatus("Under Verification");
		found->setStatus("Under Verification");
	} else {
		if (ItemReport* lost = itemById(r.lostId)) lost->setStatus("Open");
		if (ItemReport* found = itemById(r.foundId)) found->setStatus("Open");
	}
	logAction("Staff reviewed match " + to_string(r.lostId) + "/" + to_string(r.foundId));
	cout << "Staff review saved.\n";
}

void createClaim() {
	if (items.empty() || people.empty()) throw runtime_error("Item and person records are required before a claim.");
	showAllItems();
	int itemId = readInt("Enter found item ID to claim: ", 1, numeric_limits<int>::max());
	ItemReport* item = itemById(itemId);
	if (!item || item->reportType() != "Found") throw invalid_argument("Valid found item ID is required.");
	if (item->getStatus() == "Returned") throw invalid_argument("This item has already been handed over.");
	listPeople();
	int personId = readInt("Enter claimant person ID: ", 1, numeric_limits<int>::max());
	if (!personExists(personId)) throw invalid_argument("Claimant ID does not exist.");
	for (const auto& claim : claims)
		if (claim.itemId == itemId && !claim.handedOver && claim.decision != "Rejected")
			throw invalid_argument("A pending claim already exists for this item.");
	Claim claim;
	claim.id = nextClaimId++;
	claim.itemId = itemId;
	claim.claimantId = personId;
	claim.checklist = readLine("Enter ownership verification checklist (e.g. colour/serial number): ");
	claim.remarks = readLine("Enter initial claim remarks: ");
	if (isBlank(claim.checklist) || isBlank(claim.remarks))
		throw invalid_argument("Verification checklist and remarks are required.");
	claim.decision = "Pending";
	claims.push_back(claim);
	pendingClaims.push(claim.id);
	item->setStatus("Under Verification");
	logAction("Created claim " + to_string(claim.id));
	cout << "Claim registered. Claim ID: " << claim.id << '\n';
}

void processClaim() {
	if (claims.empty()) {
		cout << "No claims available.\n";
		return;
	}
	cout << "\nClaims:\n";
	for (const auto& c : claims)
		cout << "Claim ID: " << c.id << " | Item ID: " << c.itemId
		     << " | Claimant ID: " << c.claimantId << " | Decision: " << c.decision << '\n';
	int id = readInt("Enter claim ID to process: ", 1, numeric_limits<int>::max());
	Claim* selected = nullptr;
	for (auto& c : claims) if (c.id == id) selected = &c;
	if (!selected) throw invalid_argument("Claim ID not found.");
	if (selected->handedOver) throw invalid_argument("This claim is already completed.");
	cout << "Available staff:\n";
	for (const auto& s : staff) s.display();
	selected->staffId = staff.front().getId();
	string remarks = readLine("Enter staff decision remarks: ");
	if (isBlank(remarks)) throw invalid_argument("Staff decision remarks are mandatory.");
	int decision = readInt("1. Approve  2. Reject: ", 1, 2);
	selected->remarks += " | Staff: " + remarks;
	selected->decision = decision == 1 ? "Approved" : "Rejected";
	if (decision == 1) {
		ItemReport* item = itemById(selected->itemId);
		if (!item) throw runtime_error("Item record not found.");
		item->setStatus("Under Verification");
		cout << "Claim approved. Use handover option after checking ownership.\n";
	} else {
		if (ItemReport* item = itemById(selected->itemId)) item->setStatus("Open");
		cout << "Claim rejected.\n";
	}
	logAction("Processed claim " + to_string(id));
}

void handoverItem() {
	if (claims.empty()) throw runtime_error("No claim records available.");
	int id = readInt("Enter approved claim ID: ", 1, numeric_limits<int>::max());
	Claim* claim = nullptr;
	for (auto& c : claims) if (c.id == id) claim = &c;
	if (!claim) throw invalid_argument("Claim not found.");
	if (claim->decision != "Approved") throw invalid_argument("Only an approved claim can be handed over.");
	if (claim->handedOver) throw invalid_argument("Duplicate handover is prevented.");
	ItemReport* item = itemById(claim->itemId);
	if (!item || item->reportType() != "Found") throw runtime_error("Found item record is missing.");
	string finalRemarks = readLine("Enter final handover verification remarks: ");
	if (isBlank(finalRemarks)) throw invalid_argument("Handover remarks are required.");
	claim->remarks += " | Handover: " + finalRemarks;
	claim->handoverDate = readDate("Enter handover date");
	claim->handedOver = true;
	item->setStatus("Returned");
	logAction("Handed over item " + to_string(item->getId()));
	cout << "Handover completed. Item status changed to Returned.\n";
}

void updateItemStatus() {
	showAllItems();
	int id = readInt("Enter item ID: ", 1, numeric_limits<int>::max());
	ItemReport* item = itemById(id);
	if (!item) throw invalid_argument("Item ID not found.");
	cout << "Current status: " << item->getStatus() << '\n';
	cout << "1. Open  2. Potential Match  3. Under Verification  4. Unclaimed\n";
	int choice = readInt("Choose new status: ", 1, 4);
	const string statuses[] = {"", "Open", "Potential Match", "Under Verification", "Unclaimed"};
	string newStatus = statuses[choice];
	if (!validTransition(item->getStatus(), newStatus))
		throw invalid_argument("This status transition is not permitted.");
	item->setStatus(newStatus);
	logAction("Updated item status " + to_string(id));
	cout << "Item status updated.\n";
}
