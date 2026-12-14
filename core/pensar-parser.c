#ifndef PENSAR_PARSER_C_
#define PENSAR_PARSER_C_
#include"./pensar-struct.c"
#include"../pensar.h"


PensarSlice pensarParser__readWordSlice(PensarFileData *fData,PensarLocation loc){
	size_t offset = loc.endIdx;
	char readChar;
	for(;offset <= fData.length;offset++){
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
		copyLoc.colIdx++;
		struct PensarRegex *regx = pensarRegex_fromFileData(fData,copyLoc);
		offset = regx.loc.endIdx;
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
static struct PensarParserLise pensarParser__readList(PensarFileData *fData,PensarLocation loc){
	size_t length   = 0;
	size_t capacity = 0;
}

PensarParser *pensarParser_fromFile_(PensarFileData *fData,struct PensarP_ff_set settings){
	PensarParser *pp = malloc(sizeof(PensarParser));
	pp->refCount = 0;
	pp->fileData = fData;
	return pp;
}

#endif
