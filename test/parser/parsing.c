#include"../../pensar-compile-unit.c"




int main(int argc,char **argv){
	argv = argv;
	PensarFileData* parseData = pensar_getFileData("_ = /a/",.useRaw = 1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	pensarParser_free(pp);
	pensar_freeFileData(parseData);
	return 0;
}
