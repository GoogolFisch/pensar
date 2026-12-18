#include"../../pensar-compile-unit.c"




int main(int argc,char **argv){
	argv = argv;
	PensarFileData* parseData = pensar_getFileData("_ = S -> print\nS = /a/ S /b/\nS =",.useRaw = 1);
	pensar_freeFileData(parseData,.doDec=-1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	if(argc > 1){
		pensarParser_print(pp);
	}
	pensarParser_free(pp);
	pensar_freeFileData(parseData,.doDec=1);
	return 0;
}
