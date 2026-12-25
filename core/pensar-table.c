#ifndef PENSAR_TABLE_C_
#define PENSAR_TABLE_C_


static void pensarAction_appendRule(struct PensarActionRow *par,PensarSlice action,ssize_t shift);



PensarSlice pensarTableR_getCurrent(struct PensarTableRule *ptr){
	if(ptr      == NULL)return (PensarSlice){0};
	if(ptr->ref == NULL)return (PensarSlice){0};
	if(ptr->position >= ptr->ref->length){
		return (PensarSlice){0};
	}
	struct PensarParserElement ppe = ptr->ref->rules[ptr->position];
	if(ppe.regex){
		return (PensarSlice){.length = 0,.offset = 0,.data=(void*)ppe.regex};
	}
	return ppe.rule;
}
char pensarTableR_equals(struct PensarTableRule *ptr,struct PensarTableRule *comp){
	if(ptr  == NULL)return 0;
	if(comp == NULL)return 0;
	if(ptr->position != comp->position)return 0;
	if(ptr->ref      == comp->ref     )return 1;
	return 0;
}
struct PensarTableRule pensarTableR_consume(struct PensarTableRule *ptr,PensarSlice next){
	if(ptr == NULL)return (struct PensarTableRule){0};
	PensarSlice current = pensarTableR_getCurrent(ptr);
	if(current.data == NULL || !pensarSlice_equals(current,next)){
		return (struct PensarTableRule){0};
	}
	struct PensarTableRule newRule = *ptr;
	newRule.position++;
	return newRule;
}
//void pensarTableR_freeList(struct PensarTableRule *rules,size_t length){
//}

