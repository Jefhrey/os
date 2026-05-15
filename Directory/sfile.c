#include <stdio.h>
#include <string.h>

#define num 20
#define len 100

char files[num][len];

int main(void)
{
    // Init all files to empty
    for(int i = 0; i < num; i++) strcpy(files[i], "\0");
    int choice;
    char temp[len];
    int n = 0;
    while(1)
    {
        printf("1. Create new file\t2. Delete file\t3. View all files\t4. Exit\n");
        scanf("%d", &choice);
        if(choice == 1)
        {
            int flop = 0;
            printf("Enter file name: ");
            getchar();
            fgets(temp, len, stdin);
            for(int i = 0; i < num; i++)
            {
                if(strcmp(temp, files[i]) == 0)
                {
                    printf("File already exists. Please select different name\n");
                    flop = 1;
                    break;
                }
            }
            if(flop) continue;
            strcpy(files[n], temp);
            n++;
            printf("File %s created successfully.\n", temp);
        }
        else if(choice == 2)
        {
            printf("Enter file name: ");
            getchar();
            fgets(temp, len, stdin);
            int success = 0;
            for(int i = 0; i < num; i++)
            {
                if(strcmp(temp, files[i]) == 0)
                {
                    strcpy(files[i], "\0");
                    printf("file %s deleted successfully.\n", temp);
                    success = 1;    
                    break;
                }
            }
            if(success) continue;
            printf("File not found...\n");
            continue;
        }
        else if(choice == 3)
        {
            for(int i = 0; i < num; i++)
            {
                if(strcmp(files[i], "\0") != 0) printf("%s\n", files[i]);
            }
        }
        else return 0;
    }
}

