#ifndef PENSAR_PARSER_C_
#define PENSAR_PARSER_C_
#include"./pensar-struct.c"
#include"../pensar.h"


static size_t pensarParser__skipWhitespace(PensarFileData *fData,size_t offset){
	char readChar;
	for(;1;offset++){
		readChar = pensarFileData_getAt(fData,offset);
		if(readChar ==  ' ')continue;
		if(readChar == '\t')continue;
		if(readChar == '\r')continue;
		// don't care about equals symbol (in fact)
		if(readChar ==  '=')continue;
		break;
	}
	return offset;
}
static PensarSlice pensarParser__readWordSlice(PensarFileData *fData,PensarLocation loc){
	size_t offset = loc.endIdx;
	char readChar;
	for(;offset <= fData->length;offset++){
		readChar = pensarFileData_getAt(fData,offset);
		if(readChar >= 'A' && readChar <= 'Z')continue;
		if(readChar >= 'a' && readChar <= 'z')continue;
		if(readChar >= '0' && readChar <= '9')continue;
		if(readChar == '_'                   )continue;
		break;
	}
	return (PensarSlice){.offset = loc.endIdx,.length = offset - loc.endIdx,.data = fData};
}

static struct PensarParserElement pensarParser__readNext(PensarFileData *fData,PensarLocation loc){
	char readChar;
	size_t offset = loc.endIdx;
	readChar = pensarFileData_getAt(fData,offset);
	struct PensarParserElement ppe = {0};
	PensarLocation copyLoc = loc;
	//
	if(readChar == '/'){
		copyLoc.endIdx++;
		copyLoc.endCol++;
		struct PensarRegex *regx = pensarRegex_fromFileData(fData,copyLoc);
		offset = regx->loc.endIdx;
		if(pensarFileData_getAt(fData,offset) == '/')offset++;
		ppe.regex = regx;
	}else{
		PensarSlice pse = pensarParser__readWordSlice(fData,copyLoc);
		ppe.rule = pse;
		offset += pse.length;
	}
	for(;1;offset++){
		readChar = pensarFileData_getAt(fData,offset);
		if(readChar == '.'){ppe.flags |= PensarParser_Hide  ;continue;}
		if(readChar == '*'){ppe.flags |= PensarParser_UnFold;continue;}
		if(readChar == '@'){ppe.flags |= PensarParser_Raw   ;continue;}
		if(readChar == '#'){ppe.flags |= PensarParser_Copy  ;continue;}
		break;
	}
	//
	ppe.loc = pensarLocation_range(fData,loc,offset);
	return ppe;
}
static struct PensarParserLine pensarParser__lineSkip(PensarFileData *fData,PensarLocation loc,size_t offset){
	char readChar = 1;
	while(readChar != '\n' && readChar != '\r'){
		readChar = pensarFileData_getAt(fData,offset);
		offset++;
		if(offset >= fData->length)break;
	}
	return (struct PensarParserLine){
		.loc = pensarLocation_range(fData,loc,offset),
	};
}
static int pensarParser__setGroupName(PensarFileData *fData,
		/*OUTPUT*/ PensarLocation *begin,
		/*OUTPUT*/ size_t *offset,
		/*OUTPUT*/ PensarSlice *groupName){
	char readChar = pensarFileData_getAt(fData,*offset);
	if(readChar != '#')return 0;
	(*groupName) = pensarParser__readWordSlice(fData,*begin);
	(*offset)    += groupName->length;
	return 1;

}
// 0 as False
static int pensarParser__lineSetCallback(PensarFileData *fData,
		/*OUTPUT*/ PensarLocation *begin,
		/*OUTPUT*/ size_t *offset,
		/*OUTPUT*/ PensarSlice *fnCallback){
	char readChar = pensarFileData_getAt(fData,*offset);
	if(readChar != '-')return 0;
	(*offset)     = pensarParser__skipWhitespace(fData,(*offset) + 2);
	(*begin)      = pensarLocation_range(fData,*begin,*offset);
	(*fnCallback) = pensarParser__readWordSlice(fData,*begin);
	(*offset)    += fnCallback->length;
	return 1;

}
static struct PensarParserLine pensarParser__readList(
		PensarFileData *fData,
		PensarLocation loc,
		struct PensarParserLine oldPpl){
	size_t offset   = pensarParser__skipWhitespace(fData,loc.endIdx);
	char   readChar;
	readChar = pensarFileData_getAt(fData,offset);
	// skip comments
	if(readChar == '/' || readChar == '\n') return pensarParser__lineSkip(fData,loc,offset);
	//
	size_t length   = 0;
	size_t capacity = 8;

	PensarLocation begin   = pensarLocation_range(fData,loc,offset);
	PensarSlice fnName     = {0};
	PensarSlice fnCallback = {0};
	PensarSlice groupName  = {0};
	if(readChar != '|'){
		fnName = pensarParser__readWordSlice(fData,begin);
		offset = fnName.length + fnName.offset;
	}else{ 
		fnName     = oldPpl.fnName;
		groupName  = oldPpl.group;
		fnCallback = oldPpl.callback;
		offset++;
	}
	struct PensarParserElement *ppeList = malloc(sizeof(struct PensarParserElement) * capacity);
	while(1){
		offset = pensarParser__skipWhitespace(fData,offset);
		begin = pensarLocation_range(fData,begin,offset);
		readChar = pensarFileData_getAt(fData,offset);
		if(offset >= fData->length){break;}
		if(readChar == '|')break;
		if(readChar == '\n' ||  readChar == '\r'){
			offset++;
			break;
		}
		// read function callback
		if(pensarParser__lineSetCallback(fData,  &begin,&offset,&fnCallback))
			continue;
		if(pensarParser__setGroupName(fData, &begin,&offset,&groupName))
			continue;
		// normal behavoir
		struct PensarParserElement ppe = pensarParser__readNext(fData,begin);
		offset = ppe.loc.endIdx;
		//
		if(ppe.rule.length == 0 && ppe.regex == NULL){
			//pensarSlice_free(ppe.rule,.doDec=1);
			offset++;
			break;
		}
		// */
		if(ppe.regex == NULL && ppe.rule.data == NULL)continue;
		if(length >= capacity){
			capacity *= 2;
			ppeList = realloc(ppeList,sizeof(struct PensarParserElement) * capacity);
		}
		ppeList[length] = ppe;
		length++;
		pensarSlice_free(ppe.rule,.doDec=-1);
		if(ppe.regex)
			ppe.regex->refCount++;
	}
	readChar = pensarFileData_getAt(fData,offset);
	if(readChar == '\n' || readChar == '\r')offset++;
	pensarSlice_free(fnName    ,.doDec=-1);
	pensarSlice_free(fnCallback,.doDec=-1);
	pensarSlice_free(groupName ,.doDec=-1);
	return (struct PensarParserLine){
		.loc      = pensarLocation_range(fData,loc,offset),
		.fnName   = fnName,
		.group    = groupName,
		.callback = fnCallback,
		.length   = length,
		.rules    = ppeList,
	};
}

