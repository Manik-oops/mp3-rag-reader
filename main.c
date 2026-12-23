#include <stdio.h>
#include <string.h>
#include "view.h"
#include "edit.h"

void print_help()
{
    printf("\nMP3 TAG READER AND EDITOR\n\n");

    printf("1. View MP3 file\n");
    printf("./a.out -v sample.mp3\n\n");

    printf("2. Edit Title\n");
    printf("./a.out -e -t new_title sample.mp3\n\n");

    printf("3. Edit Artist\n");
    printf("./a.out -e -a new_artist sample.mp3\n\n");

    printf("4. Edit Album\n");
    printf("./a.out -e -A new_album sample.mp3\n\n");

    printf("5. Edit Year\n");
    printf("./a.out -e -y new_year sample.mp3\n\n");

    printf("6. Edit Content\n");
    printf("./a.out -e -m new_content sample.mp3\n\n");

    printf("7. Edit Composer\n");
    printf("./a.out -e -c new_composer sample.mp3\n\n");
}

int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        printf("ERROR: No arguments passed\n");
        print_help();
        return 1;
    }

    if (strcmp(argv[1], "--help") == 0)
    {
        print_help();
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
        {
            printf("ERROR: Invalid arguments\n");
            printf("Usage: ./a.out -v sample.mp3\n");
            return 1;
        }

        view_mp3(argv[2]);
    }
    else if (strcmp(argv[1], "-e") == 0)
    {
        if (argc != 5)
        {
            printf("ERROR: Invalid arguments\n");
            printf("Usage: ./a.out -e option new_data sample.mp3\n");
            return 1;
        }

        edit_mp3(argv[4], argv[2], argv[3]);
    }
    else
    {
        printf("ERROR: Invalid option\n");
        print_help();
        return 1;
    }

    return 0;
}