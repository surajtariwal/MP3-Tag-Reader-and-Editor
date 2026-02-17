#include <stdio.h>
#include <string.h>
#include "types.h"
#include "view.h"

Status read_validate_args_view(char **argv, viewinfo *view)
{
    if(strstr(argv[2], ".mp3") != NULL)
    {
        printf(".mp3 file is present\n");
        view->song_name = argv[2];
        return e_success;
    }
    printf(".mp3 file is NOT present\n");
    return e_failure;
}
 
Status do_view_operation(viewinfo *view)
{
    if(open_files(view) == e_success)
    {
        printf("File is opened successfully\n");
        if(read_print_data(view) == e_success)
        {
            printf("Reading and printing the data of song is successfully completed\n");
            fclose(view->fp_song);
            return e_success;
        }
        else
        {
            printf("Reading and printing the data of song is unsuccessful\n");
            fclose(view->fp_song);
            return e_failure;
        }
    }
    else
    {
        printf("File is not opened\n");
        return e_failure;
    }
}

Status open_files(viewinfo *view)
{
    view->fp_song = fopen(view->song_name, "rb");
    if(view->fp_song == NULL)
    {
        printf("Error in file opening\n");
        return e_failure;
    }
    return e_success;
}

int change_endianess(int size)
{
    unsigned char *ptr = (unsigned char *)&size;
    unsigned char temp;

    for(int i=0;i<sizeof(int)/2;i++)
    {
        temp=ptr[i];
        ptr[i]=ptr[sizeof(int)-1-i];
        ptr[sizeof(int)-1-i]=temp;
    }

    return size;
}
Status read_print_data(viewinfo *view)
{
    fseek(view->fp_song, 10, SEEK_SET);

    for (int i = 0; i < 6; i++)
    {
        char content[100] = {0};
        char tag[5] = {0};
        int size = 0;

        // Read tag
        if (fread(tag, 4, 1, view->fp_song) != 1)
            break;
        tag[4] = '\0';

        // Read size
        if (fread(&size, 4, 1, view->fp_song) != 1)
            break;
        
        size = change_endianess(size);

        // Skip flags
        fseek(view->fp_song, 3, SEEK_CUR);

        // Read frame content
        fread(content, size-1, 1, view->fp_song);
        content[size-1] = '\0';

        // TITLE
        if (strcmp(tag, "TIT2") == 0)
            printf("TITLE : %s\n", content);

        // ARTIST
        else if (strcmp(tag, "TPE1") == 0)
            printf("ARTIST : %s\n", content);

        // ALBUM
        else if (strcmp(tag, "TALB") == 0)
            printf("ALBUM : %s\n", content);

        // YEAR
        else if (strcmp(tag, "TYER") == 0)
            printf("YEAR : %s\n", content);

        // GENRE
        else if (strcmp(tag, "TCON") == 0)
            printf("GENRE : %s\n", content);

        //COMM
        else if (strcmp(tag, "COMM") == 0)
        {
            printf("COMMENT : %s\n", content);
            
        }
    }
    return e_success;
}
