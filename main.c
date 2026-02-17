#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include "../Challenge2/xorHelper.c"


#define ENGLISH_CHARACTER_COUNT 26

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

uint8_t* createSingleByteHexString(uint8_t x,int rawStringToBreakLength){
    uint8_t* result = malloc((size_t)rawStringToBreakLength);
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

size_t MAX_BYTE_SYMBOLS = 256;

int main(int argc, char* argv[]){

    double* englishFrequency = calloc(MAX_BYTE_SYMBOLS, sizeof(double));
    englishFrequency['a'] = 0.08167;
    englishFrequency['b'] = 0.01492;
    englishFrequency['c'] = 0.02782;
    englishFrequency['d'] = 0.04253;
    englishFrequency['e'] = 0.12702;
    englishFrequency['f'] = 0.02228;
    englishFrequency['g'] = 0.02015;
    englishFrequency['h'] = 0.06094;
    englishFrequency['i'] = 0.06966;
    englishFrequency['j'] = 0.00153;
    englishFrequency['k'] = 0.00772;
    englishFrequency['l'] = 0.04025;
    englishFrequency['m'] = 0.02406;
    englishFrequency['n'] = 0.06749;
    englishFrequency['o'] = 0.07507;
    englishFrequency['p'] = 0.01929;
    englishFrequency['q'] = 0.00095;
    englishFrequency['r'] = 0.05987;
    englishFrequency['s'] = 0.06327;
    englishFrequency['t'] = 0.09056;
    englishFrequency['u'] = 0.02758;
    englishFrequency['v'] = 0.00978;
    englishFrequency['w'] = 0.02360;
    englishFrequency['x'] = 0.00150;
    englishFrequency['y'] = 0.01974;
    englishFrequency['z'] = 0.00074;
    englishFrequency[' '] = 0.18200;
    testEnglishFrequency(englishFrequency);
    /*englishFrequency['a']=0.0812;
    englishFrequency['b']=0.0149;
    englishFrequency['c']=0.0271;
    englishFrequency['d']=0.0432;
    englishFrequency['e']=0.1202;
    englishFrequency['f']=0.023;
    englishFrequency['g']=0.0203;
    englishFrequency['h']=0.0592;
    englishFrequency['i']=0.0731;
    englishFrequency['j']=0.001;
    englishFrequency['k']=0.0069;
    englishFrequency['l']=0.0398;
    englishFrequency['m']=0.0261;
    englishFrequency['n']=0.0695;
    englishFrequency['o']=0.0768;
    englishFrequency['p']=0.0182;
    englishFrequency['q']=0.0011;
    englishFrequency['r']=0.0602;
    englishFrequency['s']=0.0628;
    englishFrequency['t']=0.091;
    englishFrequency['u']=0.0288;
    englishFrequency['v']=0.0111;
    englishFrequency['w']=0.0209;
    englishFrequency['x']=0.0017;
    englishFrequency['y']=0.0211;
    englishFrequency['z']=0.0007;*/

    if(argc < 2){
        printf("Must pass one argument\n");
        exit(EXIT_SUCCESS);
    }

    /*uint8_t* hexStringToBreak = argv[1];
    size_t hexStringToBreakLength = 0;
    for(int i =0;hexStringToBreak[i] != '\0'; i++){
        hexStringToBreakLength++;
    }
    
    double selectedTotalDiff = INFINITY;
    int xorByte = 0;
    for(int x=0;x<256;x++){
        uint8_t* singleByteString = createSingleByteHexString(x, hexStringToBreakLength/2);
        uint8_t* rawXoredString = calloc((hexStringToBreakLength/2)+1,sizeof(uint8_t));
        if (singleByteString == NULL || rawXoredString == NULL) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }
        xorAgainstEncodedString(hexStringToBreak,singleByteString, &rawXoredString);


        int* characterCount = calloc(MAX_BYTE_SYMBOLS, sizeof(int));
        for(int i =0;i<hexStringToBreakLength/2;i++){
            characterCount[(unsigned char)rawXoredString[i]]++;
        }

        double currentTotalDiff = 0;
        for(int i=0;i<MAX_BYTE_SYMBOLS;i++){
            //char englishCharacter = englishCharacters[i];
            double diff = fabs(((double)characterCount[i]/(hexStringToBreakLength/2)) - englishFrequency[i]);
            currentTotalDiff+=diff;
        }
        if(currentTotalDiff<selectedTotalDiff){
            selectedTotalDiff = currentTotalDiff;
            xorByte = x;
        }
        free(rawXoredString);
        free(singleByteString);
        free(characterCount);
    }
    free(englishFrequency);
    printf("selectedTotalDiff: %f\n",selectedTotalDiff);
    printf("xorByte: %i\n",xorByte);
    uint8_t* singleByteString = createSingleByteHexString(xorByte, hexStringToBreakLength/2);
    uint8_t* rawResultString = malloc(hexStringToBreakLength/2);
    xorAgainstEncodedString(hexStringToBreak,singleByteString, &rawResultString);
    printf("rawResultString: %s\n", rawResultString);*/
    return 0;
}