char pensarTableE_equals(struct PensarTableEntry *base,struct PensarTableEntry *compear){
	// assert, that the rule-list is a ordered-set
	if(base->length != compear->length)return 0;
	if(base->rules  == compear->rules )return 1;
	struct PensarTableRule *basePtr,*checkPtr;
	for(size_t over = 0;over < compear->length;over++){
		basePtr = &(base->rules[over]);
		char insideOf = 0;
		for(size_t check = 0;check < compear->length;check++){
			checkPtr = &(compear->rules[over]);
			if(pensarTableR_equals(basePtr,checkPtr)){
				insideOf = 1;
				break;
			}
		}
		if(!insideOf)return 0;
	}
	return 1;
}
static void pensarAction_appendRule(struct PensarActionRow *par,PensarSlice action,ssize_t shift){
	if(par->length >= par->capacity){
		if(par->capacity == 0)par->capacity = 4;
		par->capacity *= 2;
		par->lookup = realloc(par->lookup,sizeof(struct PensarActionElement) * par->capacity);
	}
	par->lookup[par->length] = (struct PensarActionElement){
		.name = action,
		.shiftRule = shift,
	};
	par->length++;
}
char pensarTableE_findInsideEntry(struct PensarTable *baseList,
		struct PensarTableEntry *other){
	size_t fromIndex = other->fromAction.shiftRule;
	for(size_t over = 0;over < baseList->length;over++){
		if(pensarTableE_equals(&(baseList->list[over]),other)){
			// shift to is `over`
			// org state is in other.fromAction.shift
			// org variable is in other.fromAction.name
			pensarAction_appendRule(
					&(baseList->list[fromIndex].actions),
					other->fromAction.name,
					over);
			return 1;
		}
	}
	if(other->fromAction.name.data != NULL){
		pensarAction_appendRule(
				&(baseList->list[fromIndex].actions),
				other->fromAction.name,
				baseList->length);
	}
	return 0;
}
static char pensarTableE__findInsideRules(
		struct PensarTableRule *newEntry,
		struct PensarTableRule *other,
		size_t length){
	if(newEntry == NULL)*(int*)newEntry = 0;
	for(size_t over = 0;over < length;over++){
		if(pensarTableR_equals(other,&(newEntry[over])))
			return 1;
	}
	return 0;
}
static struct PensarTableEntry pensarTableR__fillBack(
		struct PensarParser *pars,
		size_t lenEntry,size_t capEntry,
		struct PensarTableRule *newEntry
		){
	for(size_t filler = 0;filler < lenEntry;filler++){
		PensarSlice baseName = pensarTableR_getCurrent(&(newEntry[filler]));
		for(size_t finder = 0;finder < pars->length;finder++){
			PensarSlice name = pars->lines[finder].fnName;
			if(!pensarSlice_equals(name,baseName))continue;
			struct PensarTableRule newRule = (struct PensarTableRule){
				.position = 0,
				.ref = &(pars->lines[finder]),
			};
			if(pensarTableE__findInsideRules(newEntry,&newRule,lenEntry)){
				printf(" collision!\n");
				continue;
			}
			if(lenEntry >= capEntry){
				capEntry *= 2;
				newEntry = realloc(newEntry,sizeof(struct PensarTableRule) * capEntry);
			}
			newEntry[lenEntry] = newRule;
			lenEntry++;
		}
	}
	return (struct PensarTableEntry){
		.length = lenEntry,
		.rules  = newEntry,
	};
}
static struct PensarTableEntry pensarTableE__newRuleList(
		struct PensarParser *pars,
		struct PensarTableEntry *pte,
		PensarSlice ruleName){
	size_t lenEntry =  0;
	size_t capEntry = 16;
	struct PensarTableRule *newEntry = malloc(sizeof(struct PensarTableRule) * capEntry);
	for(size_t keeper = 0;keeper < pte->length;keeper++){
		struct PensarTableRule newRule = pensarTableR_consume(&(pte->rules[keeper]),ruleName);
		if(newRule.ref == NULL)continue;
		if(lenEntry >= capEntry){
			capEntry *= 2;
			newEntry = realloc(newEntry,sizeof(struct PensarTableRule) * capEntry);
		}
		newEntry[lenEntry] = newRule;
		lenEntry++;
	}
	return pensarTableR__fillBack(pars,lenEntry,capEntry,newEntry);
}
char pensarTableSlice__equals(PensarSlice base,PensarSlice compear){
	if(base   .length > 0)return pensarSlice_equals(base,compear);
	if(compear.length != 0)return 0;
	struct PensarRegex *baseReg = (void*)(base   .data);
	struct PensarRegex *compReg = (void*)(compear.data);
	return pensarRegex_equals(baseReg,compReg);
}
static size_t pensarActionE__findOfRule(struct PensarParser *pars,struct PensarTableRule *penRule){
	size_t parsRule = 0;
	PensarLocation la,lb;
	for(parsRule = 0;parsRule < pars->length;parsRule++){
		la = pars->lines[parsRule].loc;
		lb = penRule->ref->loc;
		if(la.idx != lb.idx)continue;
		if(la.endIdx != lb.endIdx)continue;
		break;
	}
	return parsRule;
}
void pensarTableE_next(struct PensarParser *pars,struct PensarTableEntry *pte,
		size_t currentIndex,
		/*OUTPUT*/ struct PensarTable *penTab){
	PensarSlice *checkList = malloc(sizeof(PensarSlice) * pte->length);
	size_t lenCheck  = 0;
	for(size_t over = 0;over < pte->length;over++){
		struct PensarTableRule *penRule = &(pte->rules[over]);
		PensarSlice ruleName = pensarTableR_getCurrent(penRule);
		if(ruleName.data == NULL){
			pensarAction_appendRule(&(pte->actions),
					(PensarSlice){.data=NULL,.length=0,.offset=0},
					pensarActionE__findOfRule(pars,penRule));
			continue;
		}
		char wasInside = 0;
		for(size_t checker = 0;checker < lenCheck;checker++){
			if(pensarTableSlice__equals(ruleName,checkList[checker])){
				printf("(2026-12-16T13:20:31) %ld ",ruleName.length);
				pensarSlice_print(ruleName);
				wasInside = 1;
				break;
			}
		}
		if(wasInside)continue;
		checkList[lenCheck] = ruleName;
		lenCheck++;
		struct PensarTableEntry newTable = pensarTableE__newRuleList(pars,pte,ruleName);
		newTable.fromAction = (struct PensarActionElement){
			.name = ruleName,
			.shiftRule = currentIndex,
		};
		// Now make the change!
		if(penTab->length >= penTab->capacity){
			penTab->capacity *= 2;
			size_t newSize = sizeof(struct PensarTableEntry) * penTab->capacity;
			penTab->list = realloc(penTab->list,newSize);
		}
		penTab->list[penTab->length] = newTable;
		penTab->length++;
	}
	free(checkList);
}

