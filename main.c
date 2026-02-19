#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include "../Challenge2/xorHelper.c"


#define ENGLISH_CHARACTER_COUNT 26

const size_t MAX_BYTE_SYMBOLS = 256;

char englishCharacters[26] = {
    [0]='a',
    [1]='b',
    [2]='c',
    [3]='d',
    [4]='e',
    [5]='f',
    [6]='g',
    [7]='h',
    [8]='i',
    [9]='j',
    [10]='k',
    [11]='l',
    [12]='m',
    [13]='n',
    [14]='o',
    [15]='p',
    [16]='q',
    [17]='r',
    [18]='s',
    [19]='t',
    [20]='u',
    [21]='v',
    [22]='w',
    [23]='x',
    [24]='y',
    [25]='z'
};

/*
double englishFrequency[256] = {
    ['a']=0.0812,
    ['b']=0.0149,
    ['c']=0.0271,
    ['d']=0.0432,
    ['e']=0.1202,
    ['f']=0.023,
    ['g']=0.0203,
    ['h']=0.0592,
    ['i']=0.0731,
    ['j']=0.001,
    ['k']=0.0069,
    ['l']=0.0398,
    ['m']=0.0261,
    ['n']=0.0695,
    ['o']=0.0768,
    ['p']=0.0182,
    ['q']=0.0011,
    ['r']=0.0602,
    ['s']=0.0628,
    ['t']=0.091,
    ['u']=0.0288,
    ['v']=0.0111,
    ['w']=0.0209,
    ['x']=0.0017,
    ['y']=0.0211,
    ['z']=0.0007,
};*/

uint8_t* createSingleByteRawString(uint8_t x,int rawStringToBreakLength){
    uint8_t* result = calloc((size_t)rawStringToBreakLength+1, sizeof(uint8_t));
    for(int i=0;i<rawStringToBreakLength;i++){
        result[i] = x;
    }
    return result;
}

int testEnglishFrequency(double englishFrequency[]){
    double test = 0;
    test+=englishFrequency['a'];
    test+=englishFrequency['b'];
    test+=englishFrequency['c'];
    test+=englishFrequency['d'];
    test+=englishFrequency['e'];
    test+=englishFrequency['f'];
    test+=englishFrequency['g'];
    test+=englishFrequency['h'];
    test+=englishFrequency['i'];
    test+=englishFrequency['j'];
    test+=englishFrequency['k'];
    test+=englishFrequency['l'];
    test+=englishFrequency['m'];
    test+=englishFrequency['n'];
    test+=englishFrequency['o'];
    test+=englishFrequency['p'];
    test+=englishFrequency['q'];
    test+=englishFrequency['r'];
    test+=englishFrequency['s'];
    test+=englishFrequency['t'];
    test+=englishFrequency['u'];
    test+=englishFrequency['v'];
    test+=englishFrequency['w'];
    test+=englishFrequency['x'];
    test+=englishFrequency['y'];
    test+=englishFrequency['z'];
    test+=englishFrequency[' '];
    printf("englishFrequencyTOTAL: %f\n",test);
}

double englishFrequency[256] = {
    ['a']=0.0651738, 
    ['b']=0.0124248, 
    ['c']=0.0217339, 
    ['d']=0.0349835, 
    ['e']=0.1041442, 
    ['f']=0.0197881, 
    ['g']=0.0158610,
    ['h']=0.0492888, 
    ['i']=0.0558094, 
    ['j']=0.0009033, 
    ['k']=0.0050529, 
    ['l']=0.0331490, 
    ['m']=0.0202124, 
    ['n']=0.0564513,
    ['o']=0.0596302, 
    ['p']=0.0137645, 
    ['q']=0.0008606, 
    ['r']=0.0497563, 
    ['s']=0.0515760, 
    ['t']=0.0729357, 
    ['u']=0.0225134,
    ['v']=0.0082903, 
    ['w']=0.0171272, 
    ['x']=0.0013692, 
    ['y']=0.0145984, 
    ['z']=0.0007836, 
    [' ']=0.1918182
};

