#include <stdio.h>
#include <string.h>
#include "types.h"
#include "edit.h"
#include<stdlib.h>
Status read_validate_args_edit(char **argv, editinfo *edit)
{
    // ./a.out -e -t NewTitle song.mp3

    if (argv[4] == NULL)
    {
        printf("Pass correct arguments for edit option\n");
        return e_failure;
    }

    // Tag selection
    if (strcmp(argv[2], "-t") == 0)
        edit->tag = "TIT2";
    else if (strcmp(argv[2], "-a") == 0)
        edit->tag = "TPE1";
    else if (strcmp(argv[2], "-A") == 0)
        edit->tag = "TALB";
    else if (strcmp(argv[2], "-y") == 0)
        edit->tag = "TYER";
    else if (strcmp(argv[2], "-g") == 0)
        edit->tag = "TCON";
    else if (strcmp(argv[2], "-c") == 0)
        edit->tag = "COMM";
    else
    {
        printf("Invalid edit option\n");
        return e_failure;
    }

    edit->new_data = argv[3];

    // Validate mp3
    if (strstr(argv[4], ".mp3") != NULL)
    {
        edit->song_name = argv[4];
        return e_success;
    }

    printf("Invalid MP3 file\n");
    return e_failure;
}

int change_endian_tag(int size)
{
    unsigned char *ptr = (unsigned char *)&size;
    unsigned char temp;

    for (int i = 0; i < sizeof(int) / 2; i++)
    {
        temp = ptr[i];
        ptr[i] = ptr[sizeof(int) - 1 - i];
        ptr[sizeof(int) - 1 - i] = temp;
    }
    return size;
}

Status do_edit_operation(editinfo *edit)
{
    FILE *fp_orig = fopen(edit->song_name, "rb");
    if (fp_orig == NULL)
    {
        printf("Failed to open original file\n");
        return e_failure;
    }

    FILE *fp_temp = fopen("temp.mp3", "wb+");
    if (fp_temp == NULL)
    {
        printf("Failed to create temp file\n");
        fclose(fp_orig);
        return e_failure;
    }
    char header[10];
    fread(header,10,1,fp_orig);
    fwrite(header,10,1,fp_temp);

    char tag[5] = {0};
    int size;
    
    for(int i=0;i<6;i++)
    {
        if (fread(tag, 1, 4, fp_orig) != 4)
            break;
        tag[4] = '\0';

        fread(&size,4,1,fp_orig);
        
        size = change_endian_tag(size);

        unsigned char flags[2];
        fread(flags,2,1,fp_orig);

        if(strcmp(tag,edit->tag)==0)
        {
            do_edit_content(edit,fp_temp,tag,size);
            fseek(fp_orig,size,SEEK_CUR);
        }
        else
        {
            fwrite(tag,4,1,fp_temp);
            
            int new_size = change_endian_tag(size);

            fwrite(&new_size,4,1,fp_temp);
            fwrite(flags,2,1,fp_temp);

            char *buffer = malloc(size);
            fread(buffer,size,1,fp_orig);
            fwrite(buffer,size,1,fp_temp);
            free(buffer);
        }

    }
    
    fclose(fp_orig);

    // Replace original file
    remove(edit->song_name);
    rename("temp.mp3", edit->song_name);

    printf("File updated successfully.\n");
    return e_success;
}
Status do_edit_content(editinfo *edit,FILE *fp_temp,char *tag,int old_size)
{
    int new_size = strlen(edit->new_data) + 1;
    fwrite(tag,1,4,fp_temp);

    int s = change_endian_tag(new_size);
    fwrite(&s,4,1,fp_temp);

    unsigned char flags[2] = {0,0};
    fwrite(flags,2,1,fp_temp);

    fputc(0,fp_temp);

    fwrite(edit->new_data,1,strlen(edit->new_data),fp_temp);

    return e_success;

}