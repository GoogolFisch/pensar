#include"../../pensar-compile-unit.c"

void print_pte(struct PensarTableEntry *pte){
	printf(" %ld <",pte->length);

	for(size_t over = 0;over < pte->length;over++){
		printf("%ld ",pte->rules[over].position);
	}
	printf(">\n");
}

int main(int argc,char **argv){
	argv = argv;
	//
	PensarFileData* parseData = pensar_getFileData("_ = /a/ ?\r\n\n//\n\n",.useRaw = 1);
	pensar_freeFileData(parseData,.doDec=-1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	//
	if(argc > 1){
		pensarParser_print(pp);
	}
	//
	pensarParser_free(pp,.doDec=1);
	pensar_freeFileData(parseData,.doDec = 1);
	//
	return 0;
}
