#include<stdio.h>
#include "reader.h"
#include "edit.h"

int main()
{

    int choice;
    char tag[10];
    char new_data[200];

    printf("\n=======MP3 TAG READER=======\n");
    printf("1. view\n");
    printf("2. edit\n");
    printf("3. help\n");
    printf("4. exit\n");

    printf("Enter your choice :");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
    
            view();
            break;
        case 2:
        {
            printf("Enter tag to edit: ");
            scanf("%s",tag);

            printf("Enter new data:");
            scanf(" %[^\n]",new_data);

            edit_tag("backup.mp3",tag,new_data);

            break;

        }
          
        case 3:
            help();
            break;
        case 4:
            printf("Exiting program ........\n");
            break;
        default:
            printf("Invalid choice\n");
    }
    return 0;
}