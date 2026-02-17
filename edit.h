#ifndef edit_h
#define edit_h

typedef struct
{
    char *song_name;
    FILE *fp_song;
    char *tag;         // Frame tag: TIT2, TPE1, etc.
    char *new_data;    // New text to write
} editinfo;

Status read_validate_args_edit(char **argv, editinfo *edit);
Status do_edit_operation(editinfo *edit);
Status do_edit_content(editinfo *edit,FILE *fp_temp,char *tag,int old_size);

#endif
