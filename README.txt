MP3 TAG READER AND EDITOR

Name        : Sharanu
Project     : MP3 Tag Reader and Editor
Language    : C

PROJECT DESCRIPTION

This project is used to read and edit metadata information present in an MP3 file.

The project supports ID3v2.3 tags.

FEATURES

1. View MP3 tags
2. Edit Title
3. Edit Artist
4. Edit Album
5. Edit Year
6. Edit Content
7. Edit Composer
8. Display Help
9. Handle Invalid Arguments

FILES

main.c   - Handles command line arguments
view.c   - Reads and displays MP3 tag information
view.h   - Contains view function declarations
edit.c   - Handles editing of MP3 tags
edit.h   - Contains edit function declarations
sample.mp3 - Sample MP3 file

COMPILATION

gcc main.c view.c edit.c -o a.out

VIEW COMMAND

./a.out -v sample.mp3

EDIT COMMAND

./a.out -e -t new_title sample.mp3