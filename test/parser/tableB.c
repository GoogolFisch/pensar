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
	//PensarFileData* parseData = pensar_getFileData("_ = S\nS = /a/ /a/ S /b/\nS =\nS = /a/ S",.useRaw = 1);
	PensarFileData* parseData = pensar_getFileData("_ = S\nS = /a/",.useRaw = 1);
	pensar_freeFileData(parseData,.doDec=-1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	//
	struct PensarTable *table = pensarTable_deriveAll(pp);
	pensarParser_free(pp,.doDec=-1);
	pensarTable_free(table,.doDec=-1);
	///
	if(argc > 1){
		printf("%ld\n",table->length);
		for(size_t over = 0;over < table->length;over++){
			print_pte(&(table->list[over]));
		}
		
	}
	//
	pensarTable_free(table,.doDec=1);
	pensarParser_free(pp,.doDec=1);
	pensar_freeFileData(parseData,.doDec = 1);
	//
	return 0;
}
