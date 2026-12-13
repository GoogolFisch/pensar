#include"pensar.h"
#include<stdlib.h>
#include<stdio.h>
#include<stdint.h>



int main(){
	PensarFileData *fdat = pensar_getFileData("./main.c");
	printf("%s\n",fdat->data);
	pensar_freeFileData(fdat, .forceFree=1, .doDec=1);
	fdat = pensar_getFileData("./main.c", .useRaw=1);
	printf("%s\n",fdat->data);
	pensar_freeFileData(fdat);
}

