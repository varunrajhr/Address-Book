# Address Book
It is a command-line contacts management program written in C. It allows users to manage contact information, search for contacts, display in various order and maintain contact data between executions using file storage.

## Features
- Create Contact - Add new contacts with a name, phone number, and email address. Includes input validation and duplicate checking.
- List Contacts - Display all contacts with various sorting options.
- Search Contact - Search by name, phone number or email address.
- Edit Contact - Modify existing contact details with input validation.
- Delete Contact - Search and remove existing contacts.
- Data Persistence - Save and load contact records using a CSV file.
  
## Technologies Used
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

## Screenshots

### Main Menu

<img width="217" height="300" alt="{2039B1B1-8DD4-48CD-9D3D-82FB7F33A7A7}" src="https://github.com/user-attachments/assets/6d3207b7-67ef-4b67-91ea-b95cbd06796f" />

### List Contacts Menu

<img width="267" height="281" alt="{5FE55624-6313-44B5-B758-AAFA75C7F5A1}" src="https://github.com/user-attachments/assets/694f2cb0-e7d1-4ab4-956f-53039faf5dcd" />

### List Contacts Sample

<img width="875" height="341" alt="{1BBC5EEE-AA38-4790-B274-BBBC4669F459}" src="https://github.com/user-attachments/assets/5a0ae213-77b9-44e1-878b-f296d88c12d2" />

### Search Contact Menu

<img width="172" height="196" alt="{8914A4BF-7F4E-41DA-ACCD-CFA4762948B3}" src="https://github.com/user-attachments/assets/54bf859f-d696-4012-babe-2edc603b27a0" />
