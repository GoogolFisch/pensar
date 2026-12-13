#include"../../pensar-compile-unit.c"

int main(){
	struct PensarRegex *regRule;
	PensarLocation loc = {0};
	
	PensarFileData *pfd = pensar_getFileData("a+",.useRaw=1);
	regRule = pensarRegex_fromFileData(pfd,loc);
	PensarFileData *testData = pensar_getFileData("aaa",.useRaw = 1);
	// test match
	PensarNode *node = pensarRegex_parseRegex(regRule,testData,loc);


	// destruct
	pensarRegex_free(regRule);
	pensar_freeFileData(pfd);
	pensar_freeFileData(testData);
	// free the node?
}
