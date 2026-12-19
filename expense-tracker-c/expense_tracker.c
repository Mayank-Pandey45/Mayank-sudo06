/*
 * Expense Tracker - C File Handling Project
 * Stores expenses persistently in expenses.dat (CSV format).
 * Build: gcc expense_tracker.c -o expense_tracker
 * Run:   ./expense_tracker
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATA_FILE "expenses.dat"
#define TEMP_FILE "expenses.tmp"
#define MAX_LINE 512
#define MAX_TEXT 80

typedef struct {
    int id;
    char date[11];
    char category[MAX_TEXT];
    char note[MAX_TEXT];
    double amount;
} Expense;

static void read_line(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) { out[0] = '\0'; return; }
    out[strcspn(out, "\r\n")] = '\0';
}
static int read_int(const char *prompt) {
    char buf[64], *end; long value;
    for (;;) {
        read_line(prompt, buf, sizeof buf);
        value = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && value >= 0 && value <= 2147483647L) return (int)value;
        puts("Please enter a valid whole number.");
    }
}
static double read_amount(void) {
    char buf[64], *end; double value;
    for (;;) {
        read_line("Amount (INR): ", buf, sizeof buf);
        value = strtod(buf, &end);
        if (end != buf && *end == '\0' && value > 0.0) return value;
        puts("Enter a valid amount greater than zero.");
    }
}
static int valid_date(const char *s) {
    int y, m, d;
    if (strlen(s) != 10 || s[4] != '-' || s[7] != '-') return 0;
    if (sscanf(s, "%4d-%2d-%2d", &y, &m, &d) != 3) return 0;
    return y >= 2000 && y <= 2100 && m >= 1 && m <= 12 && d >= 1 && d <= 31;
}
static void today(char *out) {
    time_t now = time(NULL); struct tm *t = localtime(&now);
    strftime(out, 11, "%Y-%m-%d", t);
}
static int next_id(void) {
    FILE *f = fopen(DATA_FILE, "r"); char line[MAX_LINE]; int id, max = 0;
    if (!f) return 1;
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "%d,", &id) == 1 && id > max) max = id;
    fclose(f); return max + 1;
}
static void add_expense(void) {
    Expense e; FILE *f; char date[32];
    e.id = next_id();
    today(date);
    printf("\n--- Add Expense ---\n");
    printf("Date (YYYY-MM-DD) [today %s]: ", date);
    if (!fgets(e.date, sizeof e.date, stdin)) return;
    e.date[strcspn(e.date, "\r\n")] = '\0';
    if (!e.date[0]) strcpy(e.date, date);
    if (!valid_date(e.date)) { puts("Invalid date format/date."); return; }
    read_line("Category (e.g. Food, Travel): ", e.category, sizeof e.category);
    read_line("Note: ", e.note, sizeof e.note);
    if (!e.category[0]) { puts("Category cannot be empty."); return; }
    if (strchr(e.category, ',') || strchr(e.note, ',')) { puts("Commas are not allowed in category/note."); return; }
    e.amount = read_amount();
    f = fopen(DATA_FILE, "a");
    if (!f) { perror("Could not open data file"); return; }
    fprintf(f, "%d,%s,%s,%s,%.2f\n", e.id, e.date, e.category, e.note, e.amount);
    fclose(f);
    printf("Expense saved successfully. ID: %d\n", e.id);
}
static int parse_expense(const char *line, Expense *e) {
    return sscanf(line, "%d,%10[^,],%79[^,],%79[^,],%lf",
                  &e->id, e->date, e->category, e->note, &e->amount) == 5;
}
static void print_header(void) {
    printf("\n%-5s %-12s %-18s %-22s %12s\n", "ID", "DATE", "CATEGORY", "NOTE", "AMOUNT");
    puts("--------------------------------------------------------------------------");
}
static void list_expenses(void) {
    FILE *f = fopen(DATA_FILE, "r"); char line[MAX_LINE]; Expense e; int found = 0;
    if (!f) { puts("\nNo expenses yet. Add your first expense."); return; }
    print_header();
    while (fgets(line, sizeof line, f)) if (parse_expense(line, &e)) {
        printf("%-5d %-12s %-18.18s %-22.22s %12.2f\n", e.id, e.date, e.category, e.note, e.amount);
        found++;
    }
    fclose(f);
    if (!found) puts("No valid records found.");
    printf("\nRecords: %d\n", found);
}
static void total_expenses(void) {
    FILE *f = fopen(DATA_FILE, "r"); char line[MAX_LINE]; Expense e; double total = 0; int count = 0;
    if (!f) { puts("\nTotal expenses: INR 0.00"); return; }
    while (fgets(line, sizeof line, f)) if (parse_expense(line, &e)) { total += e.amount; count++; }
    fclose(f);
    printf("\nTotal spent: INR %.2f across %d transaction(s).\n", total, count);
}
static void search_category(void) {
    char key[MAX_TEXT], line[MAX_LINE]; FILE *f; Expense e; int found = 0;
    read_line("Category to search: ", key, sizeof key);
    f = fopen(DATA_FILE, "r");
    if (!f) { puts("No expense data found."); return; }
    print_header();
    while (fgets(line, sizeof line, f)) if (parse_expense(line, &e) && strstr(e.category, key)) {
        printf("%-5d %-12s %-18.18s %-22.22s %12.2f\n", e.id, e.date, e.category, e.note, e.amount);
        found++;
    }
    fclose(f); if (!found) puts("No matching expenses.");
}
static void delete_expense(void) {
    int target = read_int("Enter expense ID to delete: ");
    FILE *in = fopen(DATA_FILE, "r"), *out; char line[MAX_LINE]; Expense e; int removed = 0;
    if (!in) { puts("No expense data found."); return; }
    out = fopen(TEMP_FILE, "w");
    if (!out) { fclose(in); perror("Could not create temporary file"); return; }
    while (fgets(line, sizeof line, in)) {
        if (parse_expense(line, &e) && e.id == target) removed = 1;
        else fputs(line, out);
    }
    fclose(in); fclose(out);
    if (removed) {
        if (remove(DATA_FILE) != 0 || rename(TEMP_FILE, DATA_FILE) != 0)
            puts("Could not replace data file. Check file permissions.");
        else puts("Expense deleted successfully.");
    } else { remove(TEMP_FILE); puts("Expense ID not found."); }
}
static void monthly_summary(void) {
    char month[8], line[MAX_LINE]; FILE *f; Expense e; double total = 0; int count = 0;
    read_line("Enter month (YYYY-MM): ", month, sizeof month);
    if (strlen(month) != 7 || month[4] != '-') { puts("Use YYYY-MM format."); return; }
    f = fopen(DATA_FILE, "r");
    if (!f) { puts("No expense data found."); return; }
    while (fgets(line, sizeof line, f))
        if (parse_expense(line, &e) && strncmp(e.date, month, 7) == 0) { total += e.amount; count++; }
    fclose(f);
    printf("\nSummary for %s\nTransactions: %d\nTotal: INR %.2f\n", month, count, total);
}
int main(void) {
    int choice;
    puts("==================================");
    puts("       EXPENSE TRACKER (C)         ");
    puts("==================================");
    do {
        puts("\n1. Add expense\n2. View all expenses\n3. Search by category");
        puts("4. Total expenses\n5. Monthly summary\n6. Delete expense\n0. Exit");
        choice = read_int("Choose an option: ");
        switch (choice) {
            case 1: add_expense(); break;
            case 2: list_expenses(); break;
            case 3: search_category(); break;
            case 4: total_expenses(); break;
            case 5: monthly_summary(); break;
            case 6: delete_expense(); break;
            case 0: puts("Goodbye! Your records remain saved in expenses.dat."); break;
            default: puts("Choose an option from 0 to 6.");
        }
    } while (choice != 0);
    return 0;
}
