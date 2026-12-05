#include<stdio.h>
#include <stdlib.h>
#include<string.h>

#include "edit.h"
unsigned int get_tag_size(unsigned char *buffer)
{
    return ((buffer[0] & 0x7F) << 21) |
           ((buffer[1] & 0x7F) << 14) |
           ((buffer[2] & 0x7F) << 7)  |
           (buffer[3] & 0x7F);
}

void write_synchsafe(unsigned char *buffer, unsigned int value)
{
    buffer[0] = (value >> 21) & 0x7F;
    buffer[1] = (value >> 14) & 0x7F;
    buffer[2] = (value >> 7) & 0x7F;
    buffer[3] = value & 0x7F;
}

void big_endian(unsigned char *buffer,unsigned int value)
{
    buffer[0] = (value >> 24) & 0xFF;
    buffer[1] = (value >> 16) & 0xFF;
    buffer[2] = (value >> 8) & 0xFF;
    buffer[3] = value & 0xFF;
}

int edit_tag(const char *filename,const char *tag,const char *new_data)
{
    FILE *src=fopen(filename,"rb");

    if(src == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return 0;
    }

    FILE *dest = fopen("temp.mp3","wb");

    if(dest == NULL)
    {
        printf("ERROR: Unable to create temporary file\n");
        fclose(src);
        return 0;
    }

    unsigned char header[10];

    if(fread(header, 1, 10, src) != 10)
    {
        printf("ERROR: Unable to read ID# header\n");

        fclose(src);
        fclose(dest);
        return 0;
    }

    if(
        header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3'  )
        {

            printf("ERROR :Not an mp3 file");
            fclose(src);
            fclose(dest);
            return 0;
        }

    fwrite(header, 1, 10, dest);

    unsigned int tag_size;

    tag_size=get_tag_size((&header[6]));

    unsigned int new_tag_size;
    new_tag_size = tag_size;

    //printf("Tag size = %u\n",tag_size);
  
    unsigned char frame_header[10];
    unsigned int bytes_read=0;
    int found=0;
   

    while(bytes_read < tag_size)
    {
        if(fread(frame_header, 1, 10, src) != 10)
        {
            printf("ERROR: Unable to read header\n");

            fclose(src);
            fclose(dest);
            return 0;
        }
        bytes_read += 10;

        if(frame_header[0] == 0)
        {
            break;
        }
        char frame_id[5];
        memcpy(frame_id, frame_header, 4);
        frame_id[4] = '\0';
        //printf("frame_id: %s\n",frame_id);
        unsigned int frame_size;

        frame_size = ((unsigned int)frame_header[4] << 24) |
                     ((unsigned int)frame_header[5] << 16) |
                     ((unsigned int)frame_header[6] << 8)  |
                     (unsigned int)frame_header[7];

       // printf("Frame ID: %s\n", frame_id);
       // printf("Frame Size: %u\n", frame_size);
        unsigned char *frame_content;

    frame_content = malloc(frame_size);

    if (frame_content == NULL && frame_size != 0)
    {
        printf("ERROR: Memory allocation failed\n");

        fclose(src);
        fclose(dest);

        return 0;
    }

    if (frame_size > 0)
    {
        if (fread(frame_content, 1, frame_size, src) != frame_size)
        {
            printf("ERROR: Unable to read frame content\n");

            free(frame_content);

            fclose(src);
            fclose(dest);

            return 0;
        }
    }

    bytes_read += frame_size;


     if (strcmp(frame_id, tag) == 0)
    {
        printf("Tag found: %s\n", frame_id);
        found=1;

        unsigned int new_frame_size;
        unsigned char *new_content;
        new_frame_size=1+strlen(new_data);
        new_content = malloc(new_frame_size);

        if(new_content ==NULL)
        {
            printf("ERROR: Memory allocation failed\n");
            free(frame_content);
            fclose(src);
            fclose(dest);
            return 0;
        }
        new_content[0]=0x00;

        memcpy(&new_content[1],new_data, strlen(new_data));

        new_tag_size = new_tag_size - frame_size + new_frame_size;

        fwrite(frame_id, 1,4,dest);

        unsigned char size_buffer[4];
        big_endian(size_buffer, new_frame_size);
        fwrite(size_buffer, 1, 4, dest);

        fwrite(&frame_header[8], 1, 2,dest);

        fwrite(new_content, 1, new_frame_size, dest);
        free(new_content);
    }
    else
    {
       // printf("Not matching: %s\n", frame_id);

        fwrite(frame_header, 1, 10, dest);

        if(frame_size > 0)
        {
            fwrite(frame_content, 1, frame_size,dest);
        }
    }



    free(frame_content);
    }

    int ch;
    while((ch = fgetc(src)) != EOF)
    
    {
        fputc(ch, dest);
    }

    write_synchsafe(&header[6], new_tag_size);

    fseek(dest, 0 ,SEEK_SET);

    fwrite(header, 1, 10,dest);
    fclose(src);
    fclose(dest);

    if(found == 0)
    {
        printf("ERROR : Tag %s not found\n",tag);
        remove("temp.mp3");
        return 0;
    }

    if(remove(filename) != 0)
    {
        printf("ERROR: Unable to remove original file\n");
        remove("temp.mp3");
        return 0;
    }

    if(rename("temp.mp3",filename) != 0)
    {
        printf("ERROR: Unable to rename temporary file\n");
        return 0;
    }

    printf("SUCCESS: %s updated successfully\n",tag);
    return 1;
}

    


    
