# Address Book
It is a command-line contacts management program written in C. It allows users to manage contact information, search for contacts, display in various order and maintain contact data between executions using file storage.

## Features
- Create Contact - Add new contacts with a name, phone number, and email address. Includes input validation and duplicate checking.
- List Contacts - Display all contacts with various sorting options.
- Search Contact - Search by name, phone number or email address.
- Edit Contact - Modify existing contact details with input validation.
- Delete Contact - Search and remove existing contacts.
- Data Persistence - Save and load contact records using a CSV file.
  
##Technologies Used
- C Programming Language
- Structures and pointers
- File Operations
  
## Build and Execution

### Requirements
- GCC
- Make

### Compile
```bash
make
```

### Run
```bash
./AddressBook.exe
```

## Data Storage
- Contact information is stored in a CSV file.
- Contacts are loaded automatically from the save file when the application starts, if the file exists.
- Saving contact information is performed manually by the user.
