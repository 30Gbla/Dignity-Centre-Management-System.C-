
# Dignity Centre Management System V2.0

# Software Testing Report

## 1. Testing Objectives

The purpose of testing is to verify the functionality, reliability, data persistence, input validation and application-level security of the Dignity Centre Management System.

Testing was conducted throughout the three development stages.

## 2. Testing Environment

| Component | Environment |
|---|---|
| Operating system | Windows / Linux |
| Programming language | C++14 |
| Compiler | GCC / G++ |
| Development environment | Visual Studio Code |
| Database | SQLite |
| Password security | Windows BCrypt API |
| Database verification | Python 3.14.3 |
| Terminal | PowerShell |
| Stage 3 final testing date | 21 December 2026 |

## 3. Stage 1 – Client Management Testing

Compiled using g++ with C++14, -Wall -Wextra -pedantic in a Linux environment.

Four scripted sessions in a temporary directory passed assertions covering:

- Two registrations with identical names receive IDs 1 and 2.
- Update reports success and replacement name is displayed.
- Deletion cancellation reports cancellation.
- Confirmed deletion reports success.
- Unknown update ID reports not found.
- New registration after deletion receives ID 3.
- Restart displays updated and new names, not the deleted name, and preserves comma-containing address.

Windows manual tests were pending at the end of Stage 1.

These checks do not establish comprehensive correctness, crash-safe saving or security.

## 4. Stage 2 – SQLite Database Testing

The application compiled successfully on Windows using g++ with C++14.

| Test ID | Test description | Result |
|---|---|---|
| DB01 | Open SQLite database | PASS |
| DB02 | Create clients table | PASS |
| DB03 | Load existing client records | PASS |
| DB04 | Register new client | PASS |
| DB05 | Automatically generate client ID | PASS |
| DB06 | Search client by ID | PASS |
| DB07 | Display all clients | PASS |
| DB08 | Update client information | PASS |
| DB09 | Delete client record | PASS |
| DB10 | Exit and restart application | PASS |
| DB11 | Retrieve saved records after restart | PASS |

Result: All 11 documented Stage 2 database tests passed.

Database persistence was confirmed after restarting the application.

## 5. Stage 3 – Authentication Testing

| Test ID | Test description | Expected result | Actual result | Status |
|---|---|---|---|---|
| AU01 | Administrator login | Access granted | Login successful | PASS |
| AU02 | Staff login | Access granted | Login successful | PASS |
| AU03 | Incorrect password | Access denied | Login rejected | PASS |
| AU04 | Unknown username | Access denied | Login rejected | PASS |
| AU05 | Duplicate username registration | Registration rejected | Registration rejected | PASS |
| AU06 | Masked password input | Password not displayed | Characters masked | PASS |
| AU07 | Five failed login attempts | Temporary cooldown | 30-second cooldown activated | PASS |
| AU08 | Login after cooldown | Valid login accepted | Login successful | PASS |
| AU09 | Successful login resets failed attempts | Counter reset | Counter reset confirmed | PASS |
| AU10 | Logout | Session terminated | Logout successful | PASS |

## 6. Password Management Testing

| Test ID | Test description | Expected result | Status |
|---|---|---|---|
| PW01 | Register account with short password | Reject password | PASS |
| PW02 | Change password using incorrect current password | Reject request | PASS |
| PW03 | Change to password shorter than 15 characters | Reject password | PASS |
| PW04 | New password confirmation mismatch | Reject request | PASS |
| PW05 | Administrator changes password | Password updated | PASS |
| PW06 | Administrator uses old password | Login rejected | PASS |
| PW07 | Administrator uses new password | Login successful | PASS |
| PW08 | Reuse current password | Reject password | PASS |
| PW09 | Staff changes password | Password updated | PASS |
| PW10 | Staff uses old password | Login rejected | PASS |
| PW11 | Staff uses new password after restart | Login successful | PASS |
| PW12 | Staff role after password change | Role remains staff | PASS |

Password storage uses PBKDF2-HMAC-SHA256 with:

- 600,000 iterations.
- Random 16-byte salts.
- 32-byte derived hashes.
- Minimum password length of 15 characters.

The stored hash format was inspected for selected accounts.

