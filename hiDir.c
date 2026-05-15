#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 64
#define MAX_CHILDREN 32


typedef struct Node {
    char name[MAX_NAME];
    int is_dir;
    struct Node *children[MAX_CHILDREN];
    int child_count;
} Node;

Node *root;


Node *make_node(const char *name, int is_dir) {
    Node *n = calloc(1, sizeof(Node));
    strncpy(n->name, name, MAX_NAME - 1);
    n->is_dir = is_dir;
    return n;
}

Node *find_child(Node *parent, const char *name) {
    for (int i = 0; i < parent->child_count; i++)
        if (strcmp(parent->children[i]->name, name) == 0)
            return parent->children[i];
    return NULL;
}

int add_child(Node *parent, Node *child) {
    if (parent->child_count >= MAX_CHILDREN) { puts("Directory full."); return 0; }
    parent->children[parent->child_count++] = child;
    return 1;
}


Node *navigate(const char *path, int create) {
    char buf[512];
    strncpy(buf, path, sizeof(buf) - 1);
    Node *cur = root;
    char *tok = strtok(buf, "/");
    while (tok) {
        Node *next = find_child(cur, tok);
        if (!next) {
            if (!create) return NULL;
            next = make_node(tok, 1);
            if (!add_child(cur, next)) return NULL;
        }
        cur = next;
        tok = strtok(NULL, "/");
    }
    return cur;
}

/* ── Operations ── */
void create_dir(const char *path) {
    if (navigate(path, 1))
        printf("Directory ready: /root/%s\n", path);
}

void create_subdir(const char *parent_path, const char *subdir_name) {
    Node *parent = navigate(parent_path, 0);
    if (!parent)         { puts("Parent directory not found."); return; }
    if (!parent->is_dir) { puts("Target is not a directory."); return; }
    if (find_child(parent, subdir_name)) { puts("Subdirectory already exists."); return; }
    add_child(parent, make_node(subdir_name, 1));
    printf("Created subdirectory: /root/%s/%s\n", parent_path, subdir_name);
}

void create_file(const char *dir_path, const char *filename) {
    Node *dir = navigate(dir_path, 0);
    if (!dir)         { puts("Directory not found."); return; }
    if (!dir->is_dir) { puts("Target is not a directory."); return; }
    if (find_child(dir, filename)) { puts("File already exists."); return; }
    add_child(dir, make_node(filename, 0));
    printf("Created file: /root/%s/%s\n", dir_path, filename);
}

void view_all_recursive(Node *n, int depth) {
    for (int i = 0; i < depth * 2; i++) putchar(' ');
    printf("%s%s\n", n->name, n->is_dir ? "/" : "");
    for (int i = 0; i < n->child_count; i++)
        view_all_recursive(n->children[i], depth + 1);
}

void view_all() {
    puts("");
    view_all_recursive(root, 0);
    puts("");
}

int find_path(Node *n, const char *target, char *path_so_far) {
    char current[512];
    snprintf(current, sizeof(current), "%s/%s", path_so_far, n->name);
    if (!n->is_dir && strcmp(n->name, target) == 0) {
        printf("Path: %s\n", current);
        return 1;
    }
    for (int i = 0; i < n->child_count; i++)
        if (find_path(n->children[i], target, current)) return 1;
    return 0;
}

void get_path(const char *filename) {
    char buf[512] = "";
    if (!find_path(root, filename, buf))
        puts("File not found.");
}

/* ── Menu ── */
void read_input(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

int main() {
    root = make_node("root", 1);
    int choice;
    char a[512], b[MAX_NAME];

    puts("=== Hierarchical Directory System ===");
    puts("(Enter paths from root using '/', e.g. docs/work/2026)");

    do {
        puts("\n1) Create directory");
        puts("2) Create subdirectory");
        puts("3) Create file");
        puts("4) View all");
        puts("5) Get file path");
        puts("0) Exit");
        printf("Choice: "); scanf("%d", &choice); getchar();

        switch (choice) {
            case 1:
                read_input("Directory path (e.g. docs/work): ", a, 512);
                create_dir(a);
                break;
            case 2:
                read_input("Parent directory path: ", a, 512);
                read_input("Subdirectory name:     ", b, MAX_NAME);
                create_subdir(a, b);
                break;
            case 3:
                read_input("Directory path: ", a, 512);
                read_input("File name:      ", b, MAX_NAME);
                create_file(a, b);
                break;
            case 4:
                view_all();
                break;
            case 5:
                read_input("File name: ", a, MAX_NAME);
                get_path(a);
                break;
            case 0:
                puts("Bye!");
                break;
            default:
                puts("Invalid choice.");
        }
    } while (choice != 0);

    return 0;
}