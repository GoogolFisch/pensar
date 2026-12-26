#ifndef PENSAR_REGEX_C_
#define PENSAR_REGEX_C_
#include"../pensar.h"
#include"./pensar-struct.c"


#define pensar_append_dynamicArray(array,length,capacity,element) do{          \
        if(length >= capacity){                                                \
            capacity *= 2;                                                     \
            array = realloc(array,sizeof(array[0])*capacity);                  \
        }                                                                      \
        array[length] = element;                                               \
        length++;                                                              \
    } while(0);

// 0 for success;
static int pensarRegex__getMappedChar(
		PensarFileData *fData,struct PensarRegexElement *pre,
		size_t *offset){

	uint8_t readChar;
	readChar = pensarFileData_getAt(fData,*offset);
	(*offset)++;
	switch(readChar){
		case '/':
		case '[': case ']':
		case '*': case '+':
		case '?': case '-':
			return readChar;
	}
	if(readChar ==  0  )return readChar;
	if(readChar >= 'A' && readChar <= 'Z')pre->accepts[readChar] = 1;
	if(readChar >= 'a' && readChar <= 'z')pre->accepts[readChar] = 1;
	if(readChar >= '0' && readChar <= '9')pre->accepts[readChar] = 1;
	if(readChar == '_')pre->accepts[readChar] = 1;
	if(readChar == '.')
		for(int32_t idx = 0;idx<256;idx++)
			pre->accepts[idx] = 1;
	if(readChar != '\\')
		return 256;
	readChar = pensarFileData_getAt(fData,*offset);
		(*offset)++;
	if     (readChar == 'n')pre->accepts['\n'] = 1;
	else if(readChar == 'r')pre->accepts['\r'] = 1;
	else if(readChar == 't')pre->accepts['\t'] = 1;
	else if(readChar == 's'){
		pre->accepts[' ' ] = 1;
		pre->accepts['\t'] = 1;
		pre->accepts['\r'] = 1;
		pre->accepts['\n'] = 1;
	}
	else if(readChar == 'x'){
		uint8_t readCharHigh = pensarFileData_getAt(fData,*offset);
		(*offset)++;
		uint8_t readCharLow  = pensarFileData_getAt(fData,*offset);
		(*offset)++;
		if(readCharLow  >= 'A')readCharLow  = ((readCharLow  - 'A') & 0xf) + '0';
		if(readCharHigh >= 'A')readCharHigh = ((readCharHigh - 'A') & 0xf) + '0';
		readCharHigh -= '0';
		readCharLow  -= '0';
		pre->accepts[readCharHigh * 16 + readCharLow] = 1;
	}
	else pre->accepts[readChar] = 1;
	return 256;
}
static int pensarRegex__getRangedChar(
		PensarFileData *fData,struct PensarRegexElement *elm,
		size_t *offset){
	struct PensarRegexElement regLow  = (struct PensarRegexElement){.repeating = 1};
	struct PensarRegexElement regHigh = (struct PensarRegexElement){.repeating = 1};
	while(*offset < fData->length){
#define pensar_regex_early_exit(rchar,off)                                     \
  if(rchar == ']')break;                                                       \
  if(rchar ==  0 )break;                                                       \
  if(rchar == '/'){                                                            \
    (*off)--;                                                                  \
    return rchar;                                                              \
  }
		regLow  = (struct PensarRegexElement){.repeating = 1};
		regHigh = (struct PensarRegexElement){.repeating = 1};
		int readChar = pensarRegex__getMappedChar(fData,&regLow,offset);
		pensar_regex_early_exit(readChar,offset);
		char preNext = pensarFileData_getAt(fData,*offset);
		if(preNext != '-'){
			for(int idx = 0;idx < 256;idx++)
				elm->accepts[idx] |= regLow.accepts[idx];
			continue;
		}
		(*offset)++;
		readChar = pensarRegex__getMappedChar(fData,&regHigh,offset);
		pensar_regex_early_exit(readChar,offset);
		char didStart = 0;
		for(int idx = 0;idx < 256;idx++){
			if(regLow.accepts[idx])didStart = 1;
			elm->accepts[idx] |= didStart;
			if(regHigh.accepts[idx])didStart = 0;
		}
#undef pensar_regex_early_exit
	}
	return 256;
}
static void pensarRegex__invertElement(struct PensarRegexElement *elm){
	for(int idx=0;idx < 256;idx++){
		if(elm->accepts[idx])
			elm->accepts[idx] = 0;
		else
			elm->accepts[idx] = 1;
	}
}
char pensarRegex_equals(struct PensarRegex *base, struct PensarRegex *compear){
	// the easy way out.
	if(base->ruleLength != compear->ruleLength)
		return 0;
	struct PensarRegexElement *baseElm,*compElm;
	for(size_t over = 0;over < base->ruleLength;over++){
		baseElm = &(base   ->rule[over]);
		compElm = &(compear->rule[over]);
		if(baseElm->repeating != compElm->repeating)return 0;
		for(int idx = 0;idx < 256;idx++){
			if(baseElm->accepts[idx] != compElm->accepts[idx])
				return 0;
		}
	}
	return 1;
}
struct PensarRegex *pensarRegex_fromFileData(PensarFileData *fData,PensarLocation begin){
	size_t capacity = 128;
	size_t length   =   0;
	struct PensarRegexElement *elms = malloc(sizeof(struct PensarRegexElement) * capacity);

