#include"../../pensar-compile-unit.c"




int main(int argc,char **argv){
	argv = argv;
	PensarFileData* parseData = pensar_getFileData("_ = S -> print\nS = /a/ S /b/\nS =",.useRaw = 1);
	pensar_freeFileData(parseData,.doDec=-1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	if(argc > 1){
		pensarParser_print(pp);
	}
	PensarFileData* inData = pensar_getFileData("aabb",.useRaw = 1);
	pensarParser_populate(pp);
	PensarNode* node = pensarExecute_parseData(pp,inData,(PensarDict){0},NULL);
	if(argc > 1)
		pensarNode_print(node);

	pensarNode_free(node,.doDec=1);
	pensarParser_free(pp);
	pensar_freeFileData(parseData,.doDec=1);
	pensar_freeFileData(inData,.doDec=1);
	return 0;
}
