#ifndef PENSAR_PARSER_C_
#define PENSAR_PARSER_C_
#include"./pensar-struct.c"
#include"../pensar.h"


PensarParser *pensarParser_fromFile_(PensarFileData *fData,struct PensarP_ff_set settings){
	PensarParser *pp = malloc(sizeof(PensarParser));
	pp->refCount = 0;
	pp->fileData = fData;
	return pp;
}

#endif
