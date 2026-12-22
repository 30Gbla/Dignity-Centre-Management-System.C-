# Dignity Centre Management System V2.0 — Stage 4

**Early prototype: February 2024 | Current repository: March 2026 | Latest milestone: Version 2.0, Stage 4 (December 2026)**

The project originated as a separate C++ benefits-application file-management prototype, first committed on 27 February 2024. That version explored registration, searching and binary file storage. The original prototype is retained privately to avoid publishing any stored records.

The current repository is an updated version of the project, not a new repository. Its [first GitHub commit was made on 18 March 2026](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/commit/ff5031decffdf23e5013c82f695a3d2c31249f55); the original commit history is preserved.

## Project timeline

| Date | Milestone | Evidence |
|---|---|---|
| 27 February 2024 | Early C++ benefits-application prototype: registration, search and binary file storage | Original commit retained in a private predecessor repository |
| 18–19 March 2026 | Current repository established, early uploads and project documentation | [First commit](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/commit/ff5031decffdf23e5013c82f695a3d2c31249f55) |
| 23 May 2026 | Earlier project files and screenshot archive reorganized | [May commit](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/commit/3dac6f36094178202a71fac2b56c72787b6115a6) |
| 22 July 2026 | Earlier interface screenshots organized | [July commit](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/commit/e3d3795b4509a8d890b458650b53871b0c82b662) |
| 18 December 2026 | Version 2.0 Stage 1 manual functional testing | [Stage 1 evidence](screenshots/stage1-testing-evidence/) |
| 19 December 2026 | Version 2.0 Stage 2 SQLite integration and testing | [Stage 2 evidence](screenshots/stage2-testing-evidence/) |
| 21 December 2026 | Version 2.0 Stage 3 published: authentication and permissions | [Stage 3 commit](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/commit/027e7f46474f668b345c9236f1103a67391c6a7c) |
| 22 December 2026 | Version 2.0 Stage 4: membership fields and status management | [Stage 4 evidence](screenshots/stage4-testing-evidence/) |

[View the full GitHub commit history](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/commits/main/). The dates in the repository file list show the most recent changes to those files, not the age of the project.


## Project overview

The Dignity Centre Management System is a C++14 console application designed to support a community organisation with member registration, record retrieval, service information and membership administration.

The project explores how to reduce duplicated work when paper-based registration is transferred into spreadsheets. Stage 4 extends the earlier client-record prototype with additional membership information and a basic membership lifecycle.

This is an educational prototype. It has not undergone a professional security, privacy or operational-readiness audit and must not be used with real sensitive member data until those reviews and safeguards are completed.

## Engineering decisions and trade-offs

| Decision | Technical benefit | Remaining limitation |
|---|---|---|
| Move from text files to SQLite | Structured records, generated IDs and database-backed retrieval after restarting | Local database file access must be protected; the data is not encrypted at rest |
| Separate authentication from staff and administrator permissions | Different roles can access different actions; checks within functions supplement menu restrictions | Application permissions do not prevent direct filesystem access |
| Use deactivation and reactivation instead of routine permanent deletion | Membership status can change without losing the record or its original registration date | A real deployment would also need a data retention and deletion policy |
| Test with demonstration records and a separate in-memory database | Permission testing can be repeated without altering the working member database | More automated assertions, a complete Windows rerun and backup restoration tests remain future work |

The [test report](TEST_RESULTS.md) documents both successful outcomes and rejected inputs, alongside the limitations of the prototype. The [stage-by-stage screenshot evidence](screenshots/) links original terminal captures to each milestone.

## Stage 4 features

### Member management
- Register members with first name, last name and service required.
- Capture optional phone number, address and preferred language.
- Capture optional household size.
- Assign a database-generated member ID.
- Record a registration date and default membership status.
- Search members and display member information.
- Update editable member details while retaining the member ID, registration date and membership status.
- Deactivate and reactivate members without routinely deleting their records.

### User access
- First-time administrator setup.
- Administrator and staff accounts.
- Password authentication and password changes.
- Role-based menu options and function-level permission checks.
- Staff can register, search and display members.
- Administrator-only operations include member updates, membership status changes and user registration.

### Data and password handling
- SQLite database storage.
- Prepared statements for database operations shown in the implementation.
- PBKDF2-HMAC-SHA256 password hashing through the Windows BCrypt API.
- Random salts and password verification.
- Input validation for names, phone number format, service and household size.

Phone validation checks formatting only; it does not verify that a number exists or belongs to the person entering it.

## Technologies
- C++14
- SQLite
- Windows BCrypt API
- GCC / G++
- Visual Studio Code
- PowerShell
- Git and GitHub

