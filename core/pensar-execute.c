#ifndef PENSAR_EXECUTE_C_
#define PENSAR_EXECUTE_C_
#include"./pensar-struct.c"
#include"../pensar.h"


static void pensarExecute__appendNode(struct PensarExecute *check,struct PensarExecutePlace pep){
	if(check->length >= check->capacity){
		check->capacity *= 2;
		size_t size = sizeof(struct PensarExecutePlace) * check->capacity;
		check->list = realloc(check->list,size);
	}
	check->list[check->length] = pep;
}
static int pensarExecute__appendReduction(struct PensarTable *table,struct PensarExecute *check){
	if(table->length    <= 0)*(int*)NULL = 0;
	if(check->length    <= 0)*(int*)NULL = 0;
	size_t currentRule = check->list[check->length - 1].rule;
	if(currentRule >= table->length)*(int*)NULL = 0;

	struct PensarActionRow *row = &(table->list[currentRule].actions);
	int found = 0;
	for(size_t over = 0;over < row->length;over++){
		struct PensarActionElement *pae = &(row->lookup[over]);
		if(pae->name.data != NULL)
			continue;
		found++;
		pensarExecute__appendNode(check,
				(struct PensarExecutePlace){
				.pn = NULL,
				.reduction = pae->shiftRule,
				.rule = currentRule,
				});
	}
	return found;
}

// NULL for error
static struct PensarExecutePlace pensarExecute__parseRegex(
		struct PensarTable *table,
		struct PensarExecute *check,
		PensarFileData *pfd,
		PensarLocation loc){
	if(table->length    <= 0)*(int*)NULL = 0;
	if(check->length    <= 0)*(int*)NULL = 0;
	size_t currentRule = check->list[check->length - 1].rule;
	if(currentRule >= table->length)*(int*)NULL = 0;

	struct PensarActionRow *row = &(table->list[currentRule].actions);
	for(size_t over = 0;over < row->length;over++){
		struct PensarActionElement *pae = &(row->lookup[over]);
		if(pae->name.data == NULL) continue;
		if(pae->name.length  != 0) continue;
		PensarNode *node = pensarRegex_parseRegex((void*)(pae->name.data),pfd,loc);
		if(node != NULL)
			return (struct PensarExecutePlace){
				.pn = node,
				.rule = pae->shiftRule,
				.reduction = -1,
			};
	}
	return (struct PensarExecutePlace){0};
}

static struct PensarExecutePlace pensarExecute__goReduction(
		struct PensarTable *table,
		struct PensarExecute *check,
		void *funcTable){
	// TODO
	return (struct PensarExecutePlace){0};
}

PensarNode *pensarExecute_parseData(struct PensarTable *table,PensarFileData *pfd,void *funcTable){
	// step 1: initialize
	PensarLocation loc = {.endCol=1,.endRow=1};

	struct PensarExecute check = {.capacity = 256};
	check.list = malloc(sizeof(struct PensarExecutePlace) * check.capacity);
	check.list[0] = (struct PensarExecutePlace){.rule = 0,.reduction = -1,.pn=NULL};


	// repeat:
	while(1){
		// - Find if reduction (if yes, note it)
		pensarExecute__appendReduction(table,&check);
		// - Find working regex rule
		struct PensarExecutePlace node = pensarExecute__parseRegex(table,&check,pfd,loc);
		if(node.pn){
			pensarExecute__appendNode(&check,node);
			loc = node.pn->loc;
			continue;
		}
		// - goback to last reduction. (if no found, error out)
		// - performe reduction
		node = pensarExecute__goReduction(table,&check,funcTable);
		if(check.length == 0){
			free(check.list);
			return node.pn;
		}
		if(node.pn == NULL)break;
		// - based on reduction and prev rule jump (if no rule found, it terminated)
		// TODO
		break;
	}
	free(check.list);
	return NULL;
}




#endif
