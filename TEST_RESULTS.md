# Dignity Centre Management System V2.0
# Software Testing Report

## 1. Testing Objectives

The purpose of testing is to verify the functionality, reliability, data persistence, input validation and application-level access controls of the Dignity Centre Management System.

This report records testing evidence from Stages 1–4. Results are marked as passed only where the supplied report or terminal screenshots provide evidence. Tests that have not been demonstrated are identified as pending or not independently verified.

## 2. Testing Environment

| Component | Environment |
|---|---|
| Operating system | Windows |
| Programming language | C++14 |
| Compiler | GCC / G++ |
| Development environment | Visual Studio Code |
| Database | SQLite |
| Password security | Windows BCrypt API |
| Database verification | Python and SQLite |
| Terminal | PowerShell |
| Stage 4 testing date | 22 December 2026 |

The project was compiled using `g++` with C++14 and warning flags. The Windows build links against the BCrypt library.

## 3. Stage 1 – Client Management Testing

The Stage 1 tests were performed using scripted sessions in a temporary directory.

The supplied Stage 3 report records the following checks as passed:

- Two registrations with identical names received IDs 1 and 2.
- An update reported success and displayed the replacement name.
- Cancelling a deletion reported cancellation.
- Confirming a deletion reported success.
- An unknown update ID returned a not-found result.
- A new registration after deletion received ID 3.
- After restarting, updated and new names were displayed, the deleted name was absent, and an address containing a comma was preserved.

Windows manual tests were pending at the end of Stage 1.

These checks do not establish comprehensive correctness, crash-safe saving or security.

## 4. Stage 2 – SQLite Database Testing

The application was compiled on Windows using G++ and C++14.

| Test ID | Test description | Recorded result |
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

The supplied earlier report records all 11 Stage 2 database tests as passed. Database persistence was confirmed after restarting the application.

## 5. Stage 3 – Authentication Testing

The supplied earlier report records the following authentication tests:

| Test ID | Test description | Expected result | Recorded actual result | Status |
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

These are results carried forward from the previously supplied testing report; they were not all repeated during the Stage 4 terminal session.

## 6. Password Management Testing

The earlier report records the following password management tests:

| Test ID | Test description | Recorded result |
|---|---|---|
| PW01 | Register account with short password | PASS |
| PW02 | Change password using incorrect current password | PASS |
| PW03 | Change to password shorter than 15 characters | PASS |
| PW04 | New password confirmation mismatch | PASS |
| PW05 | Administrator changes password | PASS |
| PW06 | Administrator uses old password | PASS |
| PW07 | Administrator uses new password | PASS |
| PW08 | Reuse current password | PASS |
| PW09 | Staff changes password | PASS |
| PW10 | Staff uses old password | PASS |
| PW11 | Staff uses new password after restart | PASS |
| PW12 | Staff role after password change | PASS |

The earlier report describes password storage using PBKDF2-HMAC-SHA256 with 600,000 iterations, random 16-byte salts and 32-byte derived hashes, with a minimum password length of 15 characters.

The earlier report also states that selected stored hash formats were inspected. This is not an independent cryptographic security audit.

## 7. Stage 4 – Membership Information and Input Validation

Stage 4 extends the member record with additional membership information.

The member record includes:

- Member ID
- First name and last name
- Phone number
- Address
- Service required
- Registration date
- Membership status
- Preferred language
- Household size

### 7.1 Registration tests

The terminal screenshots supplied during Stage 4 show successful registrations with the additional membership fields.

| Test ID | Test description | Observed result | Status |
|---|---|---|---|
| MBR01 | Register a member with all additional fields | Member ID 2 created and details displayed | PASS |
| MBR02 | Register a member with optional phone and address left blank | Member ID 3 created; missing values displayed as “Not provided” | PASS |

The same two records also demonstrate the language and household-size fields; these are not counted as separate registrations.

The screenshots also show registration dates being assigned and new members receiving the default Active membership status.

### 7.2 Input validation tests

A registration attempt was made using invalid values. The terminal output showed that the program rejected invalid input and requested replacement values.

