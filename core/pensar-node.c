#ifndef PENSAR_NODE_C_
#define PENSAR_NODE_C_
#include"../pensar.h"
#include"./pensar-struct.c"

void pensarNode_print_(PensarNode *node,struct Pensar_print_set settings){
	FILE *fout = settings.outFile;
	if(settings.outFile == NULL)fout = stdout;
	fprintf(fout,"%*.s",settings.indent,"");

	if(node == NULL){
		fprintf(fout,"<(NULL)>");
		if(!settings.noNewline)
			fprintf(fout,"\n");
		return;
	}
	fprintf(fout,"<");
	pensarSlice_print(node->ruleName,.noNewline=1);
	fprintf(fout,",");
	pensarLocation_print(node->loc,.outFile=fout,.noNewline=1);
	for(size_t idx = 0;idx < node->length;idx++){
		PensarNode **childList = node->children;
		fprintf(fout,"\n");
		pensarNode_print(
				childList[idx],
				.outFile=fout,
				.indent=(settings.indent+1),
				.noNewline=1);
	}

	fprintf(fout,">");
	if(!settings.noNewline)
		fprintf(fout,"\n");
}

ssize_t pensarNode_free_(PensarNode *node,struct Pensar_free_set settings){
	if(node == NULL)return 0;
	if(settings.doDec){
		node->refCount -= settings.doDec;
	}
	if(settings.forceFree){
		node->refCount = 0;
	}
	if(node->refCount > 0)
		return node->refCount;

	for(size_t idx = 0;idx < node->length;idx++){
		PensarNode **childList = node->children;
		settings.doDec = 1;
		pensarNode_free_(childList[idx],settings);
	}
	pensarSlice_free(node->ruleName,.doDec=1);
	pensarSlice_free(node->groupName,.doDec=1);
	free(node->children);
	if(!settings.isIndirection)
		free(node);
	return 0;
}

#endif
