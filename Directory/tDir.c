#include <stdio.h>
#include <string.h>

#define num 20
#define len 100
typedef struct
{
    char files[num][len];
    char user[len];
    int nums;
} File;

File f[num];

int main(void)
{
    // Init files
    for(int i = 0; i < num; i++) 
    {
        strcpy(f[i].user, "");
        f[i].nums = 0;
        for(int j = 0; j < num; j++)
            strcpy(f[i].files[j], "");
    }
    int choice;
    char tempUser[len];
    char tempFile[len];
    int n = 0;
    while(1)
    {
        printf("1. Create User\t2. Create new file\t3. Delete file\t4. View all files\t5. Exit\n");
        scanf("%d", &choice);
        if(choice == 1)
        {
            printf("Enter user name: ");
            getchar();
            fgets(tempUser, len, stdin);
            tempUser[strcspn(tempUser, "\n")] = 0;
            // Check for duplicate
            int dupe = 0;
            for(int i = 0; i < n; i++) 
            {
                if(strcmp(f[i].user, tempUser) == 0)
                {
                    dupe = 1;
                    break;
                }
            }
            if(dupe)
            {
                printf("User already exists...\n");
                continue;
            }
            // No dupe, create user
            strcpy(f[n].user, tempUser);
            n++;
            printf("user directory created successfully\n");
        }
        else if(choice == 2)
        {
            printf("Enter user name: ");
            getchar();
            fgets(tempUser, len, stdin);
            printf("Enter file name: ");
            fgets(tempFile, len, stdin);
            tempUser[strcspn(tempUser, "\n")] = 0;
            tempFile[strcspn(tempFile, "\n")] = 0;
            // Check for user match
            int match = 0;
            int target = -1;
            for(int i = 0; i < n; i++)
            {
                if(strcmp(f[i].user, tempUser) == 0)
                {
                    printf("User directory located...\n");
                    match = 1;
                    target = i;
                    break;
                }  
            }
            if(!match)
            {
                printf("User directory not found...\n");
                continue;
            }
            // Check for dupe file
            int dupe = 0;
            File *currFile = &f[target];
            for(int i = 0; i < currFile->nums; i++)
            {
                if(strcmp(currFile->files[i], tempFile) == 0)
                {
                    dupe = 1;
                    printf("File already exists...\n");
                    break;
                }
            }
            if(dupe) continue;
            strcpy(currFile->files[currFile->nums], tempFile);
            currFile->nums++;
            printf("File created successfully...\n");
        }
        else if (choice == 3)
        {
            printf("Enter user name: ");
            getchar();
            fgets(tempUser, len, stdin);
            printf("Enter file name: ");
            fgets(tempFile, len, stdin);
            tempUser[strcspn(tempUser, "\n")] = 0;
            tempFile[strcspn(tempFile, "\n")] = 0;
            int match = 0;
            int target = -1;
            for(int i = 0; i < n; i++)
            {
                if(strcmp(f[i].user, tempUser) == 0)
                {
                    printf("User directory located...\n");
                    match = 1;
                    target = i;
                    break;
                }  
            }
            if(!match)
            {
                printf("User directory not found...\n");
                continue;
            }

            // Search for file
            int fMatch = 0;
            int fTarget = -1;
            File *currFile = &f[target]; 
            for(int i = 0; i < currFile->nums; i++)
            {
                if(strcmp(currFile->files[i], tempFile) == 0)
                {
                    fMatch = 1;
                    fTarget = i;
                    printf("File deleted successfully\n");
                    strcpy(currFile->files[i], "\0");
                    break;
                }
            }
            if(!fMatch) printf("File not found...\n");

        }
        else if(choice == 4)
        {
            for(int i = 0; i < n; i++)
            {
                printf("%s\n", f[i].user);
                File *currFile = &f[i];
                for(int j = 0; j < currFile->nums; j++)
                {
                    char path[len] = "/";
                    strcat(path, currFile->user);
                    strcat(path, "/");
                    strcat(path, currFile->files[j]);
                    if(strcmp(currFile->files[j], "\0") != 0) printf("\t%s\t%s\n", currFile->files[j], path);
                }
           }
        }
        else return 0;
    }
}