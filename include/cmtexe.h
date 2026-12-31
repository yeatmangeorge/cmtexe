#ifndef CMTEXE_H_
#define CMTEXE_H_
#include "types.h"
#include "ymds_str.h"
#include <stdio.h>

typedef struct{
    Err (*fn)(YMDS_Str cmt_args, void *ctx);
    void *ctx;
} CmtexeCallback;

Err cmtexe(FILE *file, const YMDS_Str cmt_prefix, const CmtexeCallback callback);

#ifdef CMTEXE_IMPL

Err cmtexe(FILE *file, const YMDS_Str cmt_prefix, const CmtexeCallback callback){
    char *line = NULL; size_t len = 0; usize read;
    while ((read = getline(&line, &len, file)) != -1) {
        YMDS_Str l = {0}; 
        if(ymds_str_from_c_str(&l, line)!=OK)PANIC("Could not read line %s", line);
        if(!ymds_str_is_prefixed(l, cmt_prefix)) continue;


        callback.fn(l, callback.ctx);
    }

    return OK;
}

#endif//CMTEXE_IMPL
#endif//CMTEXE_H_