| Test ID | Test input | Observed result | Status |
|---|---|---|---|
| IV01 | Numeric first name (`12345`) | Rejected; valid first name requested | PASS |
| IV02 | Numeric last name (`45678`) | Rejected; valid last name requested | PASS |
| IV03 | Phone containing letters (`abc123`) | Rejected | PASS |
| IV04 | Phone number too short (`123`) | Rejected | PASS |
| IV05 | Valid international phone format with `+357` | Accepted | PASS |
| IV06 | Empty service | Rejected; service requested again | PASS |
| IV07 | Negative household size (`-5`) | Rejected | PASS |
| IV08 | Non-numeric household size (`abc`) | Rejected | PASS |
| IV09 | Household size zero (`0`) | Rejected | PASS |
| IV10 | Positive household size (`3`) | Accepted | PASS |

The registration code also allows the user to leave optional phone, address, preferred language and household size blank. A blank household size is represented as unknown (zero internally).

Phone-format validation does not establish that a telephone number exists or belongs to the person registering.

## 8. Stage 4 – Member Search and Update Testing

The supplied terminal screenshots show member search and update operations.

| Test ID | Test description | Observed result | Status |
|---|---|---|---|
| MS01 | Search using an unknown ID (`99999`) | “No matching record found” | PASS |
| MS02 | Submit an empty search | “Search cannot be empty” | PASS |
| MS03 | Search member by ID 5 | Correct member record displayed | PASS |
| MS04 | Search by name | Matching member records displayed | PASS |
| MS05 | Update member ID 5 | Updated information saved successfully | PASS |
| MS06 | Search updated member by ID after update | Updated details displayed | PASS |

The update screenshot shows the member's address, service, phone number, preferred language and household size being replaced. The application displayed “Member updated successfully.”

## 9. Stage 4 – Membership Status Management

Stage 4 adds administrator-controlled membership deactivation and reactivation.

### 9.1 Deactivation

| Test ID | Test description | Observed result | Status |
|---|---|---|---|
| MS07 | Administrator deactivates member ID 4 | Confirmation accepted; status changed to Inactive | PASS |

The terminal screenshot shows:

```text
Deactivate this member? (y/n): y

Membership status updated successfully.
New status: Inactive
```

### 9.2 Reactivation

| Test ID | Test description | Observed result | Status |
|---|---|---|---|
| MS08 | Administrator reactivates member ID 4 | Confirmation accepted; status changed to Active | PASS |

The terminal screenshot shows:

```text
Reactivate this member? (y/n): y

Membership status updated successfully.
New status: Active
```

### 9.3 Persistence after application restart

The application was exited and started again. The administrator searched for member ID 4.

The search result showed:

```text
Member ID: 4
Membership Status: Active
```

A further deactivation was then performed. After restarting and searching for member ID 4 again, the result showed:

```text
Member ID: 4
Membership Status: Inactive
```

| Test ID | Test description | Observed result | Status |
|---|---|---|---|
| MS09 | Retrieve Active status after restart | Active status displayed | PASS |
| MS10 | Retrieve Inactive status after restart | Inactive status displayed | PASS |

These tests provide evidence that both membership status changes were saved to SQLite and retrieved after restarting the application.

## 10. Role-Based Access Control Testing

The supplied screenshots and source show administrator and staff access restrictions. The earlier staff-menu evidence predates the final membership-status recompilation; the final staff menu was checked in source, not a separate screenshot.

The staff menu does not offer administrator-only member-management options such as deactivation and reactivation. Attempts to access restricted operations through the menu produced an access-denied message.

| Test ID | Test description | Observed result | Status |
|---|---|---|---|
| RBAC01 | Staff attempts a restricted member-removal option in an earlier build | Access denied; administrator permission required | PASS |
| RBAC02 | Staff attempts user registration through restricted menu option | Access denied; administrator permission required | PASS |
| RBAC03 | Staff attempts member update through restricted menu option | Access denied; administrator permission required | PASS |

The application also provides function-level permission checks, which were tested separately as described below.

## 11. Independent Function-Level Security Testing

### 11.1 Purpose

A separate program, `SecurityTest.cpp`, was used to test access restrictions within application functions rather than relying only on menu restrictions.

### 11.2 Testing method

The test program creates an isolated in-memory SQLite database:

```cpp
database.openDatabase(":memory:");
```

This keeps the independent permission tests separate from the main application database.

### 11.3 Unauthenticated access tests

The supplied SecurityTest.cpp invokes the following operations before a user logs in:

