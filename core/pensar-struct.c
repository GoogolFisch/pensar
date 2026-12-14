#ifndef PENSAR_STRUCT_C_
#define PENSAR_STRUCT_C_

#include"../pensar.h"
#include<stdlib.h>
#include<stdio.h>

// pensar-main
char pensarFileData_getAt(PensarFileData *fData,size_t offset);
PensarLocation pensarLocation_range(PensarFileData *fData,PensarLocation loc,size_t offset);


// pensar-regex
struct PensarRegexElement{
	char accepts[256];
	char repeating;
};
struct PensarRegex{
	ssize_t refCount;
	PensarLocation loc;

	int32_t ruleLength;
	struct PensarRegexElement *rule;
};

struct PensarRegex *pensarRegex_fromFileData(PensarFileData *fData,PensarLocation begin);
void pensarRegex_free(struct PensarRegex *regex);
PensarNode *pensarRegex_parseRegex(struct PensarRegex *regex,PensarFileData *fData,PensarLocation begin);


//pensar-parser

enum PensarParserFlags{
	PensarParse_None   = 0,
	PensarParse_UnFold = 1,
	PensarParse_Hide   = 2,
	PensarParse_Raw    = 4,
	PensarParse_Copy   = 8,
};
struct PensarParserElement{
	PensarSlice          rule;
	PensarLocation        loc;
	size_t              flags;
	struct PensarRegex *regex;
};
struct PensarParseLine{
	//ssize_t        refCount;
	PensarLocation loc;
	PensarSlice    fnName;
	PensarSlice    callback;
	size_t         length;
	struct PensarParserElement *rules;
};
struct PensarParser{
	ssize_t refCount;
	PensarFileData *fileData;
	size_t length;
	struct PensarParserLine *lines;
};

#endif
