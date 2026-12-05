#include<stdio.h>
#include<string.h>
#include "reader.h"

void numreverse(int *ptr)
{
    char *p = (char *)ptr;

    char temp;

    temp = p[0];
    p[0] = p[3];
    p[3] = temp;

    temp = p[1];
    p[1] = p[2];
    p[2] = temp;
}

void view()
{
   FILE *fp;
   char tag[4];

   fp = fopen("backup.mp3","rb");

   if(fp == NULL)
   {
    printf("unable to open mp3 file\n");
    return;
   }
   fread(tag, 1, 3, fp);
   tag[3]='\0';

   if(strcmp(tag, "ID3") == 0)
   {
    //printf("ID3 tag found\n");
    printf("\n========================================\n");
    printf("             MP3 DETAILS\n");
    printf("========================================\n");
    fseek(fp, 7, SEEK_CUR);
    for(int i = 0; i < 6; i++)
    {
    char frame_id[5];
    fread(frame_id, 1, 4, fp);
    frame_id[4] = '\0';
    //printf("Frame Id : %s\n",frame_id);

    int size;
    fread(&size, sizeof(int), 1, fp);
    numreverse(&size);
    //printf("Size: %d\n",size);
    fseek(fp, 2, SEEK_CUR);
    if(strcmp(frame_id, "COMM") == 0)
    {
    
    fseek(fp, 1, SEEK_CUR);

    
    fseek(fp, 3, SEEK_CUR);

    char comment[size - 3];

    fread(comment, 1, size - 4, fp);
    comment[size - 4] = '\0';

    printf("Comment : %s\n", comment);
    }

    else
    {

    fseek(fp, 1, SEEK_CUR);
    char content[size];
    fread(content, 1, size-1, fp);
    content[size - 1]= '\0';
    if(strcmp(frame_id, "TIT2") == 0)
    {
        printf("Title: %s\n", content);
    }
    else if(strcmp(frame_id, "TPE1") == 0)
    {
        printf("Artist: %s\n", content);
    }
    else if(strcmp(frame_id, "TALB") == 0)
    {
        printf("Album: %s\n", content);
    }
    else if(strcmp(frame_id, "TYER") == 0)
    {
        printf("Year: %s\n", content);
    }
    else if(strcmp(frame_id, "TCON") == 0)
    {
        printf("Genre: %s\n", content);
    }
   
   
    }
    

   }
   printf("========================================\n");
}
   else
   {
    printf("Error: ID3 tag not found\n");
   }

   fclose(fp);
}