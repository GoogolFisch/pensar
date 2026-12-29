# A SLR parser written in C
To run this do `gcc ./build.c && ./a.out` then you will have `./boot` \
Options are:`release`, `test`, `all`, `example`

## How to use
```c
// You get FileData
PensarFileData* parseData = pensar_getFileData("./gram.gr");
// parseData = pensar_getFileData("./gram.gr",.useRaw = 1);

// Say you use the FileData
pensar_freeFileData(parseData,.doDec=-1);

// create a parser and populate the parser
PensarParser *pp = pensarParser_fromFile(parseData);
pensarParser_populate(pp);

// fetch user input
PensarFileData* inData = pensar_getFileData("./input.txt");
pensarParser_free(inData,.doDec=-1);

// parse the FileData, with or without error-info.
PensarExecuteInfo errors = (PensarExecteInfo){0};
PensarDictElement arr[] = (PensarDictElement){{.key="S",.func=nodePrint}};
PensarNode* node = pensarExecute_parseData(pp,inData,(PensarDict){.length=1,.list=arr},&errors);
void nodePrint(PensarNode *node){...}

// to show
pensarNode_print(node);

// now to freeing
pensarNode_free(node,.doDec=1);
pensarparser_free(pp);
pensar_freeFileData(parseData,.doDec=1);
pensar_freeFileData(inData,.doDec=1);
```

## How to grammer
```
// use _ with only one starting symbol.
_ = S

// then you can
S = L S R | M
L = L l
R = R r
L = lend
R = rend

// for terminals you can use:
M = /c/
l = /a/
r = /b/
lend = /c/
rend = /d/

// but you can also mix
Object = /\{/ ObjectList /\}/
// Warning:
// Regex is not like other regex
// use escape any special character
// and there are not conditionals
```