struct PensarTable *pensarTable_deriveAll(struct PensarParser *pars){
	struct PensarTable buffer = (struct PensarTable){
		.refCount =  0,
		.length   =  0,
		.capacity = 16,
	};
	buffer.list = malloc(sizeof(struct PensarTableEntry) * buffer.capacity);

	// start with the startsymbol!
	PensarFileData *fd = pensar_getFileData("_",.useRaw=1);
	fd->refCount++;
	size_t initialCap = 16;
	size_t initialLen =  0;
	struct PensarTableRule *initial = malloc(sizeof(struct PensarTableRule) * initialCap);
	initial[0] = (struct PensarTableRule){
		.ref = pensarParser_ruleByName(pars,(PensarSlice){.data = fd,.offset =0,.length =1}),
		.position = 0,
	};
	pensar_freeFileData(fd,.doDec=1);
	initialLen++;

	struct PensarTable *penTab = malloc(sizeof(struct PensarTable));
	penTab->refCount =   0;
	penTab->length   =   0;
	penTab->capacity = 128;
	penTab->list     = malloc(sizeof(struct PensarTableEntry) * penTab->capacity);

	// fill back
	buffer.list[0] = pensarTableR__fillBack(pars,initialLen,initialCap,initial);
	buffer.length++;
	while(buffer.length){
		buffer.length--;
		struct PensarTableEntry newRule = buffer.list[buffer.length];
		// check for duplicate
		if(pensarTableE_findInsideEntry(penTab,&newRule)){
			// free the newRule.
			//pensarTableR_freeList(newRule.rules,newRule.length);
			free(newRule.rules);
			continue;
		}
		if(penTab->length >= penTab->capacity){
			penTab->capacity *= 2;
			size_t newSize = sizeof(struct PensarTableEntry) * penTab->capacity;
			penTab->list = realloc(penTab->list,newSize);
		}
		// find new lists
		pensarTableE_next(pars,&newRule,penTab->length,&buffer);
		penTab->list[penTab->length] = newRule;
		penTab->length++;
	}

	free(buffer.list);
	return penTab;
}

ssize_t pensarTable_free_(struct PensarTable *tab,struct Pensar_free_set settings){
	if(tab == NULL)return 0;
	if(settings.doDec){
		tab->refCount -= settings.doDec;
	}
	if(settings.forceFree){
		tab->refCount = 0;
	}
	if(tab->refCount > 0)
		return tab->refCount;
	for(size_t over = 0;over < tab->length;over++){
		struct PensarTableEntry *pte = &(tab->list[over]);
		struct PensarActionRow *atr = &(pte->actions);
		for(size_t oSub = 0;oSub < atr->length;oSub++){
			PensarSlice ps = atr->lookup[oSub].name;
			if(ps.length == 0){
				//pensarRegex_free(ps.data);
			}else{
				//pensarSlice_free(ps,.doDec=1);
			}
		}
		free(atr->lookup);
		free(pte->rules);
	}
	free(tab->list);
	free(tab);
	return 0;
}



#endif
