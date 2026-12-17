#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

const string FILE_NAME = "contacts.txt";
vector<Contact> contacts;

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

string lowerText(string s) {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return s;
}

bool validPhone(const string& phone) {
    return phone.size() == 10 &&
           all_of(phone.begin(), phone.end(),
                  [](unsigned char c) { return isdigit(c); });
}

void loadContacts() {
    contacts.clear();
    ifstream in(FILE_NAME);
    string name, phone, email;

    while (getline(in, name) && getline(in, phone) && getline(in, email)) {
        contacts.push_back({name, phone, email});
    }
}

bool saveContacts() {
    ofstream out(FILE_NAME);
    if (!out) {
        cout << "Error: Could not save contacts to file.\n";
        return false;
    }

    for (const auto& contact : contacts) {
        out << contact.name << '\n'
            << contact.phone << '\n'
            << contact.email << '\n';
    }
    return true;
}

bool phoneExists(const string& phone) {
    return any_of(contacts.begin(), contacts.end(),
                  [&](const Contact& c) { return c.phone == phone; });
}

void addContact() {
    Contact c;

    cout << "\nEnter name: ";
    getline(cin, c.name);
    c.name = trim(c.name);

    if (c.name.empty()) {
        cout << "Name cannot be empty.\n";
        return;
    }

    cout << "Enter 10-digit phone number: ";
    getline(cin, c.phone);
    c.phone = trim(c.phone);

    if (!validPhone(c.phone)) {
        cout << "Invalid phone number. Enter exactly 10 digits.\n";
        return;
    }

    if (phoneExists(c.phone)) {
        cout << "This phone number is already saved.\n";
        return;
    }

    cout << "Enter email: ";
    getline(cin, c.email);
    c.email = trim(c.email);

    contacts.push_back(c);
    if (saveContacts()) cout << "Contact added successfully.\n";
}

void viewContacts() {
    if (contacts.empty()) {
        cout << "\nNo contacts found.\n";
        return;
    }

    vector<Contact> sorted = contacts;
    sort(sorted.begin(), sorted.end(), [](const Contact& a, const Contact& b) {
        return lowerText(a.name) < lowerText(b.name);
    });

    cout << "\n---------------- CONTACT LIST ----------------\n";
    cout << left << "\n" << "Name\t\tPhone\t\tEmail\n";
    cout << "----------------------------------------------------------\n";
    for (const auto& c : sorted) {
        cout << c.name << "\t\t" << c.phone << "\t" << c.email << '\n';
    }
}

void searchContacts() {
    cout << "\nEnter name or phone to search: ";
    string query;
    getline(cin, query);
    query = lowerText(trim(query));

    if (query.empty()) {
        cout << "Search text cannot be empty.\n";
        return;
    }

    bool found = false;
    cout << "\nSearch results:\n";
    for (const auto& c : contacts) {
        if (lowerText(c.name).find(query) != string::npos ||
            c.phone.find(query) != string::npos) {
            cout << "Name: " << c.name
                 << " | Phone: " << c.phone
                 << " | Email: " << c.email << '\n';
            found = true;
        }
    }

    if (!found) cout << "No matching contact found.\n";
}

void deleteContact() {
    cout << "\nEnter the phone number of the contact to delete: ";
    string phone;
    getline(cin, phone);
    phone = trim(phone);

    auto it = find_if(contacts.begin(), contacts.end(),
                      [&](const Contact& c) { return c.phone == phone; });

    if (it == contacts.end()) {
        cout << "Contact not found.\n";
        return;
    }

    cout << "Contact: " << it->name << " (" << it->phone << ")\n";
    cout << "Are you sure you want to delete this contact? (y/n): ";
    string answer;
    getline(cin, answer);

    if (answer == "y" || answer == "Y") {
        contacts.erase(it);
        if (saveContacts()) cout << "Contact deleted successfully.\n";
    } else {
        cout << "Delete cancelled. Contact was not removed.\n";
    }
}

int main() {
    loadContacts();

    while (true) {
        cout << "\n========== CONTACT MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Exit\n";
        cout << "Choose an option: ";

        string choice;
        getline(cin, choice);

        if (choice == "1") addContact();
        else if (choice == "2") viewContacts();
        else if (choice == "3") searchContacts();
        else if (choice == "4") deleteContact();
        else if (choice == "5") {
            cout << "Thank you for using Contact Management System.\n";
            break;
        } else {
            cout << "Invalid option. Please choose 1 to 5.\n";
        }
    }

    return 0;
}