This format inspection does not constitute an independent cryptographic security audit.

## 7. Input Validation Testing

| Test ID | Test description | Expected result | Status |
|---|---|---|---|
| IV01 | Numeric first name | Input rejected | PASS |
| IV02 | Numeric last name | Input rejected | PASS |
| IV03 | Phone number containing letters | Input rejected | PASS |
| IV04 | Phone number too short | Input rejected | PASS |
| IV05 | Phone number too long | Input rejected | PASS |
| IV06 | Valid eight-digit phone format | Input accepted | PASS |
| IV07 | Valid phone format with +357 prefix | Input accepted | PASS |
| IV08 | Empty address | Input rejected | PASS |
| IV09 | Empty service | Input rejected | PASS |
| IV10 | Invalid information during client update | Input rejected | PASS |
| IV11 | Valid replacement client information | Update successful | PASS |

Phone validation checks the supported input format. It does not verify whether a telephone number exists.

## 8. Administrator Functional Testing

| Test ID | Test description | Result |
|---|---|---|
| AD01 | Administrator authentication | PASS |
| AD02 | Display all clients | PASS |
| AD03 | Search client by ID | PASS |
| AD04 | Update existing client | PASS |
| AD05 | Delete client with confirmation | PASS |
| AD06 | Reject duplicate account registration | PASS |
| AD07 | Administrator logout | PASS |

## 9. Staff Functional Testing

| Test ID | Test description | Expected result | Status |
|---|---|---|---|
| ST01 | Staff authentication | Access granted | PASS |
| ST02 | Display clients | Access granted | PASS |
| ST03 | Search clients | Access granted | PASS |
| ST04 | Attempt client update | Access denied | PASS |
| ST05 | Attempt client deletion | Access denied | PASS |
| ST06 | Attempt user registration | Access denied | PASS |
| ST07 | Password confirmation mismatch | Request rejected | PASS |
| ST08 | Change own password | Password updated | PASS |
| ST09 | Logout | Session terminated | PASS |
| ST10 | Register new client | Client saved | PASS after retest |

The staff registration test was repeated after the expected client count did not match the database count.

The repeated test successfully created client ID 15.

The record was displayed and retrieved after restarting the application.

## 10. Independent Function-Level Security Testing

### Purpose

To verify that access restrictions are enforced within individual application functions rather than relying only on menu restrictions.

### Testing Method

A separate testing program named SecurityTest.cpp was developed.

The program creates an isolated SQLite in-memory database using:

```cpp
database.openDatabase(":memory:");
```

This allows permission testing without modifying the main application database.

### Unauthenticated Access Tests

| Test ID | Restricted operation | Expected result | Actual result | Status |
|---|---|---|---|---|
| SEC01 | Register client | Access denied | Access denied | PASS |
| SEC02 | Search client | Access denied | Access denied | PASS |
| SEC03 | Display clients | Access denied | Access denied | PASS |
| SEC04 | Update client | Access denied | Access denied | PASS |
| SEC05 | Delete client | Access denied | Access denied | PASS |
| SEC06 | Register user | Access denied | Access denied | PASS |
| SEC07 | Change password | Access denied | Access denied | PASS |
| SEC11 | Unauthorised database loading | Access denied | Access denied | PASS |

### Staff Permission Tests

A temporary staff account was created inside the isolated testing database.

The account successfully authenticated with the staff role.

| Test ID | Restricted operation | Expected result | Actual result | Status |
|---|---|---|---|---|
| SEC08 | Staff attempts client update | Access denied | Access denied | PASS |
| SEC09 | Staff attempts client deletion | Access denied | Access denied | PASS |
| SEC10 | Staff attempts user registration | Access denied | Access denied | PASS |

### Independent Security Test Summary

- Total permission tests: 11
- Passed: 11
- Failed: 0
- Pass rate: 100%

Ten results were manually verified using terminal output. The additional database loading test includes a return-value check.

The test program does not currently use automated assertions to determine whether every permission test passes.

These results apply only to the tested application-level restrictions.

## 11. Database Backup Testing

A timestamped database backup was created using PowerShell while the application was closed.

The original database and backup were compared using file hashes.

The comparison returned:

