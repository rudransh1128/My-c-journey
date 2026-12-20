#include <stdio.h>

struct Student {
    int roll;
    char name[50];
    char dept[50];
    int marks[5];
    int total;
    float avg;
};

void accept(struct Student s[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nStudent %d (Roll, Name, Dept, 5 Marks):\n", i + 1);
        scanf("%d %[^\n] %[^\n]", &s[i].roll, s[i].name, s[i].dept);
        for (int j = 0; j < 5; j++) scanf("%d", &s[i].marks[j]);
        s[i].total = 0;
        s[i].avg = 0;
    }
}

void calc(struct Student s[], int n) {
    for (int i = 0; i < n; i++) {
        s[i].total = 0;
        for (int j = 0; j < 5; j++) s[i].total += s[i].marks[j];
        s[i].avg = s[i].total / 5.0;
    }
}

void display(struct Student s[], int n) {
    printf("\n%-6s %-15s %-10s %-20s %-6s %-6s\n", "Roll", "Name", "Dept", "Marks", "Total", "Avg");
    for (int i = 0; i < n; i++) {
        printf("%-6d %-15s %-10s %2d %2d %2d %2d %2d      %-6d %.2f\n",
               s[i].roll, s[i].name, s[i].dept,
               s[i].marks[0], s[i].marks[1], s[i].marks[2], s[i].marks[3], s[i].marks[4],
               s[i].total, s[i].avg);
    }
}

void highest(struct Student s[], int n) {
    int max = 0;
    for (int i = 1; i < n; i++)
        if (s[i].total > s[max].total) max = i;
    printf("\nHighest: Roll %d, %s (%s), Total: %d, Avg: %.2f\n",
           s[max].roll, s[max].name, s[max].dept, s[max].total, s[max].avg);
}

void search(struct Student s[], int n) {
    int r;
    printf("Enter Roll No: ");
    scanf("%d", &r);
    for (int i = 0; i < n; i++) {
        if (s[i].roll == r) {
            printf("Found: %s | Dept: %s | Total: %d | Avg: %.2f\n",
                   s[i].name, s[i].dept, s[i].total, s[i].avg);
            return;
        }
    }
    printf("Not found.\n");
}

void above75(struct Student s[], int n) {
    printf("\nStudents with Avg >= 75%%:\n");
    for (int i = 0; i < n; i++)
        if (s[i].avg >= 75.0)
            printf("Roll: %d | Name: %s\n", s[i].roll, s[i].name);
}

void sort(struct Student s[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (s[j].total < s[j + 1].total) {
                struct Student t = s[j];
                s[j] = s[j + 1];
                s[j + 1] = t;
            }
        }
    }
}

int main() {
    struct Student s[100];
    int n = 0, ch;

    while (1) {
        printf("\n1.Accept 2.Calc 3.Display 4.Highest 5.Search 6.Avg>=75 7.Sort 8.DisplaySorted 9.Exit\nChoice: ");
        scanf("%d", &ch);

        if (ch == 9) break;
        switch (ch) {
            case 1: printf("Enter n: "); scanf("%d", &n); accept(s, n); break;
            case 2: calc(s, n); printf("Calculated.\n"); break;
            case 3: display(s, n); break;
            case 4: highest(s, n); break;
            case 5: search(s, n); break;
            case 6: above75(s, n); break;
            case 7: sort(s, n); printf("Sorted.\n"); break;
            case 8: sort(s, n); display(s, n); break;
            default: printf("Invalid\n");
        }
    }
    return 0;
}