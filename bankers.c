/* Banker's Algorithm - Deadlock Avoidance
 * Compile: gcc bankers.c -o bankers
 * Run:     ./bankers
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

#define MAXP 10
#define MAXR 10

int n, m;                          /* processes, resource types */
int alloc[MAXP][MAXR], max[MAXP][MAXR], need[MAXP][MAXR];
int avail[MAXR];

/* Read one whole-number token; rejects things like "12abc" or "3.5" */
static bool read_int(int *x) {
    char buf[64], *end;
    if (scanf("%63s", buf) != 1) return false;
    errno = 0;
    long v = strtol(buf, &end, 10);
    if (end == buf || *end != '\0' || errno == ERANGE || v < INT_MIN || v > INT_MAX) return false;
    *x = (int)v;
    return true;
}

/* Read y/n: returns 1 = yes, 0 = no, -1 = end of input, -2 = invalid */
static int read_yn(void) {
    char buf[64];
    if (scanf("%63s", buf) != 1) return -1;
    if (buf[1] == '\0' && (buf[0] == 'y' || buf[0] == 'Y')) return 1;
    if (buf[1] == '\0' && (buf[0] == 'n' || buf[0] == 'N')) return 0;
    return -2;
}

void compute_need(void) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max[i][j] - alloc[i][j];
}

void print_state(void) {
    printf("\nProc | Allocation | Max       | Need\n");
    for (int i = 0; i < n; i++) {
        printf("P%-3d |", i);
        for (int j = 0; j < m; j++) printf(" %2d", alloc[i][j]);
        printf("   |");
        for (int j = 0; j < m; j++) printf(" %2d", max[i][j]);
        printf("   |");
        for (int j = 0; j < m; j++) printf(" %2d", need[i][j]);
        printf("\n");
    }
    printf("Available:");
    for (int j = 0; j < m; j++) printf(" %d", avail[j]);
    printf("\n");
}

/* Safety algorithm: returns true and fills seq[] if a safe sequence exists */
bool is_safe(int seq[]) {
    int work[MAXR];
    bool finish[MAXP] = {false};
    for (int j = 0; j < m; j++) work[j] = avail[j];

    int count = 0;
    while (count < n) {
        bool found = false;
        for (int i = 0; i < n; i++) {
            if (finish[i]) continue;
            bool ok = true;
            for (int j = 0; j < m; j++)
                if (need[i][j] > work[j]) { ok = false; break; }
            if (ok) {                       /* P_i can run to completion */
                for (int j = 0; j < m; j++) work[j] += alloc[i][j];
                seq[count++] = i;
                finish[i] = true;
                found = true;
            }
        }
        if (!found) return false;           /* nobody can proceed: unsafe */
    }
    return true;
}

void print_seq(int seq[]) {
    printf("Safe sequence: ");
    for (int i = 0; i < n; i++) printf("P%d%s", seq[i], i < n - 1 ? " -> " : "\n");
}

/* Resource-request algorithm */
void request_resources(int p, int req[]) {
    for (int j = 0; j < m; j++)
        if (req[j] < 0) {
            printf("Error: Negative resource request is invalid.\n");
            return;
        }
    for (int j = 0; j < m; j++)
        if (req[j] > need[p][j]) {
            printf("Error: P%d asked for more than its declared maximum.\n", p);
            return;
        }
    for (int j = 0; j < m; j++)
        if (req[j] > avail[j]) {
            printf("P%d must wait: resources not available.\n", p);
            return;
        }

    /* Pretend to allocate */
    for (int j = 0; j < m; j++) {
        avail[j] -= req[j]; alloc[p][j] += req[j]; need[p][j] -= req[j];
    }

    int seq[MAXP];
    if (is_safe(seq)) {
        printf("Request GRANTED. State stays safe.\n");
        print_seq(seq);
    } else {                                /* Roll back */
        for (int j = 0; j < m; j++) {
            avail[j] += req[j]; alloc[p][j] -= req[j]; need[p][j] += req[j];
        }
        printf("Request DENIED. Granting it would lead to an unsafe state.\n");
    }
}

static void bad(void) { printf("Invalid input. Please enter whole numbers only.\n"); }

