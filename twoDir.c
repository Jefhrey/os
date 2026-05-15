#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 64
#define MAX_FILES 32
#define MAX_USERS 16

typedef struct {
    char name[MAX_NAME];
} File;

typedef struct {
    char name[MAX_NAME];
    File files[MAX_FILES];
    int file_count;
} UserDir;

typedef struct {
    UserDir users[MAX_USERS];
    int user_count;
} Root;

Root root;

UserDir *find_user(const char *name) {
    for (int i = 0; i < root.user_count; i++)
        if (strcmp(root.users[i].name, name) == 0)
            return &root.users[i];
    return NULL;
}

void create_dir(const char *user) {
    if (find_user(user)) { puts("User directory already exists."); return; }
    if (root.user_count >= MAX_USERS) { puts("Max user directories reached."); return; }
    strncpy(root.users[root.user_count++].name, user, MAX_NAME - 1);
    printf("Created user directory: /%s\n", user);
}

void create_file(const char *user, const char *filename) {
    UserDir *u = find_user(user);
    if (!u) { puts("User directory not found. Create it first."); return; }
    if (u->file_count >= MAX_FILES) { puts("Directory full."); return; }
    for (int i = 0; i < u->file_count; i++)
        if (strcmp(u->files[i].name, filename) == 0) { puts("File already exists."); return; }
    strncpy(u->files[u->file_count++].name, filename, MAX_NAME - 1);
    printf("Created file: /%s/%s\n", user, filename);
}

void view_all() {
    printf("\nroot/\n");
    if (root.user_count == 0) { puts("  (empty)"); return; }
    for (int i = 0; i < root.user_count; i++) {
        UserDir *u = &root.users[i];
        printf("  %s/\n", u->name);
        if (u->file_count == 0) { printf("    (empty)\n"); continue; }
        for (int j = 0; j < u->file_count; j++)
            printf("    %s\n", u->files[j].name);
    }
    puts("");
}

void get_path(const char *filename) {
    for (int i = 0; i < root.user_count; i++) {
        UserDir *u = &root.users[i];
        for (int j = 0; j < u->file_count; j++)
            if (strcmp(u->files[j].name, filename) == 0) {
                printf("Path: /root/%s/%s\n", u->name, filename);
                return;
            }
    }
    puts("File not found.");
}


void read_input(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

int main() {
    int choice;
    char a[MAX_NAME], b[MAX_NAME];

    puts("=== Two-Level Directory System ===");
    do {
        puts("\n1) Create user directory");
        puts("2) Create file");
        puts("3) View all");
        puts("4) Get file path");
        puts("0) Exit");
        printf("Choice: "); scanf("%d", &choice); getchar();

        switch (choice) {
            case 1:
                read_input("User directory name: ", a, MAX_NAME);
                create_dir(a);
                break;
            case 2:
                read_input("User directory: ", a, MAX_NAME);
                read_input("File name:       ", b, MAX_NAME);
                create_file(a, b);
                break;
            case 3:
                view_all();
                break;
            case 4:
                read_input("File name: ", a, MAX_NAME);
                get_path(a);
                break;
            case 0:
                puts("Bye!");
                break
            default:
                puts("Invalid choice.");
        }
    } while (choice != 0);

    return 0;
}