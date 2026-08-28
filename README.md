*This project has been created as part of the 42 curriculum by kong.*

## Description

CPP Module 00 is the first C++ module of the 42 common core. It introduces
the language on top of the C foundations from previous modules: classes,
member functions, access control, the Orthodox Canonical Form, `std::string`,
and iostream-based I/O — all under strict `-Wall -Wextra -Werror -std=c++98`
compilation.

| Exercise | Program | What it exercises |
|---|---|---|
| **ex00 — Megaphone** | `./megaphone` | Command-line arg handling, `<cctype>`, `operator<<` overload resolution |
| **ex01 — PhoneBook** | `./phonebook` | A contact-book class holding up to 8 contacts, input validation, small interactive CLI (`ADD`/`SEARCH`/`EXIT`) |
| **ex02 — Account** | `./account` | A bank-account class with `static` members/class-wide counters, checked against a reference output log |

## Instructions

Each exercise lives in its own directory with its own `Makefile`.

```sh
cd ex00 && make   # -> ./megaphone
cd ex01 && make   # -> ./phonebook
cd ex02 && make   # -> ./account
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

Concept reference, organized per exercise. Each entry stands on its own —
term, then explanation — with a table or a code example (pulled from a real
bug or question hit while building this module) wherever that reads better
than dense inline code.

### Shared across all three exercises

- **Orthodox Canonical Form (OCF)** — the four member functions every 42
  C++ class is required to declare explicitly, regardless of whether the
  compiler-generated versions would already do the right thing. Making them
  explicit turns ownership/copy semantics into an auditable part of the
  class's public interface instead of an implicit compiler detail.

  | Member | Signature | Called when |
  |---|---|---|
  | Default constructor | `Account();` | `Account a;` |
  | Copy constructor | `Account(const Account &other);` | `Account a2(a1);` or `Account a2 = a1;` |
  | Copy assignment operator | `Account &operator=(const Account &other);` | `a2 = a1;` (both already exist) |
  | Destructor | `~Account();` | object leaves scope, or `delete` on a heap instance |

  `Contact`, `PhoneBook`, and `Account` all implement this even though none
  of them holds a raw pointer that would strictly *require* a hand-written
  version.

- **Header hygiene** — every header uses `#ifndef` / `#define` / `#endif`
  include guards to survive being `#include`d from multiple translation
  units. Shared standard-library includes (`<iostream>`, `<iomanip>`,
  `<string>`, `<cstdlib>`, `<climits>`, `<cerrno>`) are centralized in
  `ex01/phonebook.h` rather than repeated per-file, and interface (`.hpp`)
  / implementation (`.cpp`) are split per class so each translation unit
  compiles independently and only what's declared in the header is visible
  elsewhere.

- **Build system** — every Makefile compiles with
  `-Wall -Wextra -Werror -std=c++98 -g`, so any warning is a hard build
  failure. This isn't just strictness for its own sake — it caught real
  bugs during development, e.g. a `bool`-returning function missing a
  `return` on one code path. Object files are generated per source file
  under `build/`, and `clean` / `fclean` / `re` follow the standard 42
  Makefile convention.

- **`static_cast`** — the only cast used anywhere in this module, for two
  kinds of conversion:

  ```cpp
  // char -> unsigned char, before std::isdigit (see ex01 below)
  std::isdigit(static_cast<unsigned char>(str[i]));

  // long -> int, after the value has already been range-checked
  int contact_pos = static_cast<int>(strval);
  ```

  | Cast | Purpose | Needed in this module? |
  |---|---|---|
  | `static_cast` | well-defined conversions between related types | Yes — every conversion above |
  | `const_cast` | add/remove `const`/`volatile` | No — nothing here needs to strip `const` |
  | `dynamic_cast` | safe downcast through a polymorphic hierarchy | No — no inheritance/virtuals in this module |
  | `reinterpret_cast` | reinterpret unrelated types' bit pattern | No — never needed |

  Reaching for anything past `static_cast` in code shaped like this is a
  signal something else is wrong.

### ex00 — Megaphone

- **Type-driven overload resolution** — `std::ostream` (`std::cout`)
  overloads `operator<<` once per type, and the compiler picks the overload
  matching the *static type* of the expression, not what the value "looks
  like" conceptually.

  `std::toupper` (from `<cctype>`) is declared `int toupper(int ch)` — a
  carryover from C, where the return type has to also fit `EOF` (`-1`)
  alongside the 0–255 character range. So this compiles but prints the
  wrong thing:

  ```cpp
  std::cout << std::toupper(str[j]);   // sends an int -> prints "65", not 'A'
  ```

  | Overload | Selected when argument is | Output for `'a'` |
  |---|---|---|
  | `operator<<(ostream&, int)` | `int` | `65` |
  | `operator<<(ostream&, char)` | `char` | `A` |

  Forcing the argument back to `char` selects the right overload:

  ```cpp
  std::cout << static_cast<char>(std::toupper(str[j]));   // prints 'A'
  ```