int main(void) {
    char lab[40] = "";                 /* e.g. "A B C" */
    printf("==============================================\n");
    printf("   BANKER'S ALGORITHM - DEADLOCK AVOIDANCE\n");
    printf("==============================================\n");
    printf("You will enter 3 things:\n");
    printf("  ALLOCATION : units of each resource a process HOLDS right now\n");
    printf("  MAX        : the most units a process may EVER need\n");
    printf("  AVAILABLE  : units of each resource that are FREE right now\n");
    printf("(NEED = MAX - ALLOCATION is calculated for you.)\n\n");

    int choice;
    printf("1 = load the built-in sample (5 processes, 3 resources)\n");
    printf("2 = enter my own data\nYour choice (1 or 2): ");
    if (!read_int(&choice) || (choice != 1 && choice != 2)) { printf("Please choose 1 or 2.\n"); return 1; }

    if (choice == 1) {
        int a[5][3] = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
        int x[5][3] = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};
        int v[3] = {3,3,2};
        n = 5; m = 3;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) { alloc[i][j] = a[i][j]; max[i][j] = x[i][j]; }
        for (int j = 0; j < m; j++) avail[j] = v[j];
        printf("\nSample data loaded.\n");
    } else {
        printf("\nStep 1: How many processes? (1-%d): ", MAXP);
        if (!read_int(&n)) { bad(); return 1; }
        printf("Step 2: How many resource types? (1-%d, e.g. 3 means A, B, C): ", MAXR);
        if (!read_int(&m)) { bad(); return 1; }
        if (n <= 0 || n > MAXP || m <= 0 || m > MAXR) {
            printf("Invalid number of processes or resources (max %d and %d).\n", MAXP, MAXR);
            return 1;
        }
        for (int j = 0, k = 0; j < m; j++) k += sprintf(lab + k, j ? " %c" : "%c", 'A' + j);

        printf("\nStep 3: ALLOCATION - how many units of each resource (%s) does each process HOLD now?\n", lab);
        printf("        Type %d numbers separated by spaces, then press Enter.\n", m);
        for (int i = 0; i < n; i++) {
            printf("  P%d currently holds (%s): ", i, lab);
            for (int j = 0; j < m; j++) if (!read_int(&alloc[i][j])) { bad(); return 1; }
        }
        printf("\nStep 4: MAX - the MAXIMUM units of (%s) each process may ever need.\n", lab);
        printf("        (Each value must be >= what it already holds.)\n");
        for (int i = 0; i < n; i++) {
            printf("  P%d maximum need (%s): ", i, lab);
            for (int j = 0; j < m; j++) if (!read_int(&max[i][j])) { bad(); return 1; }
        }
        printf("\nStep 5: AVAILABLE - how many units of (%s) are FREE in the system now?\n", lab);
        printf("  Available (%s): ", lab);
        for (int j = 0; j < m; j++) if (!read_int(&avail[j])) { bad(); return 1; }
    }

    for (int j = 0, k = 0; j < m; j++) k += sprintf(lab + k, j ? " %c" : "%c", 'A' + j);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (alloc[i][j] < 0 || max[i][j] < 0 || max[i][j] < alloc[i][j]) {
                printf("Invalid data: P%d has Allocation > Max (or a negative value).\n", i);
                return 1;
            }
    for (int j = 0; j < m; j++)
        if (avail[j] < 0) { printf("Invalid Available vector (values must be >= 0).\n"); return 1; }

    compute_need();
    printf("\nResources: %s\n", lab);
    print_state();

    int seq[MAXP];
    bool initial_safe = is_safe(seq);
    if (initial_safe) { printf("\nSystem is in a SAFE state.\n"); print_seq(seq); }
    else              { printf("\nSystem is UNSAFE (deadlock possible).\n"); }

    if (!initial_safe) {
        printf("Cannot process requests: the initial state is unsafe.\n");
        return 0;
    }

    while (1) {
        printf("\nDo you want to make a resource request? (y/n): ");
        int ans = read_yn();
        if (ans == -1 || ans == 0) break;
        if (ans == -2) { printf("Please enter y or n.\n"); continue; }

        int p, req[MAXR];
        printf("  Which process is requesting? (0 to %d): ", n - 1);
        if (!read_int(&p)) { bad(); return 1; }
        printf("  How many units of (%s) does it request? ", lab);
        for (int j = 0; j < m; j++) if (!read_int(&req[j])) { bad(); return 1; }
        if (p < 0 || p >= n) printf("Invalid process number.\n");
        else { request_resources(p, req); print_state(); }
    }
    return 0;
}