| Test ID | Restricted operation | Expected result |
|---|---|---|
| SEC01 | Register member | Access denied |
| SEC02 | Search member | Access denied |
| SEC03 | Display members | Access denied |
| SEC04 | Update member | Access denied |
| SEC05 | Deactivate member | Access denied |
| SEC06 | Reactivate member | Access denied |
| SEC07 | Register user | Access denied |
| SEC08 | Change password | Access denied |
| SEC09 | Load database records | Access denied |

The terminal output confirms that unauthorised database loading was blocked and returned the expected failure result.

### 11.4 Staff permission tests

A temporary staff account was created in the isolated test database and authenticated successfully.

The supplied terminal output shows the following restrictions:

| Test ID | Staff operation | Observed result | Status |
|---|---|---|---|
| SEC10 | Attempt member update | Access denied; administrator permission required | PASS |
| SEC11 | Attempt member deactivation | Access denied; administrator permission required | PASS |
| SEC12 | Attempt member reactivation | Access denied; administrator permission required | PASS |
| SEC13 | Attempt user registration | Access denied; administrator permission required | PASS |

The terminal output also shows that the temporary staff account logged out successfully.

### 11.5 Security test limitations

The current `SecurityTest.cpp` displays the results of permission checks, but it does not automatically assert every expected outcome and calculate a pass rate. The unauthorised database-loading check does include a return-value check.

Therefore, the terminal output supports the observed access-denied results, but a fully automated permission-test pass rate has not been established.

## 12. Database Backup, Integrity and Persistence

### 12.1 Backup verification

The earlier report records that a timestamped backup was created while the application was closed. PowerShell file hashes were compared and the result was `True`, confirming that the copied backup matched the original file at that time.

A complete backup restoration exercise has not been demonstrated.

### 12.2 Database integrity

The earlier report records a read-only SQLite integrity check using:

```python
import sqlite3

conn = sqlite3.connect(
    "file:dignity_centre.db?mode=ro",
    uri=True
)

cursor = conn.cursor()
cursor.execute("PRAGMA integrity_check").fetchall()
```

Recorded result:

```text
[('ok',)]
```

No database corruption was reported by that check.

### 12.3 Stage 4 persistence verification

The Stage 4 terminal screenshots provide additional evidence that:

- Newly registered member information was displayed after registration.
- Updated member information could be retrieved through search.
- Membership status changes were retrieved after restarting the application.
- Both Active and Inactive statuses were successfully retrieved after restart.

The screenshots do not by themselves establish a complete backup restoration test or protection against every possible data-loss scenario.

## 13. Issues Identified and Resolved

The earlier testing report records the following issues and actions:

| Issue | Action recorded |
|---|---|
| Legacy password hash formats | Obsolete demonstration accounts removed after creating a backup |
| Invalid phone formats in demonstration records | Six demonstration phone values corrected |
| Weak password protection | Salted PBKDF2 password hashing introduced |
| Repeated failed login attempts | Temporary login cooldown added |
| Menu-only access restrictions | Function-level permission checks added |
| Client records retained after logout | In-memory records cleared on logout |
| Expected client count discrepancy | Registration repeated and persistence verified |

Stage 4 testing additionally demonstrated that invalid names, phone formats, empty service values and invalid household sizes are rejected during registration.

The exact cause of the earlier missing demonstration record was not established.

## 14. Reproducing the Tests

### 14.1 Compile SQLite

```powershell
gcc -c sqlite3.c -o sqlite3.o
```

### 14.2 Compile the main application

```powershell
g++ -std=c++14 -Wall -Wextra -pedantic main.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o app.exe -lbcrypt
```

### 14.3 Run the main application

```powershell
.\app.exe
```

### 14.4 Compile the independent security test

```powershell
g++ -std=c++14 -Wall -Wextra -pedantic SecurityTest.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o SecurityTest.exe -lbcrypt
```

### 14.5 Run the independent security test

```powershell
.\SecurityTest.exe
```

Use only the temporary demonstration credentials defined in `SecurityTest.cpp` when prompted. Never publish real account credentials.

## 15. Testing Evidence

Terminal screenshots collected during Stage 4 show:

- Successful compilation and application startup.
- Administrator and staff authentication.
- Member registration with additional membership information.
- Optional registration fields left blank.
- Rejection of invalid names and phone numbers.
- Rejection of empty service values.
- Rejection of negative, non-numeric and zero household sizes.
- Successful registration with valid information.
- Search by member ID and name.
- Rejection of unknown and empty searches.
- Successful member updates.
- Successful member deactivation.
- Successful member reactivation.
- Active status retrieved after restarting the application.
- Inactive status retrieved after restarting the application.
- Staff access restrictions.
- Independent security-test output.

