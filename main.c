#include<stdio.h>
#include<string.h>
#include "types.h"
#include "view.h"
#include "edit.h"
int main(int argc, char **argv)
{
    viewinfo view;
    editinfo edit;
    if(argc < 3)
    {
        printf("Pass correct arguements\n");
        printf("To view -> ./a.out -v sample.mp3\n");
        printf("To edit -> ./a.out -e 'tag' 'name' sample.mp3\n");
        return e_failure;
    }
    if(check_operation(argv)==e_view)
    {
        printf("You have choosed view option\n");
        if(read_validate_args_view(argv,&view)==e_success)
        {
            printf("Reading and validating the view arguements is successfull\n");
            if(do_view_operation(&view)==e_success)
            {
                printf("View operation is completed successfully\n");
            }
            else
            {
                printf("View operation is un-successfull\n");
                return e_failure;
            }
        }
        else
        {
            printf("Reading and validating the view arguements is un-successfull\n");
            return e_failure;
        }
    }
    else if(check_operation(argv) == e_edit)
    {
        printf("You have choosed edit option\n");
        if (read_validate_args_edit(argv, &edit) == e_success)
        {
            printf("Reading and validating the edit arguments is successful\n");
            if (do_edit_operation(&edit) == e_success)
            {
                printf("Edit operation is completed successfully\n");
            }
            else
            {
                printf("Edit operation failed\n");
                return e_failure;
            }
        }
        else
        {
            printf("Reading and validating the edit arguments failed\n");
            return e_failure;
        }
    }
    else
    {
        printf("Pass correct arguements\n");
        printf("To view -> ./a.out -v sample.mp3\n");
        printf("To edit -> ./a.out -e 'tag' 'name' sample.mp3\n");
        return e_failure;
    }

    return e_success;
}
OperationType check_operation(char **argv)
{
    if(strcmp(argv[1],"-v")==0)
        return e_view;
    else if(strcmp(argv[1],"-e")==0)
        return e_edit;
    else
        return e_unsupported;
}