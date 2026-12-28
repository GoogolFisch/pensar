#ifndef PENSAR_LIB_H_
#define PENSAR_LIB_H_
#include<stdint.h>
#include<stddef.h>
#include<sys/types.h>
#include<string.h>
#include<stdio.h>
//#include<stdlib.h>
//#include<stdio.h>

typedef size_t  PensarFlags;
typedef struct PensarFileData{
	ssize_t     refCount;
	size_t      length;
	PensarFlags flags;
	char       *data;
} PensarFileData;
typedef struct PensarSlice{
	size_t          offset;
	size_t          length;
	PensarFileData *data;
}PensarSlice;

typedef struct PensarLocation{
	int32_t row,col;
	int64_t idx;
	int32_t endRow,endCol;
	int64_t endIdx;
}PensarLocation;
typedef struct PensarNode{
	ssize_t        refCount;
	PensarFlags    flags;
	PensarSlice    ruleName;
	PensarSlice    groupName;
	PensarLocation loc;
	size_t         length;
	struct PensarNode **children;
}PensarNode;
typedef struct PensarParser PensarParser;
typedef struct PensarDictElement{
	char *key;
	void (*func)(PensarNode *node);
}PensarDictElement;
typedef struct PensarDict{
	size_t length;
	PensarDictElement *list;
}PensarDict;

typedef struct PensarError{
}PensarError;


// ================
struct Pensar_free_set{
	char forceFree;
	char doDec;
	char isIndirection;
};
struct Pensar_print_set{
	int indent;
	FILE* outFile;
	char noNewline;
};
// ================

// -main
ssize_t pensar_getRefCount(void *data);
ssize_t pensar_incRefCount(void *data);
ssize_t pensar_decRefCount(void *data);

struct Pensar_gfd_set{
	char useRaw;
	size_t readLength;
	char canNull;
};
PensarFileData *pensar_getFileData_(char *filePath,struct Pensar_gfd_set settings);
#define pensar_getFileData(path,...) pensar_getFileData_(path,(struct Pensar_gfd_set){__VA_ARGS__})

ssize_t pensar_freeFileData_(PensarFileData *fData,struct Pensar_free_set settings);
#define pensar_freeFileData(fData,...) pensar_freeFileData_(fData,(struct Pensar_free_set){__VA_ARGS__})

void pensarLocation_print_(PensarLocation node,struct Pensar_print_set settings);
#define pensarLocation_print(node,...) pensarLocation_print_(node,(struct Pensar_print_set){__VA_ARGS__})

PensarLocation pensarLocation_merge(PensarLocation lower,PensarLocation upper);

char pensarLocation_later(PensarLocation begin,PensarLocation end);

void pensarSlice_print_(PensarSlice node,struct Pensar_print_set settings);
#define pensarSlice_print(node,...) pensarSlice_print_(node,(struct Pensar_print_set){__VA_ARGS__})

ssize_t pensarSlice_free_(PensarSlice node,struct Pensar_free_set settings);
#define pensarSlice_free(node,...) pensarSlice_free_(node,(struct Pensar_free_set){__VA_ARGS__})

char pensarSlice_equals(PensarSlice slice,PensarSlice compear);
char pensarSlice_equalsCstr(char *string,PensarSlice compear);
// -parser

struct PensarP_ff_set{
	char removeFileData;
	char printDebug;
};
PensarParser *pensarParser_fromFile_(PensarFileData *fData,struct PensarP_ff_set settings);
#define pensarParser_fromFile(fData,...) pensarParser_fromFile_(fData,(struct PensarP_ff_set){__VA_ARGS__})

ssize_t pensarParser_free_(PensarParser *pars,struct Pensar_free_set settings);
#define pensarParser_free(pars,...) pensarParser_free_(pars,(struct Pensar_free_set){__VA_ARGS__})

void pensarParser_populate(PensarParser *pars);

// -node
void pensarNode_print_(PensarNode *node,struct Pensar_print_set settings);
#define pensarNode_print(node,...) pensarNode_print_(node,(struct Pensar_print_set){__VA_ARGS__})

ssize_t pensarNode_free_(PensarNode *node,struct Pensar_free_set settings);
#define pensarNode_free(node,...) pensarNode_free_(node,(struct Pensar_free_set){__VA_ARGS__})

//-execute
typedef struct PensarExecuteInfo{
	PensarNode *lastNode;
	PensarNode *farNode;
	char atEOF;
} PensarExecuteInfo;
PensarNode *pensarExecute_parseData(PensarParser *parso,
		PensarFileData *pfd,
		PensarDict funcTable,
		/*OUTPUT*/ PensarExecuteInfo *errors);

#endif
