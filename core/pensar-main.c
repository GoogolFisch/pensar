#include"../pensar.h"
#include"./pensar-struct.c"


ssize_t pensar_getRefCount(void *data){
	return *(ssize_t*)data;
}
ssize_t pensar_incRefCount(void *data){
	(*(ssize_t*)data)++;
	return pensar_getRefCount(data);
}
ssize_t pensar_decRefCount(void *data){
	(*(ssize_t*)data)--;
	return pensar_getRefCount(data);
}


PensarFileData *pensar_getFileData_(char *filePath,struct Pensar_gfd_set settings){
	char *fileData;
	size_t fileLength = settings.readLength;
	if(settings.useRaw){
		fileData = filePath;
		if(filePath == NULL && settings.canNull)
			return NULL;
		if(fileLength == 0){
			fileLength = strlen(filePath);
		}
	}
	else{
		FILE* fptr = fopen(filePath,"r");
		if(settings.canNull && fptr == NULL)
			return NULL;
		if(fptr == NULL){
			fileLength = 0;
			fileData = "";
			settings.useRaw = 1;
			goto __pensar_getFileData__;
		}
		if(fileLength == 0){
			fseek(fptr,0L,SEEK_END);
			fileLength = ftell(fptr);
			fseek(fptr,0L,SEEK_SET);
		}
		fileData = malloc(sizeof(char) * (fileLength + 1));
		fileLength = fread(fileData,sizeof(char),fileLength,fptr);
		fileData[fileLength] = 0;
	}
__pensar_GetFileData__:
	PensarFileData *pfd = malloc(sizeof(PensarFileData));
	pfd->refCount = 0;
	pfd->length   = fileLength;
	pfd->flags    = settings.useRaw;
	pfd->data     = fileData;
	return pfd;
}
ssize_t pensar_freeFileData_(PensarFileData *fData,struct Pensar_free_set settings){
	if(fData == NULL)return 0;
	if(settings.doDec){
		fData->refCount -= settings.doDec;
	}
	if(settings.forceFree){
		fData->refCount = 0;
	}
	if(fData->refCount > 0)
		return fData->refCount;

	if(!(fData->flags & 1)){
		free(fData->data);
	}
	if(!settings.isIndirection)
		free(fData);
	return 0;
}
char pensarFileData_getAt(PensarFileData *fData,size_t offset){
	if(fData->length <= offset){
		return 0;
	}
	return fData->data[offset];
}

PensarLocation pensarLocation_range(PensarFileData *fData,PensarLocation loc,size_t offset){
	if(loc.endRow == 0)loc.endRow = 1;
	if(loc.endCol == 0)loc.endCol = 1;
	PensarLocation counting = loc;
	counting.row = loc.endRow;
	counting.col = loc.endCol;
	counting.idx = loc.endIdx;
	for(;(size_t)counting.endIdx < offset;counting.endIdx++){
		char readChar = pensarFileData_getAt(fData,counting.endIdx);
		if(readChar == '\n'){
			counting.endCol = 0;
			counting.endRow++;
		}
		counting.endCol++;
	}
	return counting;
}
PensarLocation pensarLocation_merge(PensarLocation lower,PensarLocation upper){
	return (PensarLocation){
		.idx = lower.idx,
		.col = lower.col,
		.row = lower.row,
		.endIdx = upper.endIdx,
		.endCol = upper.endCol,
		.endRow = upper.endRow,
	};
}
void pensarLocation_print_(PensarLocation loc,struct Pensar_print_set settings){
	FILE *fout = settings.outFile;
	if(settings.outFile == NULL)fout = stdout;
	fprintf(fout,"%*.s",settings.indent,"");

	fprintf(fout,"(%d:%d:%ld - %d:%d:%ld)",
			loc.row   ,loc.col   ,loc.idx,
			loc.endRow,loc.endCol,loc.endIdx
			);
	if(!settings.noNewline){
		fprintf(fout,"\n");
	}
}
char pensarLocation_later(PensarLocation begin,PensarLocation end){
	return begin.idx < end.idx;
}

ssize_t pensarSlice_free_(PensarSlice slice,struct Pensar_free_set settings){
	return pensar_freeFileData_(slice.data,settings);
}
void pensarSlice_print_(PensarSlice slice,struct Pensar_print_set settings){
	FILE *fout = settings.outFile;
	if(settings.outFile == NULL)fout = stdout;
	fprintf(fout,"%*.s",settings.indent,"");
	if(slice.data == NULL){
		fprintf(fout,"(NULL)");
	}else{
		fprintf(fout,"%.*s",(int)(slice.length),&(slice.data->data[slice.offset]));
	}

	if(!settings.noNewline){
		fprintf(fout,"\n");
	}
}
char pensarSlice_equalsCstr(char *string,PensarSlice compear){
	char *baseStr = string;
	char *compStr = &(compear.data->data[compear.offset]);
	for(size_t iterate = 0;iterate < compear.length;iterate++){
		if(baseStr[iterate] == 0)
			return 0;
		if(baseStr[iterate] != compStr[iterate])
			return 0;
	}
	return string[compear.length] == 0;
	//return 1;
}
char pensarSlice_equals(PensarSlice slice,PensarSlice compear){
	if(slice.length != compear.length)
		return 0;
	char *baseStr = &(slice  .data->data[slice  .offset]);
	char *compStr = &(compear.data->data[compear.offset]);
	for(size_t iterate = 0;iterate < slice.length;iterate++){
		if(baseStr[iterate] != compStr[iterate])
			return 0;
	}
	return 1;
}
