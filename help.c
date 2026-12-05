#include <stdio.h>
#include "reader.h"

void help()
{
    printf("\n------------ HELP ------------\n");

    printf("1. view -> to view MP3 file contents\n");
    printf("2. edit -> to edit MP3 file contents\n");
    printf("   TALB -> to edit album name\n");
    printf("   TIT2 -> to edit song title\n");
    printf("   TPE1 -> to edit artist name\n");
    printf("   TYER -> to edit year\n");
    printf("   TCON -> to edit genre\n");
    printf("3. help -> to display help\n");
    printf("4. exit -> to exit the program\n");
}