## Source files

| File | Purpose |
|---|---|
| `main.cpp` | Database initialisation and application entry point |
| `Person.h`, `Person.cpp` | Member data model, input validation and display |
| `System.h`, `System.cpp` | Application workflow, authentication, permissions and menus |
| `Database.h`, `Database.cpp` | SQLite schema, migration and data operations |
| `Password.h`, `Password.cpp` | Password hashing and verification |
| `SecurityTest.cpp` | Independent, in-memory permission test driver |
| `sqlite3.c`, `sqlite3.h` | SQLite amalgamation source and header |
| `TEST_RESULTS.md` | Testing history, observed Stage 4 results and limitations |

## Build on Windows

Run these commands from the project directory in PowerShell.

### 1. Compile SQLite

```powershell
gcc -c sqlite3.c -o sqlite3.o
```

### 2. Compile the application

```powershell
g++ -std=c++14 -Wall -Wextra -pedantic main.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o app.exe -lbcrypt
```

### 3. Run the application

```powershell
.\app.exe
```

On first launch with a new database, the application requests creation of the first administrator account. Use a unique password that meets the application's minimum length requirement.

## Build and run the independent security test

Compile separately from the main application:

```powershell
g++ -std=c++14 -Wall -Wextra -pedantic SecurityTest.cpp System.cpp Database.cpp Person.cpp Password.cpp sqlite3.o -o SecurityTest.exe -lbcrypt
```

Then run:

```powershell
.\SecurityTest.exe
```

The test uses an in-memory SQLite database. It creates a temporary staff account and exercises unauthenticated and staff-restricted operations. The current test driver prints the outcomes, but it does not automatically assert every expected denial. Do not interpret its output as a complete automated security audit.

## Membership status behaviour

Administrators can deactivate and reactivate a member. The member record remains in SQLite and the status is persisted. The Stage 4 manual testing recorded successful status changes and retrieval of both `Active` and `Inactive` after restarting the application.

The application currently retains the legacy `clients` table and related function names internally while presenting the records as members in the user interface. This is a naming inconsistency, not a separate member table.

## Testing

The testing report includes the previously documented Stage 1–3 results and the Stage 4 evidence supplied on 22 December 2026.

Stage 4 evidence includes:
- Member registration with optional membership fields.
- Rejection of invalid names, phone formats, empty service values and invalid household sizes.
- Search by member ID and name.
- Member update.
- Administrator deactivation and reactivation.
- Retrieval of both membership statuses after application restarts.
- Staff restrictions on administrator-only operations.
- Independent security-test terminal output.

See [`TEST_RESULTS.md`](TEST_RESULTS.md) for the recorded test cases and limitations. Some earlier Stage 1–3 results are carried forward from the prior report and were not all repeated during Stage 4.

## Evidence and privacy

The public repository includes selected genuine test screenshots. The member records shown in the evidence are fictional test data, confirmed by the developer. Screenshots with more realistic-looking telephone numbers are not included. Do not commit the live SQLite database, database backups, executable files, private credentials or real member records.

## Known limitations and next improvements

- Console-based interface.
- Windows-specific BCrypt dependency.
- SQLite data is not encrypted at rest.
- Application role checks do not protect the database file from direct filesystem access.
- The independent security test does not yet use automated assertions for every case.
- Full backup restoration has not been tested.
- Large-volume and concurrent-access performance have not been tested.
- No professional security audit has been conducted.
- Audit logging, reports, CSV export and the organisation's other requested modules remain future development unless separately implemented and tested.

## Development history

- **Stage 1:** Initial member/client record management and file-based functionality.
- **Stage 2:** SQLite persistence and database-backed record operations.
- **Stage 3:** Authentication, administrator/staff roles, password handling and access controls.
- **Stage 4:** Additional membership information, validation improvements, member status deactivation/reactivation and persistence testing.

**Current status:** Stage 4 membership functionality and manual test results are documented; additional privacy-safe screenshots, broader automated testing, and production-readiness review remain in progress.

## Testing evidence by stage

| Stage | Milestone | Evidence |
|---|---|---|
| 1 | File-backed client management | [Stage 1 screenshots](screenshots/stage1-testing-evidence/) |
| 2 | Migration to SQLite | [Stage 2 screenshots](screenshots/stage2-testing-evidence/) |
| 3 | Authentication and permission controls | [Stage 3 screenshots](screenshots/stage3-testing-evidence/) |
| 4 | Membership information and status lifecycle | [Stage 4 screenshots](screenshots/stage4-testing-evidence/) |

