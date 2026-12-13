#include"./pensar.h"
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
	size_t fileLength = settings.readLengt;
	if(settings.useRaw){
		fileData = filePath;
		if(fileLength == 0){
			fileLength = strlen(filePath);
		}
	}
	else{
		FILE* fptr = fopen(filePath,"r");
		if(fileLength == 0){
			fseek(fptr,0L,SEEK_END);
			fileLength = ftell(fptr);
			fseek(fptr,0L,SEEK_SET);
		}
		fileData = malloc(sizeof(char) * (fileLength + 1));
		fileLength = fread(fileData,sizeof(char),fileLength,fptr);
		fileData[fileLength] = 0;
	}
	PensarFileData *pfd = malloc(sizeof(PensarFileData));
	pfd->refCount = 0;
	pfd->length   = fileLength;
	pfd->flags    = settings.useRaw;
	pfd->data     = fileData;
	return pfd;
}
ssize_t pensar_freeFileData_(PensarFileData *fData,struct Pensar_free_set settings){
	if(settings.doDec){
		fData->refCount -= settings.doDec;
	}
	if(settings.forceFree){
		fData->refCount = 0;
	}
	if(fData->refCount <= 0){
		if(!(fData->flags & 1)){
			free(fData->data);
		}
		free(fData);
		return 0;
	}
	return fData->refCount;
}
char pensarFileData_getAt(PensarFileData *fData,size_t offset){
	if(fData->length <= offset){
		return 0;
	}
	return fData->data[offset];
}

PensarLocation pensarLocation_range(PensarFileData *fData,PensarLocation loc,size_t offset){
	PensarLocation counting = loc;
	counting.row = loc.endRow;
	counting.col = loc.endCol;
	counting.idx = loc.endIdx;
	for(;counting.idx < offset;counting.idx++){
		char readChar = pensarFileData_getAt(fData,counting.idx);
		if(readChar == '\n'){
			counting.col = 0;
			counting.row++;
		}
		counting.col++;
	}
	return counting;
}

