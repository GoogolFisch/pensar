#include<unistd.h>
#include"../../pensar-compile-unit.c"

void changeDir(char *path){
	char cwd[2048];
	ssize_t offset = 0;
	while((cwd[offset] = path[offset]))offset++;
	for(;offset > 0;offset--){
		if(cwd[offset] == '/'){
			cwd[offset+1] = 0;
			break;
		}
	}

	if(chdir(cwd)){
		printf("-");
	}
}

int main(int argc,char **argv){
	changeDir(argv[0]);
	PensarFileData* parseData = pensar_getFileData("./gram.gr");
	pensar_freeFileData(parseData,.doDec=-1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	if(argc > 1){
		pensarParser_print(pp);
	}
	PensarFileData* inData = pensar_getFileData("1+2*(3+4)",.useRaw = 1);
	pensar_freeFileData(inData,.doDec=-1);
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
