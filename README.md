*This project has been created as part of the 42 curriculum by kong.*

# CPP Module 00

## Description

CPP Module 00 is the first C++ module of the 42 common core. It introduces
the language on top of the C foundations from previous modules: classes,
member functions, access control, the Orthodox Canonical Form, `std::string`,
and iostream-based I/O — all under strict `-Wall -Wextra -Werror -std=c++98`
compilation.

The module is split into three independent exercises:

- **ex00 — Megaphone**: a command-line program that uppercases and echoes
  its arguments.
- **ex01 — PhoneBook**: a contact book class holding up to 8 contacts, with
  input validation and a small interactive CLI (`ADD` / `SEARCH` / `EXIT`).
- **ex02 — Account**: a bank-account class exercising static members and
  class-wide counters, implemented against a fixed interface and checked
  against a reference log of expected output.

## Instructions

Each exercise lives in its own directory with its own `Makefile`.

```sh
cd ex00 && make   # -> ./megaphone
cd ex01 && make   # -> ./phonebook
cd ex02 && make   # -> ./account  (once implemented)
```

Standard targets are available in every Makefile: `make`, `make clean`,
`make fclean`, `make re`.

### ex00 — Megaphone

```sh
./megaphone hello world
# HELLO WORLD
./megaphone
# * LOUD AND UNBEARABLE FEEDBACK NOISE *
```

### ex01 — PhoneBook

```sh
./phonebook
Please enter command - ADD, SEARCH, EXIT
```

Type `ADD` to be prompted for a contact's first name, last name, nickname,
darkest secret, and phone number (empty fields and non-digit phone numbers
are rejected and re-prompted). Type `SEARCH` to list all saved contacts in
a truncated table and look one up by index. Type `EXIT` to quit.

### ex02 — Account

```sh
./account
```

Runs the reference test harness (`tests.cpp`) against the `Account`
implementation: creates several accounts, applies a batch of deposits then
withdrawals, and logs every operation with a timestamp. Output is expected
to match `resource/19920104_091532.log` line for line.

## Technical

Concepts and design decisions practiced across the three exercises.

### Orthodox Canonical Form

Every class (`Contact`, `PhoneBook`, and `Account`) implements the four
canonical member functions: default constructor, copy constructor, copy
assignment operator, and destructor. Even when a class holds no raw
pointers (so the compiler-generated versions would technically work), the
42 C++ modules require them to be declared and defined explicitly — this
makes ownership and copy semantics an explicit, auditable part of the
class's interface rather than an implicit compiler detail.

### Encapsulation and const-correctness

- All member data is `private`; access goes through named setters/getters
  only (`Contact::setFirstName`, `getFirstName`, ...).
- Getters return `const std::string &` rather than `std::string` — avoids
  an unnecessary copy on every call while `const` prevents the caller from
  mutating the object's internal state through the reference.
- Member functions that don't mutate state (`getFirstName`, `printContact`,
  `isValidPhone`, ...) are marked `const`, so they can be called on
  `const Contact &`/`const PhoneBook &` and the compiler enforces that they
  really don't modify the object.

### Header hygiene

- Every header uses `#ifndef` / `#define` / `#endif` include guards to
  survive being `#include`d from multiple translation units.
- Shared standard-library includes (`<iostream>`, `<iomanip>`, `<string>`,
  `<cstdlib>`, `<climits>`, `<cerrno>`) are centralized in
  `my_old_phonebook.h` rather than repeated per-file.
- Interface (`.hpp`) and implementation (`.cpp`) are split per class
  (`Contact`, `PhoneBook`) so each translation unit compiles independently
  and only what's declared in the header is visible to other files.

### Namespaces vs headers

`#include` and `namespace` are independent mechanisms that happen to be used together constantly.

- `#include <iostream>` is a **preprocessor text-paste**: before compilation starts, the preprocessor literally copies the contents of that file into the current translation unit. It answers "what declarations does the compiler know about?"
- A `namespace` is a **name-scoping label**: it groups identifiers under a prefix so they don't collide with identically-named things elsewhere. `namespace std { ... }` wraps the entire C++ standard library.

The connection: the file that gets pasted in by `#include` happens to declare its names inside `namespace std { }`, so those names are only reachable as `std::cout`, `std::string`, etc. The `#include` brought the content in; the `namespace` dictates what the names must be called once it's there.

C++-ified C headers (`<cctype>`, `<cstdlib>`, `<cstdio>`, ...) are the canonical case: the standard requires their declarations to live in `namespace std`, so `std::toupper` is guaranteed. A bare `toupper(...)` may also compile — most implementations dump a copy into the global namespace for backward-compatibility — but that's non-portable and not guaranteed. Always use `std::`.

### `std::toupper`, `operator<<` overloads, and type-driven dispatch

