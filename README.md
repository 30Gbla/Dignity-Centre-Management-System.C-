
# Dignity Centre Management System – Version 2.0 (Stage 3)

## Project Overview

The Dignity Centre Management System is a C++ console application designed to help community support organisations manage client records and services.

The project aims to improve the organisation, storage and retrieval of client information while reducing the difficulties associated with manual record keeping.

Version 2.0 introduces SQLite database integration, user authentication, role-based access control, password management and improved input validation.

## Project Objectives

- Improve the management of client information.
- Reduce manual record-keeping errors.
- Provide persistent database storage.
- Restrict sensitive operations to authorised users.
- Improve password protection.
- Develop a maintainable object-oriented application.
- Apply software engineering and database management concepts to a practical problem.

## Main Features

### Client Management

- Register new clients.
- Automatically generate unique client IDs.
- Search clients by first name, last name, phone number or ID.
- Display all registered clients.
- Update existing client information.
- Delete client records with confirmation.
- Validate client information before saving.
- Retain client records after restarting the application.

### User Management

- First-time administrator account setup.
- Administrator and staff accounts.
- User authentication.
- Administrator-controlled staff registration.
- Password change functionality.
- User logout and session management.
- Duplicate username prevention.

### Security Features

- PBKDF2-HMAC-SHA256 password hashing.
- 600,000 password hashing iterations.
- Random 16-byte password salts.
- 32-byte derived password hashes.
- Minimum password length of 15 characters.
- Masked password input.
- Password confirmation validation.
- Five failed login attempts followed by a 30-second cooldown.
- Failed login counter reset after successful authentication.
- Role-based access control.
- Permission checks within individual management functions.
- SQLite prepared statements for supported database operations.
- Database backup and integrity verification.

## User Roles and Permissions

| Operation | Administrator | Staff |
|---|---|---|
| Register clients | Yes | Yes |
| Search clients | Yes | Yes |
| Display clients | Yes | Yes |
| Update clients | Yes | No |
| Delete clients | Yes | No |
| Register users | Yes | No |
| Change own password | Yes | Yes |
| Logout | Yes | Yes |

## Technologies Used

- C++14
- SQLite
- Windows BCrypt API
- Visual Studio Code
- GCC / G++ compiler
- Python for database verification
- PowerShell
- Git and GitHub for version control and project publication

## System Architecture

The application separates client information, system operations, database management and password security into different components.

- Person: Represents client information and validates input.
- System: Manages application operations, authentication and permissions.
- Database: Handles SQLite connections and database operations.
- Password: Handles password hashing and verification.
- Main: Initialises the database and starts the application.

This structure improves maintainability and separates the responsibilities of different parts of the program.

## Object-Oriented Programming

The project applies the following programming concepts:

- Classes and objects.
- Encapsulation.
- Constructors and destructors.
- Private and public class members.
- References.
- Vectors.
- Modular programming.
- Separation of responsibilities.
- Resource management.

## Database Design

The application uses SQLite to store information locally in:

`dignity_centre.db`

### Clients Table

| Field | Description |
|---|---|
| id | Unique client ID |
| firstName | Client first name |
| lastName | Client last name |
| phone | Client phone number |
| address | Client address |
| service | Service provided |

### Users Table

| Field | Description |
|---|---|
| id | Unique user ID |
| username | Unique account username |
| passwordHash | Salted password hash |
| role | Administrator or staff |

Passwords are stored as salted hashes rather than plaintext.

## Input Validation

The application validates client information before registration and updating.

Validation includes:

- Empty name rejection.
- Invalid name character rejection.
- Phone number format validation.
- Cyprus phone number format with or without the +357 prefix.
- Empty address rejection.
- Empty service rejection.
- Password length validation.
- Password confirmation validation.

Phone validation checks the input format rather than verifying that a telephone number exists.

## Installation and Compilation

### Requirements

- Windows operating system.
- Visual Studio Code or another suitable code editor.
- GCC and G++ compiler.
- C++14 support.
- SQLite source files.
- Windows BCrypt library support.

### Step 1: Open the project folder

Open the project folder in Visual Studio Code and start a PowerShell terminal.

### Step 2: Compile SQLite

```powershell
gcc -c sqlite3.c -o sqlite3.o
```

### Step 3: Compile the application

```powershell
g++ -std=c++14 main.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o app.exe -lbcrypt
```

### Step 4: Run the application

```powershell
.\app.exe
```

On the first launch with a new database, the application requests the creation of an administrator account.

The administrator must choose a password containing at least 15 characters.

## Testing

The application was tested on Windows using Visual Studio Code, G++, SQLite and Python.

### Functional Testing

- Database connection.
- Database table creation.
- Client registration.
- Automatic client ID generation.
- Client searching.
- Client display.
- Client updating.
- Client deletion.
- Administrator authentication.
- Staff authentication.
- Duplicate username rejection.
- Password changing.
- Password confirmation.
- Failed login protection.
- Input validation.
- Logout.
- Database persistence after restarting.

### Independent Security Testing

A separate testing program was developed to test permission restrictions without using the main application menu.

The program uses an isolated SQLite in-memory database to avoid modifying the main database.

| Test | Result |
|---|---|
| Unauthorised client registration | Passed |
| Unauthorised client search | Passed |
| Unauthorised client display | Passed |
| Unauthorised client update | Passed |
| Unauthorised client deletion | Passed |
| Unauthorised user registration | Passed |
| Unauthorised password change | Passed |
| Staff attempting client update | Passed |
| Staff attempting client deletion | Passed |
| Staff attempting user registration | Passed |
| Unauthorised database loading | Passed |

