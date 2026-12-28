#include<stdio.h>
#include"./pensar.h"

int main(int argc,char **argv){
	PensarFileData* parseData = pensar_getFileData("_=S\nS = /a/ S /b/\nS=",.useRaw=1);
	pensar_freeFileData(parseData,.doDec=-1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	//pensarParser_print(pp);

	PensarFileData* inData;
	if(argc > 1)
		inData = pensar_getFileData(argv[1],.useRaw = 1);
	else
		inData = pensar_getFileData("1+2*(3+4)",.useRaw = 1);
	pensarParser_populate(pp);
	PensarExecuteInfo errors = (PensarExecuteInfo){0};
	PensarNode* node = pensarExecute_parseData(pp,inData,(PensarDict){0},&errors);
	//PensarNode* node = pensarExecute_parseData(pp,inData,(PensarDict){0},NULL);
	pensarNode_print(node);

	pensarNode_print(errors.farNode );
	pensarNode_print(errors.lastNode);
	pensarNode_free(errors.farNode ,.doDec=1);
	pensarNode_free(errors.lastNode,.doDec=1);
	pensarNode_free(node,.doDec=1);
	pensarParser_free(pp);
	pensar_freeFileData(parseData,.doDec=1);
	pensar_freeFileData(inData,.doDec=1);
	return 0;
}
