#include <stdio.h>
#include <string.h>
#include "view.h"

int check_file(char *filename)
{
    FILE *fp;
    char str[4];

    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("ERROR: File not found\n");
        return 1;
    }

    fread(str, 3, 1, fp);
    str[3] = '\0';

    if (strcmp(str, "ID3") != 0)
    {
        printf("ERROR: ID3 tag not found\n");
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

unsigned int get_size(unsigned char *size)
{
    unsigned int value;

    value = (size[0] << 24) |
            (size[1] << 16) |
            (size[2] << 8) |
            size[3];

    return value;
}

void read_data(FILE *fp, unsigned int size)
{
    char data[1000];
    int i;

    if (size >= sizeof(data))
        size = sizeof(data) - 1;

    fread(data, size, 1, fp);
    data[size] = '\0';

    for (i = 1; i < size; i++)
    {
        if (data[i] == '\0')
            break;

        printf("%c", data[i]);
    }

    printf("\n");
}

void view_mp3(char *filename)
{
    FILE *fp;
    unsigned char header[10];
    unsigned char frame[10];

    unsigned int tag_size;
    unsigned int frame_size;

    char frame_id[5];

    if (check_file(filename) != 0)
        return;

    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("ERROR: Cannot open file\n");
        return;
    }

    fread(header, 10, 1, fp);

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

    printf("\n-------------------------------\n");
    printf("MP3 TAG DETAILS\n");
    printf("-------------------------------\n");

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

        frame_size = get_size(&frame[4]);

        if (strcmp(frame_id, "TIT2") == 0)
        {
            printf("Title    : ");
            read_data(fp, frame_size);
        }
        else if (strcmp(frame_id, "TPE1") == 0)
        {
            printf("Artist   : ");
            read_data(fp, frame_size);
        }
        else if (strcmp(frame_id, "TALB") == 0)
        {
            printf("Album    : ");
            read_data(fp, frame_size);
        }
        else if (strcmp(frame_id, "TYER") == 0)
        {
            printf("Year     : ");
            read_data(fp, frame_size);
        }
        else if (strcmp(frame_id, "TCON") == 0)
        {
            printf("Content  : ");
            read_data(fp, frame_size);
        }
        else if (strcmp(frame_id, "TCOM") == 0)
        {
            printf("Composer : ");
            read_data(fp, frame_size);
        }
        else
        {
            fseek(fp, frame_size, SEEK_CUR);
        }
    }

    printf("-------------------------------\n");

    fclose(fp);
}