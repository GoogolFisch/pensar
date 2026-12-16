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
	PensarFileData* parseData = pensar_getFileData("_ = S -> print\nS = /a/ S /b/\nS =",.useRaw = 1);
	PensarParser *pp = pensarParser_fromFile(parseData);
	//
	struct PensarTable *table = pensarTable_deriveAll(pp);
	if(argc > 1){
		printf("%ld\n",table->length);
		for(size_t over = 0;over < table->length;over++){
			print_pte(&(table->list[over]));
		}
		
	}
	//
	pensarParser_free(pp);
	pensar_freeFileData(parseData);
	//
	return 0;
}
