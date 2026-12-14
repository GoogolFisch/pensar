#ifndef PENSAR_STRUCT_C_
#define PENSAR_STRUCT_C_

#include"../pensar.h"
#include<stdlib.h>
#include<stdio.h>

struct PensarParser{
	ssize_t refCount;
	PensarFileData *fileData;
};
// pensar-main
char pensarFileData_getAt(PensarFileData *fData,size_t offset);
PensarLocation pensarLocation_range(PensarFileData *fData,PensarLocation loc,size_t offset);


// pensar-regex
struct PensarRegexElement;
struct PensarRegex;

struct PensarRegex *pensarRegex_fromFileData(PensarFileData *fData,PensarLocation begin);
void pensarRegex_free(struct PensarRegex *regex);
PensarNode *pensarRegex_parseRegex(struct PensarRegex *regex,PensarFileData *fData,PensarLocation begin);

#endif
