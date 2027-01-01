#include <stdio.h>
#include <string.h>

#include "c_core_bom.h"
#define CMTEXE_IMPL
#include "cmtexe.h"

Err callback(YMDS_Str cmt_args, void *ctx) {
    YMDS_Str *cmd = (YMDS_Str*)ctx;
    usize cmd_len = cmd->len + cmt_args.len + sizeof(' ');
    char *buf = malloc(cmd_len);
    if(buf == NULL) return ERR;

    snprintf(buf, cmd_len, "%s %s", cmd->data,cmt_args.data);
    if(system(buf)!=OK) return ERR;
    free(buf);
   return OK; 
} 

Err to_stdout_callback(YMDS_Str cmt_args, void *ctx){
    fprintf(stdout, "%s", cmt_args.data);
    //c here
    return OK;
}

int main(int argc, char *argv[]){
    if(argc < 4) PANIC("Missing file, prefix, and cmd args\n");
    char *path = argv[1];
    char *prefix_c_str = argv[2];
    YMDS_Str prefix = {0};
    if(ymds_str_from_c_str(&prefix, prefix_c_str)!=OK) PANIC("Could not parse prefix\n");
    char *cmd_c_str = argv[3];
    YMDS_Str cmd = {0};
    if(ymds_str_from_c_str(&cmd, cmd_c_str)!=OK) PANIC("Could not parse cmd\n");

    FILE *input_file = NULL;
    if(strcmp(path, "-") == 0){
        input_file = stdin;
    }else{
        if((input_file = fopen(path, "r")) == NULL) PANIC("Could not open file %s\n", path);
    }


    Err err = cmtexe(input_file, prefix, (CmtexeCallback){
        .fn = (ymds_str_eq(cmd, YMDS_STR("-")))
                    ? to_stdout_callback
                    : callback,
        .ctx = &cmd
    });

    fclose(input_file);
    return err;
}