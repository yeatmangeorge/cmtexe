#ifndef CMTEXE_H_
#define CMTEXE_H_
#include "types.h"
#include "ymds_str.h"
#include <stdio.h>

typedef Err (*CmtexeCallbackFn)(YMDS_Str cmt_args, void *ctx);
typedef struct{
    CmtexeCallbackFn fn;
    void *ctx;
} CmtexeCallback;

Err cmtexe(FILE *file, const YMDS_Str cmt_prefix, const CmtexeCallback callback);

#ifdef CMTEXE_IMPL

Err cmtexe(FILE *file, const YMDS_Str cmt_prefix, const CmtexeCallback callback){
    char *line = NULL; size_t len = 0; ssize_t read;
    while ((read = getline(&line, &len, file)) != -1) {
        YMDS_Str l = {0}; 
        if(ymds_str_from_c_str(&l, line)!=OK) return ERR;
        l = ymds_str_remove_leading_whitespace(l);
        if(!ymds_str_is_prefixed(l, cmt_prefix)) continue;

        YMDS_Str trimmed = ymds_str_trim(ymds_str_remove_leading_whitespace(l) ,cmt_prefix.len,0);
        
        if(callback.fn(trimmed, callback.ctx)!=OK) return ERR;
    }

    return OK;
}

#endif//CMTEXE_IMPL
#endif//CMTEXE_H_