- **`unsigned char` before `std::isdigit`/`std::toupper`** — on platforms
  where `char` is signed, a character outside plain ASCII produces a
  negative value. `std::isdigit(int)` (and `std::toupper`) only have
  defined behavior for inputs in `0–255` or `EOF` (`-1`) — passing a
  negative `char` value directly is undefined behavior, not just "wrong but
  harmless." `static_cast<unsigned char>` reinterprets the bit pattern into
  `0–255` *before* the implicit promotion to `int` happens:

  ```cpp
  if (!std::isdigit(static_cast<unsigned char>(str[i])))
  ```

### ex01 — PhoneBook

- **Encapsulation and const-correctness** — all member data is `private`;
  access goes only through named setters/getters (`Contact::setFirstName`,
  `getFirstName`, ...).
  - Getters return `const std::string &` rather than `std::string` — avoids
    an unnecessary copy on every call, while `const` blocks the caller from
    mutating internal state through the returned reference.
  - Member functions that don't mutate state (`getFirstName`,
    `printContact`, `isValidPhone`, ...) are marked `const`, so they're
    callable on a `const Contact &`/`const PhoneBook &`, and the compiler
    enforces that they really don't modify the object.

- **Namespaces vs `#include`** — two independent mechanisms that happen to
  be used together constantly, and easy to conflate.
  - `#include <iostream>` is a **preprocessor text-paste**: before
    compilation starts, the file's contents are literally copied into the
    current translation unit. It answers "what declarations does the
    compiler know about?"
  - `namespace std { ... }` is a **name-scoping label**: it groups
    identifiers under a prefix so they don't collide with identically-named
    things elsewhere.
  - The connection: the file `#include` pastes in happens to declare its
    names inside `namespace std { }`, so those names are only reachable as
    `std::cout`, `std::string`, etc. `#include` brings the content in;
    `namespace` dictates what the names must be called once it's there.
  - C++-ified C headers (`<cctype>`, `<cstdlib>`, `<cstdio>`, ...) are the
    canonical trap: the standard requires their declarations to live in
    `namespace std`, so `std::toupper` is guaranteed. A bare `toupper(...)`
    may also compile — most implementations dump a copy into the global
    namespace for backward compatibility — but that's non-portable. Always
    use `std::`.

- **Safe string-to-integer conversion** — validating the contact index
  typed into `PhoneBook::searchContact` surfaced a chain of C
  string-conversion pitfalls.

  | | `std::atoi` | `std::strtol` |
  |---|---|---|
  | Invalid input (`"abc"`) | returns `0` — indistinguishable from valid `"0"` | detectable via the `endptr` out-parameter |
  | Numeric overflow | **undefined behavior** | sets `errno = ERANGE`, returns `LONG_MAX`/`LONG_MIN` |
  | Safe for untrusted input in C++98? | No | Yes |

  ```cpp
  errno = 0;                               // must reset: errno is only ever *set* on failure, never cleared on success
  strval = std::strtol(str.c_str(), &endptr, 10);
  if (*endptr != '\0')                     // trailing garbage / not a full numeric string
      nok_flag = 1;
  if (errno == ERANGE || strval > INT_MAX || strval < INT_MIN)
      nok_flag = 1;
  contact_pos = static_cast<int>(strval);  // narrowing is intentional, hence the explicit cast
  ```

  (Later formalized as `std::stoi` / `std::from_chars` in C++11/17 — not
  available under `-std=c++98`.)

- **Input validation loops** — every prompt in `PhoneBook::addContact` and
  `searchContact` follows the same shape: read a line with `std::getline`,
  bail out cleanly on `std::cin.eof()` (so piping EOF or Ctrl-D doesn't
  spin forever), and re-prompt while the input is empty or fails
  validation.

  ```cpp
  do {
      std::cout << "Please enter First Name: ";
      std::getline(std::cin, input);
      if (std::cin.eof())
          return ;
  } while (input.empty());
  ```

- **Fixed-capacity ring buffer** — `PhoneBook` stores contacts in a fixed
  `Contact _contacts[8]` array and writes new entries at
  `_contact_counts % 8`, so a 9th contact silently overwrites the 1st. This
  is why `printAllContacts` and `isValidId` both cap their upper bound at
  `min(_contact_counts, 8)` instead of trusting `_contact_counts` directly
  — `_contact_counts` keeps counting past 8, but the array never holds more
  than 8 live entries.

