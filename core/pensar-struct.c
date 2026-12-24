#ifndef PENSAR_STRUCT_C_
#define PENSAR_STRUCT_C_

#include"../pensar.h"
#include<stdlib.h>
#include<stdio.h>

// pensar-main
char pensarFileData_getAt(PensarFileData *fData,size_t offset);
PensarLocation pensarLocation_range(PensarFileData *fData,PensarLocation loc,size_t offset);
PensarLocation pensarLocation_merge(PensarLocation lower,PensarLocation upper);


struct PensarTable;
// pensar-regex
struct PensarRegexElement{
	char accepts[256];
	char repeating;
};
struct PensarRegex{
	ssize_t refCount;
	PensarLocation loc;

	size_t ruleLength;
	struct PensarRegexElement *rule;
};

struct PensarRegex *pensarRegex_fromFileData(PensarFileData *fData,PensarLocation begin);
void pensarRegex_free(struct PensarRegex *regex);
PensarNode *pensarRegex_parseRegex(struct PensarRegex *regex,PensarFileData *fData,PensarLocation begin);
void pensarRegex_print_(struct PensarRegex *regex,struct Pensar_print_set settings);
char pensarRegex_equals(struct PensarRegex *base,struct PensarRegex *compear);



//pensar-parser

enum PensarParserFlags{
	PensarParser_None   = 0,
	PensarParser_UnFold = 1,
	PensarParser_Hide   = 2,
	PensarParser_Raw    = 4,
	PensarParser_Copy   = 8,
};
struct PensarParserElement{
	PensarSlice          rule;
	PensarLocation        loc;
	size_t              flags;
	struct PensarRegex *regex;
};
struct PensarParserLine{
	//ssize_t        refCount;
	PensarLocation loc;
	PensarSlice    fnName;
	PensarSlice    group;
	PensarSlice    callback;
	size_t         length;
	struct PensarParserElement *rules;
};
struct PensarParser{
	ssize_t refCount;
	PensarFileData *fileData;
	size_t length;
	struct PensarParserLine *lines;
	struct PensarTable *table;
};

void pensarParser_print_(struct PensarParser *pars,struct Pensar_print_set settings);
#define pensarParser_print(pars,...) pensarParser_print_(pars,(struct Pensar_print_set){__VA_ARGS__})

struct PensarParserLine *pensarParser_ruleByName(struct PensarParser *pars,PensarSlice name);


// pensar-table
struct PensarActionElement{
	// NULL to reduction
	// length=0 to regex.
	PensarSlice name;
	ssize_t shiftRule;
};
struct PensarActionRow{
	size_t length;
	size_t capacity;
	struct PensarActionElement *lookup;
};

struct PensarTableRule{
	struct PensarParserLine *ref;
	size_t position;
};
struct PensarTableEntry{
	struct PensarActionElement fromAction;
	struct PensarActionRow actions;

	size_t length;
	struct PensarTableRule *rules;
};
struct PensarTable{
	ssize_t refCount;
	size_t length,capacity;
	struct PensarTableEntry *list;
};
PensarSlice pensarTableR_getCurrent(struct PensarTableRule *ptr);
struct PensarTableRule pensarTableR_consume(struct PensarTableRule *ptr,PensarSlice next);
char pensarTableR_equals(struct PensarTableRule *ptr,struct PensarTableRule *comp);
void pensarTableE_next(struct PensarParser *pars,struct PensarTableEntry *pte,
		size_t currentIndex,
		/*OUTPUT*/ struct PensarTable *penTab);
struct PensarTable *pensarTable_deriveAll(struct PensarParser *pars);

ssize_t pensarTable_free_(struct PensarTable *tab,struct Pensar_free_set settings);
#define pensarTable_free(tab,...) pensarTable_free_(tab,(struct Pensar_free_set){__VA_ARGS__})

//pensar-execute
struct PensarExecutePlace{
	PensarNode *pn;
	ssize_t reduction;
	size_t  rule;
};
struct PensarExecute{
	size_t length,capacity;
	struct PensarExecutePlace *list;
};

#endif
