#include <stdio.h>

#include "c_core_bom.h"
#define CMTEXE_IMPL
#include "cmtexe.h"

Err callback(YMDS_Str cmt_args, void *ctx) {
    ymds_str_debug_print(cmt_args);
   return OK; 
} 

int main(int argc, char *argv[]){
    if(argc < 3) PANIC("Missing file and cmd args\n");
    char *path = argv[1];
    char *cmd = argv[2];

    FILE *file;
    if((file = fopen(path, "r")) == NULL){
        PANIC("Could not open file %s\n", path);
    }

    cmtexe(file, YMDS_STR("//!c-gen"), (CmtexeCallback){.fn=callback});

close_file:
    fclose(file);
    return 0;
}