All 11 independent permission tests passed. Ten tests were manually verified through terminal output, and the unauthorised database loading test includes a return-value check.

### Running the Security Tests

```powershell
g++ -std=c++14 SecurityTest.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o security_test.exe -lbcrypt
```

```powershell
.\security_test.exe
```

The testing program creates a temporary staff account. Its demonstration credentials are defined in SecurityTest.cpp and must not be used for real accounts.

### Database Verification

Database integrity was checked using SQLite's PRAGMA integrity_check command through Python.

The integrity check returned:

```text
[('ok',)]
```

Client persistence was also verified by registering a client, restarting the application and retrieving the saved record.

Further testing information is documented in TEST_RESULTS.md.

## Project Files

| File | Purpose |
|---|---|
| main.cpp | Application entry point |
| Person.h | Client class declaration |
| Person.cpp | Client information and validation |
| System.h | Management system declaration |
| System.cpp | Application operations and access control |
| Database.h | Database class declaration |
| Database.cpp | SQLite database operations |
| Password.h | Password function declarations |
| Password.cpp | Password hashing and verification |
| SecurityTest.cpp | Independent permission testing |
| sqlite3.c | SQLite implementation |
| sqlite3.h | SQLite header |
| README.md | Project documentation |
| TEST_RESULTS.md | Testing documentation |

## Project Development History

### Version 2.0 – Stage 1

- Improved client management functions.
- Case-insensitive client searching.
- Client ID searching.
- Improved application menu.
- Functional testing.

### Version 2.0 – Stage 2

- Migration from text-file storage to SQLite.
- Persistent client records.
- Automatic client ID generation.
- Database connection and table creation.
- Database-based registration, searching, updating and deletion.

### Version 2.0 – Stage 3

- User authentication.
- Administrator and staff roles.
- Salted PBKDF2 password hashing.
- Password management.
- Failed login protection.
- Improved client input validation.
- Function-level permission checks.
- Independent security testing.
- Database backup and integrity verification.

## Technical Challenges and Solutions

### Persistent Data Storage

Text-file storage was replaced with SQLite to improve structured data management and persistence.

### Password Protection

Salted PBKDF2 password hashing was introduced to avoid storing plaintext passwords and increase resistance to password guessing.

### Access Control

Permission checks were implemented within individual management functions instead of relying only on menu restrictions.

### Data Validation

Input validation was introduced to reduce incomplete and incorrectly formatted client records.

### Safe Testing

An isolated in-memory database was used to test permission restrictions without modifying the main database.

## Current Limitations

- The application currently uses a console-based interface.
- The current password implementation depends on the Windows BCrypt API.
- Client information is not encrypted at rest.
- Application-level permissions do not prevent direct access to the SQLite database file.
- Operating system file permissions are required to protect database files.
- The failed login counter is maintained within the application session.
- Most independent permission tests currently require manual verification.
- The application has not undergone a professional security audit.
- The application is an educational prototype and is not yet suitable for storing sensitive real-world client information.

## Future Improvements

- Graphical user interface.
- Cross-platform compatibility.
- Service history management.
- Audit logging.
- Advanced reporting and statistics.
- Improved database access protection.
- Automated database backups.
- Persistent failed login protection.
- Automated unit and integration testing.
- Accessibility improvements.
- Further privacy and security assessments.

## Data Privacy

Only demonstration data should be used for testing and public project examples.

Database files, database backups, private client information and real account credentials must not be included in the public GitHub repository.

## Developer

Computer Information Systems Student

European University Cyprus

This project was developed to apply programming, database management, software engineering and security concepts to a practical community support management system.

## Project Status

Version 2.0 – Stage 3

Core development and planned functional testing completed.

Documentation and release preparation in progress.


## Stage 3 screenshots

### Login menu

The Stage 3 console application connects to SQLite and displays the login menu.

![Stage 3 console login menu after a successful SQLite connection](screenshots/stage-3-login.webp)

### Staff permissions check

The test uses a temporary staff account. It shows that updating or deleting client records and creating user accounts require administrator permissions.

![Stage 3 test output showing staff access denied for three administrator-only actions](screenshots/stage-3-staff-permissions.webp)


### Failed login and recovery

Repeated incorrect sign-ins triggered a 30-second cooldown. After the wait, a correct sign-in succeeded (AU07–AU08).

![Failed sign-in, cooldown, and a successful administrator sign-in after the wait](screenshots/stage-3-login-recovery.webp)

### Invalid input rejected

The registration form rejected a numeric first name and prompted for the field again rather than saving it (IV01).

![Registration screen rejecting a numeric first name](screenshots/stage-3-input-validation.webp)

### Backup verification

A file-hash comparison returned true: the backup matched the original database at the time of copying. This was not a restore test.

![PowerShell output confirming that the original database and backup hashes match](screenshots/stage-3-backup-verification.webp)

### What changed after a retest

In the first staff registration run, the record count did not match what was expected. The cause was not confirmed. On retest, the application saved a demonstration record, and staff retrieved that same record by ID after a restart (ST10, DV06). The record itself is not shown here to avoid publishing personal-looking data.

See the [full test report](TEST_RESULTS.md) for all documented cases, including 11 of 11 Stage 2 database tests and 11 of 11 Stage 3 function-level permission checks. These are prototype results, not an external audit.
