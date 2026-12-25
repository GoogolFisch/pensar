#include"../../pensar-compile-unit.c"


void runtestelm(struct PensarRegex *regRule,PensarFileData *testData,int prit){
	PensarNode *node;
	PensarLocation loc = {0};
	node = pensarRegex_parseRegex(regRule,testData,loc);
	if(prit){
		printf("%s:",testData->data);
		pensarNode_print(node);
	}
	pensarNode_free(node);
	pensar_freeFileData(testData);
}

void runtesting(PensarFileData *pfd,int prit){
	pensar_freeFileData(pfd,.doDec=-1);
	struct PensarRegex *regRule;
	PensarLocation loc = {0};
	if(prit)printf("=== %s\n",pfd->data);

	regRule = pensarRegex_fromFileData(pfd,loc);
	runtestelm(regRule,pensar_getFileData("aaa"    ,.useRaw = 1),prit);
	runtestelm(regRule,pensar_getFileData("aaabbbb",.useRaw = 1),prit);
	runtestelm(regRule,pensar_getFileData(""       ,.useRaw = 1),prit);
	runtestelm(regRule,pensar_getFileData("01235"  ,.useRaw = 1),prit);
	runtestelm(regRule,pensar_getFileData("13a"    ,.useRaw = 1),prit);
	runtestelm(regRule,pensar_getFileData("b12"    ,.useRaw = 1),prit);

	// destruct
	pensarRegex_free(regRule);
	pensar_freeFileData(pfd,.doDec=1);
}


int main(int argc,char **argv){
	argv = argv;
	
	runtesting(pensar_getFileData("a+b?"  ,.useRaw=1),argc > 1);
	runtesting(pensar_getFileData("[0-9]+",.useRaw=1),argc > 1);
	runtesting(pensar_getFileData("[^b]"  ,.useRaw=1),argc > 1);
	return 0;
}
