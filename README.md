# Library Management System (C)

A clean, menu-driven console application written in **C11** for managing college library books. Includes struct-based records, safe input handling, issue/return tracking, case-insensitive search, and persistent storage in `library_data.txt`.

## Features

- Add books with unique ID validation and copy counts
- View all books in a formatted table
- Case-insensitive search by ID, title, or author
- Issue and return books with automatic copy-count updates
- Delete book records
- Auto-save and auto-load via `library_data.txt`
- Built-in sample college textbook loader (option `7`)

## How to Compile and Run

Works with any C11 compiler (`gcc`, `clang`, MinGW).

```bash
gcc -std=c11 -Wall -Wextra -o library main.c
./library
```

On Windows PowerShell:

```powershell
gcc -std=c11 -Wall -Wextra -o library.exe main.c
.\library.exe
```

## Project Structure

```text
library-management-c/
├── main.c       # Complete C11 source code
├── .gitignore
├── LICENSE
└── README.md
```

## What I Learned

- Structs and arrays of records in C
- Safe line input with `fgets()` and integer parsing with `strtol()`
- Text file I/O using `fopen()`, `fgets()`, and `fprintf()`
- Custom case-insensitive substring matching without non-standard functions

## License

MIT License — see [LICENSE](LICENSE).
