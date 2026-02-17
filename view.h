#ifndef view_h
#define view_h

#define max_size 5

typedef struct
{
    char *song_name;
    FILE *fp_song;

}viewinfo;

OperationType check_operation(char **argv);

Status read_validate_args_view(char **argv,viewinfo *view);

Status open_files(viewinfo *view);

Status do_view_operation(viewinfo *view);

Status read_print_data(viewinfo *view);

int change_endianess(int size);

#endif