These folders contain selected original Windows screenshots from the relevant development stage, not simulated images. See the [complete testing report](TEST_RESULTS.md) for additional documented checks; some early images with personal-looking addresses or contact information are not republished here.

## Stage 4 screenshots

### Windows compilation, database integrity and backup
Both the main application and independent test compiled with exit code 0. The integrity check returned `ok` and the backup matched its source at copy time (not a restore test). The earlier staff menu at the top predates this recompilation.

![Stage 4 Windows compilation and backup verification](screenshots/stage4-testing-evidence/stage-4-build-and-backup.webp)

### Administrator membership menu
After recompilation, database migration and sign-in succeeded; the administrator menu includes deactivation and reactivation.

![Stage 4 administrator membership menu](screenshots/stage4-testing-evidence/stage-4-admin-membership-menu.webp)

### Independent permission testing
The in-memory test shows unauthenticated database loading blocked and staff attempts to update, deactivate, reactivate or register users denied. The printed credentials are solely the hard-coded, temporary test fixture in `SecurityTest.cpp`, not a production account. Only the database-loading check is asserted automatically.

![Stage 4 function-level permission test](screenshots/stage4-testing-evidence/stage-4-independent-permission-test.webp)

### Registration with optional fields blank (earlier Stage 4 build)
Test member ID 3 was registered successfully without telephone number, address, preferred language or household size. The menu in this screenshot predates deactivation/reactivation.

![Stage 4 optional member registration test](screenshots/stage4-testing-evidence/stage-4-optional-registration.webp)

### Search validation (earlier Stage 4 build)
A search for nonexistent ID 99999 returned no matching record. Empty search input was rejected.

![Stage 4 missing record and empty search outcomes](screenshots/stage4-testing-evidence/stage-4-search-validation.webp)

### Deactivation and reactivation
A fictional test member (ID 4) changed to Inactive, then Active, without deleting the original record.

![Stage 4 deactivation test](screenshots/stage4-testing-evidence/stage-4-member-deactivation.webp)

![Stage 4 reactivation test](screenshots/stage4-testing-evidence/stage-4-member-reactivation.webp)

### Status after restarting
The recorded activity shows ID 4 retrieved as Active after one restart and Inactive after a later deactivation and restart.

![Stage 4 active status retrieved after restart](screenshots/stage4-testing-evidence/stage-4-active-restart.webp)

![Stage 4 inactive status retrieved after restart](screenshots/stage4-testing-evidence/stage-4-inactive-restart.webp)

The [testing report](TEST_RESULTS.md) also documents the recorded registration, invalid input, update, and status persistence cases. A separate review check using a synthetic database verified the schema migration, new member fields, status validation, and status persistence after reopening; this did not exercise Windows authentication.

## Stage 3 screenshots


### Login menu

The Stage 3 console application connects to SQLite and displays the login menu.

![Stage 3 console login menu after a successful SQLite connection](screenshots/stage3-testing-evidence/stage-3-login.webp)

### Staff permissions check

The test uses a temporary staff account. It shows that updating or deleting client records and creating user accounts require administrator permissions.

![Stage 3 test output showing staff access denied for three administrator-only actions](screenshots/stage3-testing-evidence/stage-3-staff-permissions.webp)


### Failed login and recovery

Repeated incorrect sign-ins triggered a 30-second cooldown. After the wait, a correct sign-in succeeded (AU07–AU08).

![Failed sign-in, cooldown, and a successful administrator sign-in after the wait](screenshots/stage3-testing-evidence/stage-3-login-recovery.webp)

### Invalid input rejected

The registration form rejected a numeric first name and prompted for the field again rather than saving it (IV01).

![Registration screen rejecting a numeric first name](screenshots/stage3-testing-evidence/stage-3-input-validation.webp)

### Backup verification

A file-hash comparison returned true: the backup matched the original database at the time of copying. This was not a restore test.

![PowerShell output confirming that the original database and backup hashes match](screenshots/stage3-testing-evidence/stage-3-backup-verification.webp)

### What changed after a retest

In the first staff registration run, the record count did not match what was expected. The cause was not confirmed. On retest, the application saved a demonstration record, and staff retrieved that same record by ID after a restart (ST10, DV06). The record itself is not shown here to avoid publishing personal-looking data.

See the [Stage 3 test report](https://github.com/30Gbla/Dignity-Centre-Management-System.C-/blob/8f18b58f09881ef6546b48868c5ed245737d5458/TEST_RESULTS.md) for the documented earlier cases, including 11 of 11 Stage 2 database tests and 11 of 11 Stage 3 function-level permission checks. These are prototype results, not an external audit.
