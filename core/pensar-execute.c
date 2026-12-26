#ifndef PENSAR_EXECUTE_C_
#define PENSAR_EXECUTE_C_
#include"./pensar-struct.c"
#include"../pensar.h"

#ifndef DEBUG
#define DEBUG(...) printf(__VA_ARGS__)
#endif


static void pensarExecute__appendNode(struct PensarExecute *check,struct PensarExecutePlace pep){
	if(check->length >= check->capacity){
		check->capacity *= 2;
		size_t size = sizeof(struct PensarExecutePlace) * check->capacity;
		check->list = realloc(check->list,size);
	}
	check->list[check->length] = pep;
	check->length++;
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
		DEBUG("(2026-12-26T12:55:21) %ld\n",pae->shiftRule);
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
		if(node != NULL){
			DEBUG("(2026-12-26T13:25:52) Found regex %ld\n",over);
			return (struct PensarExecutePlace){
				.pn = node,
				.rule = pae->shiftRule,
				.reduction = -1,
			};
		}
	}
	return (struct PensarExecutePlace){0};
}

static void pensarExecute__findReduction(struct PensarExecute *check){
	for(size_t index = check->length - 1;index > 0;index--){
		if(check->list[index].reduction != -1)break;
		pensarNode_free(check->list[index].pn);
		check->length = index;
	}
}
static struct PensarExecutePlace pensarExecute__findLastNode(struct PensarExecute *check){
	for(ssize_t index = check->length - 1;index >= 0;index--){
		if(check->list[index].reduction != -1)
			continue;
		return check->list[index];
	}
	return (struct PensarExecutePlace){0,.reduction = -2};
}
static PensarLocation pensarExecute__findLastLoc(struct PensarExecute *check){
	PensarNode *node = pensarExecute__findLastNode(check).pn;
	PensarLocation ploc = (PensarLocation){0,.endIdx = ((size_t)-1) >> 1,.endRow = -1,.endCol = -1};
	if(node != NULL){
		ploc = node->loc;
		ploc.idx = ploc.endIdx;
		ploc.col = ploc.endCol;
		ploc.row = ploc.endRow;
	}
	return ploc;
}
static struct PensarExecutePlace pensarExecute__doReduction(
		struct PensarParser *parso,
		struct PensarExecute *check,
		PensarDict funcTable){
	// TODO
	check->length--;
	size_t currentReduction = check->list[check->length].reduction;
	DEBUG("(2026-12-26T13:39:54) %zu",currentReduction);
	struct PensarParserLine *line = &(parso->lines[currentReduction]);

	PensarNode *pn = malloc(sizeof(PensarNode));
	PensarNode **lower = malloc(sizeof(PensarNode) * line->length);

	ssize_t rightBound = check->length;
	for(ssize_t index = line->length - 1;index >= 0;index--){
		do{
			rightBound--;
		}while(rightBound >= 0 && check->list[rightBound].reduction != -1);
		if(rightBound < 0)break;
		PensarNode *moveNode = check->list[rightBound].pn;
		if(rightBound   < 0)*(int*)NULL = 0;
		if(moveNode == NULL)*(int*)NULL = 0;
		lower[index] = moveNode;
		moveNode->refCount++;
	}
	if(rightBound < 0){
		DEBUG(" Err\n");
		free(pn);
		free(lower);
		return (struct PensarExecutePlace){0,.reduction=-1};
	}
	DEBUG(" Suc\n");
	check->length = rightBound;

	pn->children = lower;
	pn->length = line->length;
	pn->refCount = 0;
	if(line->length > 0){
		pn->loc = pensarLocation_merge(lower[0]->loc,lower[line->length - 1]->loc);
	}else{
		pn->loc = pensarExecute__findLastLoc(check);
	}
	pn->ruleName = line->fnName;
	pn->groupName = line->group;


	pensarSlice_free(pn->ruleName,.doDec=-1);
	pensarSlice_free(pn->groupName,.doDec=-1);
	// do the callback:
	for(size_t over = 0;over < funcTable.length;over++){
		if(!pensarSlice_equalsCstr(funcTable.list[over].key,line->callback))
			continue;
		(funcTable.list[over].func)(pn);
	}
	return (struct PensarExecutePlace){.pn = pn,.reduction=-1};
}
static size_t pensarExecute__afterReduction(
		struct PensarTable *table,
		struct PensarExecute *check,
		struct PensarExecutePlace node){
	size_t currentRule = check->list[check->length - 1].rule;
	struct PensarActionRow *row = &(table->list[currentRule].actions);
	for(size_t over = 0;over < row->length;over++){
		struct PensarActionElement *pae = &(row->lookup[over]);
		if(pensarSlice_equals(node.pn->ruleName,pae->name)){
			return pae->shiftRule;
		}
	}
	*(int*)NULL = 0;
	return (size_t)(-1);
}

PensarNode *pensarExecute_parseData(struct PensarParser *parso,
		PensarFileData *pfd,
		PensarDict funcTable){
	struct PensarTable *table = parso->table;
	// step 1: initialize
	PensarLocation loc = {.endCol=1,.endRow=1};

	struct PensarExecute check = {.capacity = 256};
	check.list = malloc(sizeof(struct PensarExecutePlace) * check.capacity);
	check.list[0] = (struct PensarExecutePlace){.rule = 0,.reduction = -1,.pn=NULL};
	check.length = 1;


	// repeat:
	while(1){
		DEBUG("(2026-12-26T12:47:37) -\n");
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
		pensarExecute__findReduction(&check);
		// - performe reduction
		ssize_t currentReduction = check.list[check.length - 1].reduction;
		node = pensarExecute__doReduction(parso,&check,funcTable);
		struct PensarExecutePlace lastNode = pensarExecute__findLastNode(&check);
		if(lastNode.pn == NULL && currentReduction == 0){
			free(check.list);
			return node.pn;
		}
		if(node.pn == NULL)break;
		// - based on reduction and prev rule jump (if no rule found, it terminated)
		node.rule = pensarExecute__afterReduction(table,&check,node);
		pensarExecute__appendNode(&check,node);
	}
	for(size_t over = 0;over < check.length;over++){
		pensarNode_free(check.list[over].pn);
	}
	free(check.list);
	return NULL;
}




#endif
