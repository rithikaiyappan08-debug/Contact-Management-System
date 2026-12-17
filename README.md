# Contact Management System (C++)

A simple file-based contact manager built using C++.

## Features
- Add contacts with name, 10-digit phone number and email.
- Rejects empty names, invalid phone numbers and duplicate phone numbers.
- Displays contacts sorted alphabetically by name.
- Searches using a full or partial name/phone number.
- Deletes a contact only after confirmation.
- Loads contacts when the program starts and saves changes to `contacts.txt`.

## Requirements
- A C++ compiler that supports C++11 or later (C++17 recommended).

## Compile
Open a terminal in this folder and run:

```bash
g++ -std=c++17 main.cpp -o contact_manager
```

## Run
On Windows:

```bash
contact_manager.exe
```

On Linux/macOS:

```bash
./contact_manager
```

Keep `contacts.txt` in the same folder as the program. The included file contains fictional sample contacts only.

## Sample run
```text
========== CONTACT MANAGEMENT SYSTEM ==========
1. Add Contact
2. View All Contacts
3. Search Contact
4. Delete Contact
5. Exit
Choose an option: 2

---------------- CONTACT LIST ----------------
Name            Phone           Email
Asha            9876543210      asha@example.com
Kavin           9123456780      kavin@example.com
```

## Data format
The file stores each contact on three consecutive lines:
1. Name
2. Phone number
3. Email

Use fictional/test data only.