The following screenshots from the recorded Windows session are included in the repository:

```text
screenshots/stage4-testing-evidence/
    stage-4-build-and-backup.webp
    stage-4-admin-membership-menu.webp
    stage-4-independent-permission-test.webp
    stage-4-optional-registration.webp
    stage-4-search-validation.webp
    stage-4-member-deactivation.webp
    stage-4-member-reactivation.webp
    stage-4-active-restart.webp
    stage-4-inactive-restart.webp
```

The developer confirmed the member records in these screenshots are fictional tests. Images with more realistic-looking telephone numbers have been left out. The optional-registration and search-validation images are from an earlier Stage 4 build before the membership status menu change. The temporary, in-memory test credential shown in the independent test is a public test fixture only, not a real account.

### Additional independent database review (22 December 2026)

A separate review executed the supplied SQLite amalgamation and the Stage 4 database and person-model source in a Linux test harness, with a new synthetic database and assertions. This is separate from the author's manual Windows testing. The checks passed:

| Check | Result |
|---|---|
| Repeat schema migration | PASS |
| Register synthetic record, generated ID, extra fields, default Active status | PASS |
| Reject invalid status, set Inactive and reopen the database | PASS |
| Set Active and reopen; preserve ID and registration date | PASS |

This test did not invoke the Windows BCrypt or application authentication code. A full rebuild and final end-to-end rerun on Windows remain separate from this check. See [DatabaseSmokeTest.cpp](DatabaseSmokeTest.cpp) for the reproducible database-only checks.

On Linux, build these checks without the unused Windows password-verification function:

```bash
gcc -c sqlite3.c -o /tmp/stage4-sqlite.o
g++ -std=c++14 -ffunction-sections -fdata-sections -I. DatabaseSmokeTest.cpp Database.cpp Person.cpp /tmp/stage4-sqlite.o -Wl,--gc-sections -ldl -lpthread -o /tmp/stage4-smoke
test_dir=$(mktemp -d)
/tmp/stage4-smoke "$test_dir/demo.db"
```

Use a new empty database path; this test is not intended for real member data.

## 16. Testing Limitations

- Several Stage 1–3 results are carried forward from the earlier testing report and were not all repeated during Stage 4.
- Most application tests are manually verified.
- Automated test coverage is not measured.
- Independent security tests do not currently use automated assertions for every permission check.
- Direct access to the SQLite database file is outside the tested application permission controls.
- Client information is not encrypted at rest.
- Failed-login protection is maintained within the running application.
- Full backup restoration has not been tested.
- Large-scale performance and concurrent database access have not been tested.
- Cross-platform compatibility has not been established for the current Windows Stage 4 build.
- No professional security audit has been conducted.

The application remains an educational prototype and should not be used to store sensitive real-world client information.

## 17. Future Testing Improvements

- Add automated unit tests.
- Add automated integration tests.
- Add automated permission assertions to `SecurityTest.cpp`.
- Test backup restoration.
- Test large-volume member registration.
- Test performance and concurrent database access.
- Test cross-platform compatibility.
- Conduct accessibility testing.
- Conduct further privacy and security assessment.
- Save and organise the final Stage 4 screenshots in the repository.

## 18. Final Conclusion

The evidence supplied for Stage 4 demonstrates successful member registration with additional membership fields, input validation, member searching, member updates, membership deactivation and reactivation, and persistence of both Active and Inactive membership statuses after restarting the application.

The supplied partial independent security-test output demonstrates that unauthenticated database loading and the four restricted staff operations were denied; the earlier unauthenticated calls are present in the test driver but not all visible in the selected screenshot.

Earlier Stage 1–3 results are carried forward rather than represented as newly repeated Stage 4 tests. The original [Stage 3 report](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/blob/8f18b58f09881ef6546b48868c5ed245737d5458/TEST_RESULTS.md) preserves further detail.

The project has made substantial progress. Further automated testing, backup restoration testing and security assessment remain outstanding.

**Project:** Dignity Centre Management System V2.0  
**Development stage:** Stage 4  
**Stage 4 testing evidence supplied:** 22 December 2026  
**Status:** Stage 4 functional testing documented; further testing and release preparation remain in progress.