A subtle bug in `ex00/megaphone.cpp` illustrates how C++ selects function overloads based on type. `std::toupper` (from `<cctype>`) is declared as `int toupper(int ch)` — an inheritance from C where the return type accommodates `EOF` (-1) alongside the full 0–255 character range. Writing:

```cpp
std::cout << std::toupper(str[j]);   // prints a number, not a character
```

sends an `int` to `operator<<`. `std::ostream` has separate overloads for every type:

```cpp
ostream& operator<<(ostream&, int);    // prints the numeric value: 65
ostream& operator<<(ostream&, char);   // prints the character:      A
```

The compiler picks the `int` overload because that's exactly what `toupper` returns, so `'A'` prints as `65`. Casting back to `char` forces selection of the `char` overload:

```cpp
std::cout << static_cast<char>(std::toupper(str[j]));   // prints A
```

The same type-dispatch principle explains the `unsigned char` cast before `std::isdigit`: on platforms where `char` is signed, non-ASCII characters produce negative values, which are undefined behavior for the `isdigit(int)` interface (valid inputs are 0–255 plus `EOF = -1`). `static_cast<unsigned char>` reinterprets the bit pattern into the 0–255 range before implicit promotion to `int` occurs.

### Safe string-to-integer conversion

Validating the contact index typed into `PhoneBook::searchContact` surfaced
a chain of C string-conversion pitfalls:

- `std::atoi` has **no error signalling**: invalid input (`"abc"`) and
  valid input (`"0"`) both return `0`, and its behavior on numeric overflow
  is **undefined**, not just wrong.
- `std::strtol` fixes both problems: it takes an `endptr` out-parameter to
  detect trailing garbage/empty strings, and sets `errno = ERANGE` on
  overflow instead of invoking undefined behavior — the standard C++98 way
  to parse an integer safely (later formalized as `std::stoi`/
  `std::from_chars` in C++11/17).
- `errno` must be reset to `0` immediately before the `strtol` call, since
  the C library only *sets* `errno` on failure and never clears it on
  success — a stale `ERANGE` from a previous call can otherwise cause a
  false rejection.
- After validating the parsed `long` fits the target range, the narrowing
  `static_cast<int>` documents that the shrink from `long` to `int` is
  intentional rather than an implicit, silently-narrowing conversion.

### Input validation loops

Every prompt in `PhoneBook::addContact` and `searchContact` follows the
same `do { ... } while (condition)` shape: read a line with
`std::getline`, bail out cleanly on `std::cin.eof()` (so piping EOF or
Ctrl-D doesn't loop forever), and re-prompt while the input is empty or
fails validation (`isValidPhone`, `isValidId`).

### Fixed-capacity ring buffer

`PhoneBook` stores contacts in a fixed `Contact _contacts[8]` array and
writes new entries at `_contact_counts % 8`, so the 9th contact silently
overwrites the 1st — a minimal ring buffer, and the reason `printAllContacts`
and `isValidId` both cap their upper bound at
`min(_contact_counts, 8)` rather than trusting `_contact_counts` directly.

### Static members and class-wide state (ex02)

`Account` tracks per-instance state (`_amount`, `_nbDeposits`, ...)
alongside `static` class-wide counters (`_nbAccounts`, `_totalAmount`,
`_totalNbDeposits`, `_totalNbWithdrawals`) shared by every instance and
updated from instance methods (`makeDeposit`, `makeWithdrawal`) — a first
exposure to `static` data members/member functions and to the difference
between per-object and per-class state.

### Casts

`static_cast` is used for every conversion in this module (`char` →
`unsigned char` before `std::isdigit`, `long` → `int` after range-checking).
`const_cast`, `dynamic_cast`, and `reinterpret_cast` were deliberately not
needed: nothing here requires stripping `const`, downcasting through a
polymorphic hierarchy, or reinterpreting unrelated types — a useful signal
that reaching for anything past `static_cast` in this kind of code would be
a red flag.

### Build system

Each exercise's Makefile compiles with `-Wall -Wextra -Werror -std=c++98
-g`, so any warning is a hard build failure — including the ones that
caught real bugs during development, such as a `bool`-returning function
missing a `return` on one path. Object files are generated per source file
under `build/`, and `clean` / `fclean` / `re` follow the standard 42
Makefile convention.

## Resources

- [cppreference.com](https://en.cppreference.com/) — the C++ standard
  library reference used throughout (`std::string`, `<iomanip>`,
  `<cstdlib>`, iostreams).
- [C++98 / ISO/IEC 14882:1998](https://www.iso.org/standard/25845.html) —
  the language standard this module targets.
- Orthodox Canonical Form — the default constructor / copy constructor /
  copy assignment operator / destructor pattern required by the 42 C++
  modules, as illustrated in `resource/ocf.cpp`.
- `man strtol`, `man atoi` — used to reason about safe string-to-integer
  conversion and integer-overflow handling.