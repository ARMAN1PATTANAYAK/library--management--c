/*
 * Console Library Management System (C11)
 * Supports adding, viewing, searching, issuing, returning, and deleting books
 * with simple file persistence in library_data.txt.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 200
#define MAX_TEXT 100
#define DATA_FILE "library_data.txt"

typedef struct {
    int id;
    char title[MAX_TEXT];
    char author[MAX_TEXT];
    int total_copies;
    int available_copies;
    char last_borrower[MAX_TEXT];
} Book;

static Book books[MAX_BOOKS];
static int book_count = 0;

static void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[len - 1] = '\0';
        len--;
    }
}

static int read_line(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    trim_newline(buffer);
    return 1;
}

static int read_int(const char *prompt, int *out_value) {
    char buf[64];
    char *endptr = NULL;
    long val;

    if (!read_line(prompt, buf, sizeof(buf))) {
        return 0;
    }
    if (buf[0] == '\0') {
        return -1;
    }
    val = strtol(buf, &endptr, 10);
    if (endptr == buf) {
        return -1;
    }
    while (*endptr != '\0' && isspace((unsigned char)*endptr)) {
        endptr++;
    }
    if (*endptr != '\0') {
        return -1;
    }
    *out_value = (int)val;
    return 1;
}

static int contains_ignore_case(const char *haystack, const char *needle) {
    size_t h_len = strlen(haystack);
    size_t n_len = strlen(needle);
    size_t i, j;

    if (n_len == 0) {
        return 1;
    }
    if (n_len > h_len) {
        return 0;
    }
    for (i = 0; i <= h_len - n_len; i++) {
        int match = 1;
        for (j = 0; j < n_len; j++) {
            if (tolower((unsigned char)haystack[i + j]) !=
                tolower((unsigned char)needle[j])) {
                match = 0;
                break;
            }
        }
        if (match) {
            return 1;
        }
    }
    return 0;
}

static int find_book_index_by_id(int id) {
    int i;
    for (i = 0; i < book_count; i++) {
        if (books[i].id == id) {
            return i;
        }
    }
    return -1;
}

static void save_books(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    int i;
    if (fp == NULL) {
        printf("Warning: Could not save records to %s.\n", DATA_FILE);
        return;
    }
    fprintf(fp, "%d\n", book_count);
    for (i = 0; i < book_count; i++) {
        fprintf(fp, "%d\n", books[i].id);
        fprintf(fp, "%s\n", books[i].title);
        fprintf(fp, "%s\n", books[i].author);
        fprintf(fp, "%d\n", books[i].total_copies);
        fprintf(fp, "%d\n", books[i].available_copies);
        fprintf(fp, "%s\n", books[i].last_borrower);
    }
    fclose(fp);
}

static void load_books(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    char buf[MAX_TEXT];
    int count = 0;
    int i;

    if (fp == NULL) {
        return;
    }
    if (fgets(buf, sizeof(buf), fp) == NULL) {
        fclose(fp);
        return;
    }
    count = atoi(buf);
    if (count < 0 || count > MAX_BOOKS) {
        fclose(fp);
        return;
    }

    book_count = 0;
    for (i = 0; i < count; i++) {
        Book b;
        memset(&b, 0, sizeof(b));

        if (fgets(buf, sizeof(buf), fp) == NULL) break;
        b.id = atoi(buf);

        if (fgets(b.title, sizeof(b.title), fp) == NULL) break;
        trim_newline(b.title);

        if (fgets(b.author, sizeof(b.author), fp) == NULL) break;
        trim_newline(b.author);

        if (fgets(buf, sizeof(buf), fp) == NULL) break;
        b.total_copies = atoi(buf);

        if (fgets(buf, sizeof(buf), fp) == NULL) break;
        b.available_copies = atoi(buf);

        if (fgets(b.last_borrower, sizeof(b.last_borrower), fp) == NULL) break;
        trim_newline(b.last_borrower);

        if (b.available_copies < 0) b.available_copies = 0;
        if (b.available_copies > b.total_copies) b.available_copies = b.total_copies;

        books[book_count++] = b;
    }
    fclose(fp);
}

static void add_book(void) {
    Book b;
    int status;

    if (book_count >= MAX_BOOKS) {
        printf("Library capacity reached (%d books max).\n", MAX_BOOKS);
        return;
    }

    memset(&b, 0, sizeof(b));
    status = read_int("Enter Book ID (positive number): ", &b.id);
    if (status != 1 || b.id <= 0) {
        printf("Invalid Book ID.\n");
        return;
    }
    if (find_book_index_by_id(b.id) != -1) {
        printf("A book with ID %d already exists.\n", b.id);
        return;
    }

    if (!read_line("Enter Book Title: ", b.title, sizeof(b.title)) || b.title[0] == '\0') {
        printf("Title cannot be empty.\n");
        return;
    }
    if (!read_line("Enter Author Name: ", b.author, sizeof(b.author)) || b.author[0] == '\0') {
        printf("Author cannot be empty.\n");
        return;
    }

    status = read_int("Enter Total Copies: ", &b.total_copies);
    if (status != 1 || b.total_copies <= 0) {
        printf("Total copies must be a positive number.\n");
        return;
    }

    b.available_copies = b.total_copies;
    strcpy(b.last_borrower, "-");
    books[book_count++] = b;
    save_books();
    printf("Book '%s' added successfully.\n", b.title);
}

static void print_table_header(void) {
    printf("\n---------------------------------------------------------------------------------\n");
    printf("%-6s %-28s %-20s %-9s %-14s\n", "ID", "Title", "Author", "Avail/Tot", "Last Borrower");
    printf("---------------------------------------------------------------------------------\n");
}

static void print_book_row(const Book *b) {
    printf("%-6d %-28.28s %-20.20s %3d / %-3d %-14.14s\n",
           b->id, b->title, b->author, b->available_copies, b->total_copies, b->last_borrower);
}

static void view_all_books(void) {
    int i;
    if (book_count == 0) {
        printf("\nNo books in the library yet.\n");
        return;
    }
    print_table_header();
    for (i = 0; i < book_count; i++) {
        print_book_row(&books[i]);
    }
    printf("---------------------------------------------------------------------------------\n");
    printf("Total unique titles: %d\n", book_count);
}

static void search_books(void) {
    char query[MAX_TEXT];
    int i;
    int found = 0;

    if (book_count == 0) {
        printf("\nLibrary is empty.\n");
        return;
    }
    if (!read_line("Enter title, author, or ID to search: ", query, sizeof(query)) || query[0] == '\0') {
        printf("Search query cannot be empty.\n");
        return;
    }

    for (i = 0; i < book_count; i++) {
        char id_str[16];
        sprintf(id_str, "%d", books[i].id);
        if (strcmp(id_str, query) == 0 ||
            contains_ignore_case(books[i].title, query) ||
            contains_ignore_case(books[i].author, query)) {
            if (!found) {
                print_table_header();
            }
            print_book_row(&books[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("No matching books found for '%s'.\n", query);
    } else {
        printf("---------------------------------------------------------------------------------\n");
        printf("Found %d matching book(s).\n", found);
    }
}

static void issue_book(void) {
    int id, idx;
    char student[MAX_TEXT];

    if (read_int("Enter Book ID to issue: ", &id) != 1) {
        printf("Invalid Book ID.\n");
        return;
    }
    idx = find_book_index_by_id(id);
    if (idx == -1) {
        printf("Book ID %d not found.\n", id);
        return;
    }
    if (books[idx].available_copies <= 0) {
        printf("No copies of '%s' are currently available.\n", books[idx].title);
        return;
    }
    if (!read_line("Enter Student Name: ", student, sizeof(student)) || student[0] == '\0') {
        printf("Student name cannot be empty.\n");
        return;
    }

    books[idx].available_copies--;
    strncpy(books[idx].last_borrower, student, sizeof(books[idx].last_borrower) - 1);
    books[idx].last_borrower[sizeof(books[idx].last_borrower) - 1] = '\0';
    save_books();
    printf("Issued '%s' to %s. Available copies left: %d\n",
           books[idx].title, student, books[idx].available_copies);
}

static void return_book(void) {
    int id, idx;

    if (read_int("Enter Book ID to return: ", &id) != 1) {
        printf("Invalid Book ID.\n");
        return;
    }
    idx = find_book_index_by_id(id);
    if (idx == -1) {
        printf("Book ID %d not found.\n", id);
        return;
    }
    if (books[idx].available_copies >= books[idx].total_copies) {
        printf("All copies of '%s' are already in the library.\n", books[idx].title);
        return;
    }

    books[idx].available_copies++;
    if (books[idx].available_copies == books[idx].total_copies) {
        strcpy(books[idx].last_borrower, "-");
    }
    save_books();
    printf("Returned '%s'. Available copies now: %d / %d\n",
           books[idx].title, books[idx].available_copies, books[idx].total_copies);
}

static void delete_book(void) {
    int id, idx, i;

    if (read_int("Enter Book ID to delete: ", &id) != 1) {
        printf("Invalid Book ID.\n");
        return;
    }
    idx = find_book_index_by_id(id);
    if (idx == -1) {
        printf("Book ID %d not found.\n", id);
        return;
    }

    printf("Deleted '%s' (ID %d).\n", books[idx].title, books[idx].id);
    for (i = idx; i < book_count - 1; i++) {
        books[i] = books[i + 1];
    }
    book_count--;
    save_books();
}

static void load_sample_books(void) {
    static const Book samples[] = {
        {101, "The C Programming Language", "Kernighan & Ritchie", 5, 5, "-"},
        {102, "Data Structures in C", "Reema Thareja", 4, 4, "-"},
        {103, "Discrete Mathematics", "Kenneth Rosen", 3, 3, "-"},
        {104, "Digital Logic Design", "Morris Mano", 4, 4, "-"}
    };
    int sample_count = (int)(sizeof(samples) / sizeof(samples[0]));
    int i, added = 0;

    for (i = 0; i < sample_count; i++) {
        if (book_count >= MAX_BOOKS) break;
        if (find_book_index_by_id(samples[i].id) == -1) {
            books[book_count++] = samples[i];
            added++;
        }
    }
    save_books();
    printf("Loaded %d sample book(s).\n", added);
}

int main(void) {
    int choice;
    load_books();

    for (;;) {
        printf("\n=== Library Management System ===\n");
        printf("1. Add new book\n");
        printf("2. View all books\n");
        printf("3. Search book\n");
        printf("4. Issue book\n");
        printf("5. Return book\n");
        printf("6. Delete book\n");
        printf("7. Load sample college books\n");
        printf("0. Exit\n");

        if (read_int("\nEnter choice: ", &choice) <= 0) {
            if (feof(stdin)) {
                break;
            }
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                add_book();
                break;
            case 2:
                view_all_books();
                break;
            case 3:
                search_books();
                break;
            case 4:
                issue_book();
                break;
            case 5:
                return_book();
                break;
            case 6:
                delete_book();
                break;
            case 7:
                load_sample_books();
                break;
            case 0:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Please choose an option from 0 to 7.\n");
                break;
        }
    }

    return 0;
}