PensarParser *pensarParser_fromFile_(PensarFileData *fData,struct PensarP_ff_set settings){
	settings = settings;
	size_t length   = 0;
	size_t capacity = 8;
	size_t offset;
	PensarLocation begin = {0};
	struct PensarParserLine *ppList = malloc(sizeof(struct PensarParserLine) * capacity);
	while(1){
		offset = begin.endIdx;
		if(offset >= fData->length)break;
		struct PensarParserLine ppl = {0};
		if(length > 0)ppl = ppList[length - 1];
		ppl = pensarParser__readList(fData,begin,ppl);
		begin = ppl.loc;
		if(begin.idx == begin.endIdx){
			begin.endIdx++;
		}
		if(ppl.fnName.data == NULL)continue;
		if(length >= capacity){
			capacity *= 2;
			ppList = realloc(ppList,sizeof(struct PensarParserLine) * capacity);
		}
		ppList[length] = ppl;
		length++;
	}
	// ending
	PensarParser *pp = malloc(sizeof(PensarParser));
	pp->refCount = 0;
	pp->table    = NULL;
	pp->fileData = fData;
	pp->length   = length;
	pp->lines    = ppList;

	fData->refCount++;
	return pp;
}

ssize_t pensarParser_free_(PensarParser *pars,struct Pensar_free_set settings){
	if(pars == NULL)return 0;
	if(settings.doDec){
		pars->refCount -= settings.doDec;
	}
	if(settings.forceFree){
		pars->refCount = 0;
	}
	if(pars->refCount > 0)
		return pars->refCount;

	for(size_t idx = 0;idx < pars->length;idx++){
		struct PensarParserLine ppl = pars->lines[idx];
		pensarSlice_free(ppl.fnName  ,.doDec=1);
		pensarSlice_free(ppl.callback,.doDec=1);
		for(size_t elmIdx = 0;elmIdx < ppl.length;elmIdx++){
			struct PensarParserElement ppe = ppl.rules[elmIdx];
			pensarSlice_free(ppe.rule,.doDec=1);
			pensarRegex_free(ppe.regex);
		}
		free(ppl.rules);
	}
	pensarTable_free(pars->table,.doDec = 1);
	free(pars->lines);
	pensar_freeFileData(pars->fileData,.doDec = 1);
	//if(!settings.isIndirection)
	free(pars);
	return 0;
}

