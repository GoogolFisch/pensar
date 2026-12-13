#ifndef PENSAR_LIB_H_
#define PENSAR_LIB_H_
#include<stdint.h>
#include<stddef.h>
#include<sys/types.h>
#include<string.h>
//#include<stdlib.h>
//#include<stdio.h>

typedef size_t  PensarFlags;
struct PensarArray{size_t length,capacity;void *data;};
typedef struct PensarFileData{
	ssize_t     refCount;
	size_t      length;
	PensarFlags flags;
	char       *data;
} PensarFileData;

typedef struct PensarLocation{
	int32_t row,col;
	int64_t idx;
	int32_t endRow,endCol;
	int64_t endIdx;
}PensarLocation;
typedef struct PensarNode{
	ssize_t        refCount;
	PensarFlags    falgs;
	char          *ruleName;
	PensarLocation loc;
	struct PensarArray children;
}PensarNode;
typedef struct PensarParser PensarParser;

typedef struct PensarError{
}PensarError;


// ================
struct Pensar_free_set{
	char forceFree;
	char doDec;
};
// ================

ssize_t pensar_getRefCount(void *data);
ssize_t pensar_incRefCount(void *data);
ssize_t pensar_decRefCount(void *data);

struct Pensar_gfd_set{
	char useRaw;
	size_t readLength;
};
PensarFileData *pensar_getFileData_(char *filePath,struct Pensar_gfd_set settings);
#define pensar_getFileData(path,...) pensar_getFileData_(path,(struct Pensar_gfd_set){__VA_ARGS__})

ssize_t pensar_freeFileData_(PensarFileData *fData,struct Pensar_free_set settings);
#define pensar_freeFileData(fData,...) pensar_freeFileData_(fData,(struct Pensar_free_set){__VA_ARGS__})

// -parser

struct PensarP_ff_set{
	char removeFileData;
	char printDebug;
};
PensarParser *pensarParser_fromFile_(PensarFileData *fData,struct PensarP_ff_set settings);
#define pensarParser_fromFile(fData,...) pensarParser_fromFile_(fData,(struct pensarP_ff_set){__VA_ARGS__})

PensarParser *pensarParser_free_(PensarParser *pars,struct Pensar_free_set settings);
#define pensarParser_free(pars,...) pensarParser_free_(pars,(struct pensar_free_set){__VA_ARGS__})

#endif