- **Default-initialization of class-type array members** — a member left
  out of the constructor's initializer list isn't left as garbage *if* it's
  a class type: the compiler default-constructs it automatically before the
  constructor body runs. This is why `PhoneBook`'s default constructor
  works correctly despite never mentioning `_contacts`:

  ```cpp
  PhoneBook::PhoneBook() : _contact_counts(0) {}
  // equivalent to:
  //   - all 8 elements of _contacts already got Contact::Contact() called
  //   - _contact_counts(0) sets the int explicitly
  ```

  This only applies to class types. `_contact_counts` is a plain `int` — a
  built-in type — and built-ins are *not* auto-initialized; omitting it
  from the list would leave it holding indeterminate garbage. That
  asymmetry is exactly why `_contact_counts` has to appear in the list
  while `_contacts` doesn't.

  One consequence: `PhoneBook`'s copy constructor can't init `_contacts`
  directly from `other._contacts` in the initializer list — C-style arrays
  have no copy constructor of their own, so that syntax isn't legal. It has
  to default-construct all 8 elements first, then overwrite them with
  `operator=` in the body:

  ```cpp
  PhoneBook::PhoneBook(const PhoneBook &other)
  {
      for (int i = 0; i < 8; i++)
          _contacts[i] = other._contacts[i];   // construct-then-assign, not construct-as-copy
      _contact_counts = other._contact_counts;
  }
  ```

- **Shallow copy vs. deep copy** — `Contact` and `PhoneBook` never need to
  think about this distinction, because every member they hold is a
  `std::string` (or an array of objects themselves made of `std::string`s),
  and `std::string` already implements a correct deep-copy constructor
  internally. The distinction only becomes visible once a class owns a
  resource through a **raw pointer** — demonstrated separately in
  `resource/ocf.cpp`'s `Box` class:

  | | Shallow copy | Deep copy |
  |---|---|---|
  | What gets copied | the pointer **value** (an address) | the pointed-to **data** (freshly allocated) |
  | Two objects after copying | share one buffer | each own an independent buffer |
  | Mutating one afterwards | affects both | affects only the one mutated |
  | On destruction | both destructors `delete` the *same* address — double free | each destructor frees its own memory — safe |

  ```cpp
  // Box::_data is int*
  Box(const Box &other) {
      _data = new int(*other._data);   // DEEP copy: new storage, value copied in
  }
  // a shallow version would instead do: _data = other._data;
  // -- both Box objects now point at the same int, and ~Box() double-frees it
  ```

  Also worth noting from that same file: `Box b2(b1)` doesn't allocate a
  `Box` and then copy into it — storage for `b2` is already carved out the
  moment that line runs, so the copy constructor's job is only to turn
  *that* storage into a valid instance. And `operator=`'s `this != &other`
  check compares **object identity** (memory addresses), not the objects'
  contents.

### ex02 — Account

- **Static members and class-wide state** — `Account` tracks per-instance
  state (`_amount`, `_nbDeposits`, `_nbWithdrawals`) alongside `static`
  data members shared by *every* instance of the class (`_nbAccounts`,
  `_totalAmount`, `_totalNbDeposits`, `_totalNbWithdrawals`), updated from
  ordinary instance methods.

  | | Per-instance member (`_amount`) | `static` member (`_totalAmount`) |
  |---|---|---|
  | Storage | one copy per `Account` object | exactly one copy, shared across all objects |
  | Defined | inside the class body only (declaration) | also needs an out-of-class definition in the `.cpp` |
  | Accessed via | `this->_amount` implicitly | `Account::_totalAmount`, or unqualified from any member function |

  ```cpp
  // Account.hpp: declaration only
  static int _nbAccounts;

  // Account.cpp: the actual storage — required exactly once, or it's a link error
  int Account::_nbAccounts = 0;
  ```

  `static` **member functions** (`getNbAccounts`, `displayAccountsInfos`)
  follow the same idea: callable without an instance
  (`Account::getNbAccounts()`) because they only ever touch `static` data,
  never `this`.

## Resources

- [cppreference.com](https://en.cppreference.com/) — the C++ standard
  library reference used throughout (`std::string`, `<iomanip>`,
  `<cstdlib>`, iostreams).
- [C++98 / ISO/IEC 14882:1998](https://www.iso.org/standard/25845.html) —
  the language standard this module targets.
- Orthodox Canonical Form — the default constructor / copy constructor /
  copy assignment operator / destructor pattern required by the 42 C++
  modules, and the shallow-vs-deep-copy distinction it exists to make
  explicit, as illustrated in `resource/ocf.cpp`.
- `man strtol`, `man atoi` — used to reason about safe string-to-integer
  conversion and integer-overflow handling.