struct PensarParserLine *pensarParser_ruleByName(struct PensarParser *pars,PensarSlice name){
	if(pars == NULL)return NULL;
	if(pars->lines == NULL)return NULL;
	for(size_t idx = 0;idx < pars->length;idx++){
		if(!pensarSlice_equals(pars->lines[idx].fnName,name))
			continue;
		return &(pars->lines[idx]);
	}
	return NULL;
}

static void pensarParser__printElement(struct PensarParserElement *ppe,struct Pensar_print_set settings){
	FILE *fout = settings.outFile;
	fprintf(fout,"%*.s",settings.indent,"");
	settings.indent = 0;

	if(ppe->regex){
		pensarRegex_print_(ppe->regex,settings);
	}
	if(ppe->rule.data){
		pensarSlice_print_(ppe->rule,settings);
	}
	fprintf(fout,".%ld",ppe->flags);

	if(!settings.noNewline){
		fprintf(fout,"\n");
	}
}
static void pensarParser__printLine(struct PensarParserLine *ppl,struct Pensar_print_set settings){
	FILE *fout = settings.outFile;
	fprintf(fout,"%*.s",settings.indent,"");

	pensarSlice_print(ppl->fnName,.noNewline=1,.outFile=fout);
	fprintf(fout," (%ld) -> ",ppl->length);
	pensarSlice_print(ppl->callback,.noNewline=1,.outFile=fout);
	settings.indent = 1;
	for(size_t elmIdx = 0;elmIdx < ppl->length;elmIdx++){
		pensarParser__printElement(&(ppl->rules[elmIdx]),settings);
	}

	if(!settings.noNewline){
		fprintf(fout,"\n");
	}
}
void pensarParser_print_(struct PensarParser *pars,struct Pensar_print_set settings){
	if(settings.outFile == NULL)
		settings.outFile = stdout;
	FILE *fout = settings.outFile;

	fprintf(fout,"%*.s",settings.indent,"");

	fprintf(fout,"(r:%ld,fd:%ld,len:%ld):",
			pars->refCount,
			pars->fileData->length,
			pars->length);
	struct Pensar_print_set newPrint = settings;
	newPrint.indent += 2;
	newPrint.noNewline = 1;
	for(size_t lineIdx = 0;lineIdx < pars->length;lineIdx++){
		putc('\n',fout);
		pensarParser__printLine(&(pars->lines[lineIdx]),newPrint);
	}


	if(!settings.noNewline){
		fprintf(fout,"\n");
	}
}
void pensarParser_populate(PensarParser *pars){
	pars->table = pensarTable_deriveAll(pars);
	pensarTable_free(pars->table,.doDec = -1);
}

#endif
