# 📇 Address Book in C

A C-based command-line Address Book application in C, designed to simulate a real-world contact management system. In our daily lives, we rely on software to store and organize contact details. I wanted to explore how language like C can handle this process efficiently.
This project showcases how contacts can be create, search, edit, delete and sort contacts, with persistent data storage using a CSV file format using arrays, structures, pointers, and File I/O all wrapped in a user-friendly CLI experience.

---
## ✨ Features

- Add contacts with **name, phone number, and email address**  
- Edit or delete existing entries  
- Search contacts by **name**, **phone**, or **email**  
- List contacts sorted by **name**, **phone**, or **email**  
- Input validation and duplicate checking  
- Persistent storage using a **CSV file**  
- Modular codebase for easy maintainability  

---

## 🛠️ Prerequisites

- GCC compiler  
- Basic familiarity with command-line interface  

---

## ⚙️ Building

```bash
# Compile all source files
gcc *.c
```

## 🚀 Run

```bash
# Run the executable
./a.out
```

## 📋 Address Book

1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit

## 🧾 Create Contact

Enter your choice: 1

 Enter the Name: 
 
 Enter phone number:
 
 Enter the Email: 

<--- Contact saved successfully --->

## 🔍 Search Contact

Enter your choice: 2

Search By:
1. Name
2. Phone
3. Email

<--- Displays matched contact --->

## ✏️ Edit Contact

Enter your choice: 3

Edit by:
1. Name
2. Phone
3. Email

<--- Contact updated --->

## 🗑️ Delete Contact

Enter your choice: 4

Delete by:
1. Name
2. Phone
3. Email

<--- Contact deleted --->

## 📑 List Contacts

Enter your choice: 5

Sort by:
1. Name
2. Phone
3. Email

<--- Sorted contact list displayed --->

## 📁 Project Structure

```
.
├── main.c               # Entry point and user interaction
├── contact.h            # Data structures and function declarations
├── file.c / file.h      # File I/O logic (CSV read/write)
├── populate.c / .h      # Dummy contact loader for testing
├── contact.csv          # Persistent contact storage
└── README.md            # Project documentation
```

## 🧯 Error Handling

• 	Graceful handling of invalid inputs
• 	Buffer overflow prevention via input length limits
• 	Validation for phone numbers and email formats
• 	Duplicate entry checks for phone and email

## 📸 Output

![Search Contact](Address_Book_Output.png)

## 👨‍💻 Author

Albin Babu

Passionate about embedded systems and low-level programming.
Exploring how programming languages like C can power real-world utilities.