```text
True
```

This confirmed that the backup matched the original database at the time of copying.

A complete backup restoration exercise was not performed.

## 12. Database Integrity and Persistence Testing

The database was opened in read-only mode using Python and SQLite.

```python
import sqlite3

conn = sqlite3.connect(
    "file:dignity_centre.db?mode=ro",
    uri=True
)

cursor = conn.cursor()

cursor.execute("PRAGMA integrity_check").fetchall()
```

Result:

```text
[('ok',)]
```

No database corruption was reported by the integrity check.

### Final Database Verification

| Test ID | Test description | Result |
|---|---|---|
| DV01 | SQLite integrity check | PASS |
| DV02 | Administrator and staff accounts verified | PASS |
| DV03 | Temporary testing account absent from main database | PASS |
| DV04 | Staff registration retest | PASS |
| DV05 | Display nine client records | PASS |
| DV06 | Retrieve new client after application restart | PASS |

### Final Observed Database State

- Client records displayed: 9
- Administrator accounts verified: 1
- Staff accounts verified: 3
- Total accounts verified: 4
- Temporary testing account in main database: 0

The last SQL client count was eight before the registration retest. Nine records were subsequently displayed by the application, and the newly added record was retrieved after restarting.

## 13. Issues Identified and Resolved

| Issue | Action taken |
|---|---|
| Legacy password hash formats | Removed obsolete demonstration accounts after creating a backup |
| Invalid phone formats in demonstration records | Corrected six demonstration phone values |
| Weak password protection | Introduced salted PBKDF2 password hashing |
| Repeated failed login attempts | Added a temporary login cooldown |
| Menu-only access restrictions | Added function-level permission checks |
| Client records retained after logout | Added clearing of the in-memory records |
| Expected client count discrepancy | Repeated registration and verified persistence |

The exact cause of the earlier missing demonstration record was not established.

## 14. Reproducing the Tests

### Compile SQLite

```powershell
gcc -c sqlite3.c -o sqlite3.o
```

### Compile the main application

```powershell
g++ -std=c++14 main.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o app.exe -lbcrypt
```

### Run the main application

```powershell
.\app.exe
```

### Compile the independent security test

```powershell
g++ -std=c++14 SecurityTest.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o security_test.exe -lbcrypt
```

### Run the independent security test

```powershell
.\security_test.exe
```

Use the temporary demonstration account credentials defined in SecurityTest.cpp when prompted.

Never use real account credentials for public testing examples.

## 15. Testing Evidence

Testing evidence was collected through terminal screenshots showing:

- Successful compilation.
- Administrator and staff authentication.
- Password validation.
- Failed login protection.
- Client input validation.
- Role-based access restrictions.
- Independent security tests.
- Database integrity verification.
- Client persistence after restarting.

Screenshots containing personal information, account details or client records should be excluded from public repositories or anonymised before publication.

## 16. Testing Limitations

- Most Stage 2 and Stage 3 tests were manually verified.
- Automated test coverage is not measured.
- Independent security tests do not currently use automated assertions.
- Direct access to the SQLite database file is outside the tested application permission controls.
- Client information is not encrypted at rest.
- Failed login protection is maintained within the running application.
- Full backup restoration has not been tested.
- Large-scale performance and concurrent database access have not been tested.
- Cross-platform compatibility has not been established for Stage 3.
- No professional security audit has been conducted.

The application remains an educational prototype and should not be used to store sensitive real-world client information.

## 17. Future Testing Improvements

- Automated unit testing.
- Automated integration testing.
- Automated permission assertions.
- Database backup restoration testing.
- Large-volume client registration testing.
- Performance testing.
- Cross-platform testing.
- Accessibility testing.
- Further privacy and security assessment.

## 18. Final Conclusion

The planned functional, authentication, password management, input validation and application-level permission tests were completed successfully, including the staff registration retest.

All eleven independent permission tests passed.

SQLite database integrity and client persistence were verified.

The results demonstrate the progress achieved during the three development stages while identifying areas requiring further testing and improvement.

Project: Dignity Centre Management System V2.0

Development stage: Stage 3

Testing completed: 21 December 2026

Status: Core development and planned testing completed. Release preparation in progress.
