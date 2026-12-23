#include <stdio.h>
#include <string.h>
#include "edit.h"

unsigned int get_frame_size(unsigned char *size)
{
    unsigned int value;

    value = (size[0] << 24) |
            (size[1] << 16) |
            (size[2] << 8) |
            size[3];

    return value;
}

char *get_frame_id(char *option)
{
    if (strcmp(option, "-t") == 0)
        return "TIT2";

    if (strcmp(option, "-a") == 0)
        return "TPE1";

    if (strcmp(option, "-A") == 0)
        return "TALB";

    if (strcmp(option, "-y") == 0)
        return "TYER";

    if (strcmp(option, "-m") == 0)
        return "TCON";

    if (strcmp(option, "-c") == 0)
        return "TCOM";

    return NULL;
}

void edit_mp3(char *filename, char *option, char *new_data)
{
    FILE *fp;

    unsigned char header[10];
    unsigned char frame[10];

    unsigned int tag_size;
    unsigned int frame_size;

    char frame_id[5];
    char *required_frame;

    int new_size;
    int i;

    required_frame = get_frame_id(option);

    if (required_frame == NULL)
    {
        printf("ERROR: Invalid edit option\n");
        return;
    }

    fp = fopen(filename, "r+b");

    if (fp == NULL)
    {
        printf("ERROR: Cannot open file\n");
        return;
    }

    fread(header, 10, 1, fp);

    if (header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3')
    {
        printf("ERROR: ID3 tag not found\n");
        fclose(fp);
        return;
    }

    if (header[3] != 3)
    {
        printf("ERROR: Only ID3v2.3 is supported\n");
        fclose(fp);
        return;
    }

    tag_size = ((header[6] & 0x7F) << 21) |
               ((header[7] & 0x7F) << 14) |
               ((header[8] & 0x7F) << 7) |
               (header[9] & 0x7F);

    while (ftell(fp) < tag_size + 10)
    {
        if (fread(frame, 10, 1, fp) != 1)
            break;

        if (frame[0] == 0)
            break;

        frame_id[0] = frame[0];
        frame_id[1] = frame[1];
        frame_id[2] = frame[2];
        frame_id[3] = frame[3];
        frame_id[4] = '\0';

        frame_size = get_frame_size(&frame[4]);

        if (strcmp(frame_id, required_frame) == 0)
        {
            new_size = strlen(new_data) + 1;

            if (new_size > frame_size)
            {
                printf("ERROR: New data is too large\n");
                fclose(fp);
                return;
            }

            fputc(0, fp);

            fwrite(new_data, strlen(new_data), 1, fp);

            for (i = new_size; i < frame_size; i++)
            {
                fputc(0, fp);
            }

            printf("Tag updated successfully\n");

            fclose(fp);
            return;
        }

        fseek(fp, frame_size, SEEK_CUR);
    }

    printf("ERROR: Requested tag not found\n");

    fclose(fp);
}