char singleByteXOR_getMostProbableRawByte(uint8_t* hexStringToBreak){

    size_t hexStringToBreakLength = strlen(hexStringToBreak);
    int rawStringToBreakLength = hexStringToBreakLength/2;

    uint8_t* rawStringToBreak = calloc(rawStringToBreakLength+1, sizeof(uint8_t));
    hexStringToRawString(hexStringToBreak, rawStringToBreak);
    
    double selectedTotalDiff = INFINITY;
    int xorByte = 0;
    for(int x=0;x<256;x++){
        uint8_t* singleByteRawString = createSingleByteRawString(x, hexStringToBreakLength/2);
        uint8_t* rawXoredString = calloc(rawStringToBreakLength+1,sizeof(uint8_t));
        if (singleByteRawString == NULL || rawXoredString == NULL) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }

        xorAgainstEncodedString_rawStrings(rawStringToBreak,singleByteRawString, rawXoredString, rawStringToBreakLength);
        /*printf("--------------x: %c ---------------\n",x);
        for(int i=0;i<rawStringToBreakLength;i++){
            printf("%c",rawXoredString[i]);
        }
        printf("\n");*/
        

        int* characterCount = calloc(MAX_BYTE_SYMBOLS, sizeof(int));
        for(int i =0;i<hexStringToBreakLength/2;i++){
            uint8_t character = rawXoredString[i];
            if( character >= 'A' && character <= 'Z'){
                character = tolower(character);
            }
            characterCount[character]++;
        }
        // Until here it counts the characters appearances correctly
        // Memmory is being modified if I printf 

        double currentTotalDiff = 0;
        for(int i=0;i<MAX_BYTE_SYMBOLS;i++){
            double diff = fabs(((double)characterCount[i]/(hexStringToBreakLength/2)) - englishFrequency[i]);
            currentTotalDiff+=diff;
        }
        if(currentTotalDiff<selectedTotalDiff){
            selectedTotalDiff = currentTotalDiff;
            xorByte = x;
        }
        free(rawXoredString);
        free(singleByteRawString);
        free(characterCount);
    }
    free(rawStringToBreak);
    return xorByte;
}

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
    
    int xorByte = 0;
    /*
    for(int x=0;x<256;x++){
        uint8_t* singleByteRawString = createSingleByteRawString(x, hexStringToBreakLength/2);
        uint8_t* rawXoredString = calloc(rawStringToBreakLength+1,sizeof(uint8_t));
        if (singleByteRawString == NULL || rawXoredString == NULL) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }

        xorAgainstEncodedString_rawStrings(rawStringToBreak,singleByteRawString, rawXoredString, rawStringToBreakLength);
        printf("--------------x: %c ---------------\n",x);
        for(int i=0;i<rawStringToBreakLength;i++){
            printf("%c",rawXoredString[i]);
        }
        printf("\n");
        

        int* characterCount = calloc(MAX_BYTE_SYMBOLS, sizeof(int));
        for(int i =0;i<hexStringToBreakLength/2;i++){
            uint8_t character = rawXoredString[i];
            if( character >= 'A' && character <= 'Z'){
                character = tolower(character);
            }
            characterCount[character]++;
        }
        // Until here it counts the characters appearances correctly
        // Memmory is being modified if I printf 

        double currentTotalDiff = 0;
        for(int i=0;i<MAX_BYTE_SYMBOLS;i++){
            double diff = fabs(((double)characterCount[i]/(hexStringToBreakLength/2)) - englishFrequency[i]);
            currentTotalDiff+=diff;
        }
        if(currentTotalDiff<selectedTotalDiff){
            selectedTotalDiff = currentTotalDiff;
            xorByte = x;
        }
        free(rawXoredString);
        free(singleByteRawString);
        free(characterCount);
    }*/
    xorByte = singleByteXOR_getMostProbableRawByte(hexStringToBreak);
    printf("xorByte: %i\n",xorByte);
    uint8_t* singleByteRawString = createSingleByteRawString(xorByte, rawStringToBreakLength);
    uint8_t* rawResultString = calloc((rawStringToBreakLength)+1, sizeof(uint8_t));
    xorAgainstEncodedString_rawStrings(rawStringToBreak,singleByteRawString, rawResultString, rawStringToBreakLength);
    printf("rawResultString: %s\n", rawResultString);
    free(rawStringToBreak);
    free(rawResultString);
    return 0;
}