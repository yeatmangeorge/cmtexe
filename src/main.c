#include <stdio.h>

#include "c_core_bom.h"
#define CMTEXE_IMPL
#include "cmtexe.h"

Err callback(YMDS_Str cmt_args, void *ctx) {
    ymds_str_debug_print(cmt_args);
   return OK; 
} 

int main(int argc, char *argv[]){
    if(argc < 4) PANIC("Missing file, prefix, and cmd args\n");
    char *path = argv[1];
    char *prefix_c_str = argv[2];
    YMDS_Str prefix = {0};
    if(ymds_str_from_c_str(&prefix, prefix_c_str)!=OK){
        PANIC("Could not parse prefix\n");
    }
    char *cmd = argv[3];

    FILE *file;
    if((file = fopen(path, "r")) == NULL){
        PANIC("Could not open file %s\n", path);
    }

    cmtexe(file, prefix, (CmtexeCallback){.fn=callback});

close_file:
    fclose(file);
    return 0;
}