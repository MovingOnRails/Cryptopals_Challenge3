#include "main.c"

int main(int argc, char* argv[]){

    if(argc < 2){
        printf("Must pass one argument\n");
        exit(EXIT_SUCCESS);
    }

    uint8_t* hexStringToBreak = argv[1];
    size_t hexStringToBreakLength = strlen(argv[1]);
    int rawStringToBreakLength = hexStringToBreakLength/2;

    uint8_t* rawStringToBreak = calloc(rawStringToBreakLength+1, sizeof(uint8_t));
    hexStringToRawString(hexStringToBreak, rawStringToBreak);
    
    int xorByte = singleByteXOR_getMostProbableRawByte_fromRaw(rawStringToBreak, rawStringToBreakLength);
    printf("xorByte: %i char: %c\n",xorByte);
    uint8_t* singleByteRawString = createSingleByteRawString(xorByte, rawStringToBreakLength);
    uint8_t* rawResultString = calloc((rawStringToBreakLength)+1, sizeof(uint8_t));
    xorAgainstEncodedString_rawStrings(rawStringToBreak,singleByteRawString, rawResultString, rawStringToBreakLength);
    printf("rawResultString: %s\n", rawResultString);
    free(rawStringToBreak);
    free(rawResultString);
    return 0;
}