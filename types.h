#ifndef types_h
#define types_h

typedef unsigned int unit;

typedef enum
{
    e_success,
    e_failure
}Status;

typedef enum
{
    e_view,
    e_edit,
    e_unsupported
}OperationType;

#endif