	size_t offset = begin.endIdx;
	struct PensarRegexElement region = (struct PensarRegexElement){.repeating = 1};
	int readChar = 1;
	for(;readChar;){
		region = (struct PensarRegexElement){.repeating = 1};
		
		readChar = pensarRegex__getMappedChar(fData,&region,&offset);
		while(readChar == '[' ){
			char doInvert = pensarFileData_getAt(fData,offset) == '^';
			if(doInvert)
				offset++;
			readChar = pensarRegex__getRangedChar(fData,&region,&offset);
			if(doInvert)
				pensarRegex__invertElement(&region);
		}
		if(readChar == 256){
			pensar_append_dynamicArray(elms,length,capacity, region);
			continue;
		}
		if(readChar == '?'){elms[length - 1].repeating = 0;}
		if(readChar == '+'){elms[length - 1].repeating = 2;}
		if(readChar == '*'){elms[length - 1].repeating = 3;}
		if(readChar == '/')break;
	}
	struct PensarRegex *regs = malloc(sizeof(struct PensarRegex));
	regs->rule = elms;
	regs->ruleLength = length;
	regs->refCount = 0;
	regs->loc = pensarLocation_range(fData,begin,offset);
	return regs;
}
void pensarRegex_free(struct PensarRegex *regex){
	if(regex == NULL)return;
	if(regex->rule)free(regex->rule);
	free(regex);
}
PensarNode *pensarRegex_parseRegex(struct PensarRegex *regex,PensarFileData *fData,PensarLocation begin){
	size_t offset = begin.endIdx;
	size_t ruleIdx = 0;
	//
	int readChar = 1;
	char didRepeat = 0;
	while(1){
		readChar = (uint8_t)pensarFileData_getAt(fData,offset);
		if(ruleIdx >= regex->ruleLength)
			break;
		struct PensarRegexElement *elm = &(regex->rule[ruleIdx]);
		if(!elm->accepts[readChar] || offset >= fData->length){
			if(elm->repeating == 0              ) goto pensarRegexParse_NextRule;
			if(elm->repeating == 1              ) break;
			if(elm->repeating == 2 &&  didRepeat) goto pensarRegexParse_NextRule;
			if(elm->repeating == 2 && !didRepeat) break;
			if(elm->repeating == 3              ) goto pensarRegexParse_NextRule;
			continue;
		}
		offset++;
		didRepeat = 1;
		if(elm->repeating < 2)goto pensarRegexParse_NextRule;
		continue;
pensarRegexParse_NextRule:
		ruleIdx++;
		didRepeat = 0;
	}
	//
	if(ruleIdx < regex->ruleLength){
		return NULL;
	}
	PensarNode *node = malloc(sizeof(PensarNode));
	node->refCount  = 0;
	node->flags     = 0;
	node->ruleName  = (PensarSlice){0};
	node->groupName = (PensarSlice){0};
	node->loc       = pensarLocation_range(fData,begin,offset);
	node->length    = 0;
	node->children  = NULL;
	return node;
}

void pensarRegex_print_(struct PensarRegex *regex,struct Pensar_print_set settings){
	if(settings.outFile == NULL)
		settings.outFile = stdout;
	FILE *fout = settings.outFile;
	fprintf(fout,"%*.s",settings.indent,"");

	char wasOn;
	for(size_t over = 0;over < regex->ruleLength;over++){
		fprintf(fout,"[");
		wasOn = 0;
		struct PensarRegexElement *pre = &(regex->rule[over]);
		for(int charOver = 0;charOver < 256;charOver++){
			if(pre->accepts[charOver] && !wasOn){
				wasOn = 1;
				fprintf(fout,"%02x-",charOver);
			}
			if(!pre->accepts[charOver] && wasOn){
				wasOn = 0;
				fprintf(fout,"%02x",charOver - 1);
			}
		}
		if(wasOn){fprintf(fout,"%02x",255); }
		fprintf(fout,"]");
		fprintf(fout,"%c","? +*"[(uint8_t)pre->repeating]);
	}
	fprintf(fout,"%ld",regex->ruleLength);

	if(!settings.noNewline){
		fprintf(fout,"\n");
	}
}


#undef pensar_append_dynamicArray


#endif
