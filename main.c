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

// http://www.data-compression.com/english.html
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

// XORs the input buffer with a single byte key
static void xorWithByte(uint8_t* input, uint8_t* output, int len, uint8_t key) {
    for (int i = 0; i < len; i++) {
        output[i] = input[i] ^ key;
    }
}

// Compute chi-squared score for a candidate decrypted buffer
static double chiSquaredScore(uint8_t* buffer, int len) {
    int counts[256] = {0};
    for (int i = 0; i < len; i++) {
        uint8_t c = buffer[i];
        // Normalize uppercase to lowercase for scoring
        if (c >= 'A' && c <= 'Z') c += 32;
        counts[c]++;
    }

    double score = 0.0;
    for (int i = 0; i < 256; i++) {
        double observed = (double)counts[i];
        double expected = englishFrequency[i] * len;
        double diff = observed - expected;

        // Heavily penalize non-printable characters
        if (i < 32 || i > 126) {
            score += diff * diff * 10.0; // multiply penalty
        } else {
            score += diff * diff / (expected + 1e-6); // chi-squared
        }
    }
    return score;
}

// Main function: returns most probable XOR byte
char singleByteXOR_getMostProbableRawByte_fromRaw(uint8_t* rawStringToBreak, int rawStringToBreakLength) {

    englishFrequency['a']=7.52766;
    englishFrequency['e']=7.0925;
    englishFrequency['o']=5.17;
    englishFrequency['r']=4.96032;
    englishFrequency['i']=4.69732;
    englishFrequency['s']=4.61079;
    englishFrequency['n']=4.56899;
    englishFrequency['1']=4.35053;
    englishFrequency['t']=3.87388;
    englishFrequency['l']=3.77728;
    englishFrequency['2']=3.12312;
    englishFrequency['m']=2.99913;
    englishFrequency['d']=2.76401;
    englishFrequency['0']=2.74381;
    englishFrequency['c']=2.57276;
    englishFrequency['p']=2.45578;
    englishFrequency['3']=2.43339;
    englishFrequency['h']=2.41319;
    englishFrequency['b']=2.29145;
    englishFrequency['u']=2.10191;
    englishFrequency['k']=1.96828;
    englishFrequency['4']=1.94265;
    englishFrequency['5']=1.88577;
    englishFrequency['g']=1.85331;
    englishFrequency['9']=1.79558;
    englishFrequency['6']=1.75647;
    englishFrequency['8']=1.66225;
    englishFrequency['7']=1.621;
    englishFrequency['y']=1.52483;
    englishFrequency['f']=1.2476;
    englishFrequency['w']=1.24492;
    englishFrequency['j']=0.836677;
    englishFrequency['v']=0.833626;
    englishFrequency['z']=0.632558;
    englishFrequency['x']=0.573305;
    englishFrequency['q']=0.346119;
    englishFrequency['A']=0.130466;
    englishFrequency['S']=0.108132;
    englishFrequency['E']=0.0970865;
    englishFrequency['R']=0.08476;
    englishFrequency['B']=0.0806715;
    englishFrequency['T']=0.0801223;
    englishFrequency['M']=0.0782306;
    englishFrequency['L']=0.0775594;
    englishFrequency['N']=0.0748134;
    englishFrequency['P']=0.073715;
    englishFrequency['O']=0.0729217;
    englishFrequency['I']=0.070908;
    englishFrequency['D']=0.0698096;
    englishFrequency['C']=0.0660872;
    englishFrequency['H']=0.0544319;
    englishFrequency['G']=0.0497332;
    englishFrequency['K']=0.0460719;
    englishFrequency['F']=0.0417393;
    englishFrequency['J']=0.0363083;
    englishFrequency['U']=0.0350268;
    englishFrequency['W']=0.0320367;
    englishFrequency['.']=0.0316706;
    englishFrequency['!']=0.0306942;
    englishFrequency['Y']=0.0255073;
    englishFrequency['*']=0.0241648;
    englishFrequency['@']=0.0238597;
    englishFrequency['V']=0.0235546;
    englishFrequency['-']=0.0197712;
    englishFrequency['Z']=0.0170252;
    englishFrequency['Q']=0.0147064;
    englishFrequency['X']=0.0142182;
    englishFrequency['_']=0.0122655;
    englishFrequency['$']=0.00970255;
    englishFrequency['#']=0.00854313;
    englishFrequency[',']=0.00323418;
    englishFrequency['/']=0.00311214;
    englishFrequency['+']=0.00231885;
    englishFrequency['?']=0.00207476;
    englishFrequency[';']=0.00207476;
    englishFrequency['^']=0.00195272;
    englishFrequency['5']=0.00189169;
    englishFrequency['%']=0.00170863;
    englishFrequency['~']=0.00152556;
    englishFrequency['=']=0.00140351;
    englishFrequency['&']=0.00134249;
    englishFrequency['`']=0.00115942;
    englishFrequency['\\']=0.00115942;
    englishFrequency[')']=0.00115942;
    englishFrequency[']']=0.0010984;
    englishFrequency['[']=0.0010984;
    englishFrequency[':']=0.000549201;
    englishFrequency['<']=0.000427156;
    englishFrequency['(']=0.000427156;
    englishFrequency['>']=0.000183067;
    englishFrequency['\"']=0.000183067;
    englishFrequency['|']=0.000122045;
    englishFrequency['\'']=0.000122045;
    englishFrequency['{']=0.000122045;
    englishFrequency['}']=6.10223e-0;

    for(int i=0;i<256;i++){
        englishFrequency[i] = englishFrequency[i]/100;
    }

    double bestScore = INFINITY;
    uint8_t bestByte = 0;

    uint8_t* decrypted = calloc(rawStringToBreakLength, sizeof(uint8_t));
    if (!decrypted) {
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }

    for (int keyCandidate = 0; keyCandidate <= 255; keyCandidate++) {
        xorWithByte(rawStringToBreak, decrypted, rawStringToBreakLength, (uint8_t)keyCandidate);
        double score = chiSquaredScore(decrypted, rawStringToBreakLength);
        if (score < bestScore) {
            bestScore = score;
            bestByte = keyCandidate;
        }
    }

    free(decrypted);
    //printf("Using chi squared\n");
    return bestByte;
}

// https://reusablesec.blogspot.com/2009/05/character-frequency-analysis-info.html
/*char singleByteXOR_getMostProbableRawByte_fromRaw(uint8_t* rawStringToBreak, int rawStringToBreakLength){
    
    englishFrequency['a']=7.52766;
    englishFrequency['e']=7.0925;
    englishFrequency['o']=5.17;
    englishFrequency['r']=4.96032;
    englishFrequency['i']=4.69732;
    englishFrequency['s']=4.61079;
    englishFrequency['n']=4.56899;
    englishFrequency['1']=4.35053;
    englishFrequency['t']=3.87388;
    englishFrequency['l']=3.77728;
    englishFrequency['2']=3.12312;
    englishFrequency['m']=2.99913;
    englishFrequency['d']=2.76401;
    englishFrequency['0']=2.74381;
    englishFrequency['c']=2.57276;
    englishFrequency['p']=2.45578;
    englishFrequency['3']=2.43339;
    englishFrequency['h']=2.41319;
    englishFrequency['b']=2.29145;
    englishFrequency['u']=2.10191;
    englishFrequency['k']=1.96828;
    englishFrequency['4']=1.94265;
    englishFrequency['5']=1.88577;
    englishFrequency['g']=1.85331;
    englishFrequency['9']=1.79558;
    englishFrequency['6']=1.75647;
    englishFrequency['8']=1.66225;
    englishFrequency['7']=1.621;
    englishFrequency['y']=1.52483;
    englishFrequency['f']=1.2476;
    englishFrequency['w']=1.24492;
    englishFrequency['j']=0.836677;
    englishFrequency['v']=0.833626;
    englishFrequency['z']=0.632558;
    englishFrequency['x']=0.573305;
    englishFrequency['q']=0.346119;
    englishFrequency['A']=0.130466;
    englishFrequency['S']=0.108132;
    englishFrequency['E']=0.0970865;
    englishFrequency['R']=0.08476;
    englishFrequency['B']=0.0806715;
    englishFrequency['T']=0.0801223;
    englishFrequency['M']=0.0782306;
    englishFrequency['L']=0.0775594;
    englishFrequency['N']=0.0748134;
    englishFrequency['P']=0.073715;
    englishFrequency['O']=0.0729217;
    englishFrequency['I']=0.070908;
    englishFrequency['D']=0.0698096;
    englishFrequency['C']=0.0660872;
    englishFrequency['H']=0.0544319;
    englishFrequency['G']=0.0497332;
    englishFrequency['K']=0.0460719;
    englishFrequency['F']=0.0417393;
    englishFrequency['J']=0.0363083;
    englishFrequency['U']=0.0350268;
    englishFrequency['W']=0.0320367;
    englishFrequency['.']=0.0316706;
    englishFrequency['!']=0.0306942;
    englishFrequency['Y']=0.0255073;
    englishFrequency['*']=0.0241648;
    englishFrequency['@']=0.0238597;
    englishFrequency['V']=0.0235546;
    englishFrequency['-']=0.0197712;
    englishFrequency['Z']=0.0170252;
    englishFrequency['Q']=0.0147064;
    englishFrequency['X']=0.0142182;
    englishFrequency['_']=0.0122655;
    englishFrequency['$']=0.00970255;
    englishFrequency['#']=0.00854313;
    englishFrequency[',']=0.00323418;
    englishFrequency['/']=0.00311214;
    englishFrequency['+']=0.00231885;
    englishFrequency['?']=0.00207476;
    englishFrequency[';']=0.00207476;
    englishFrequency['^']=0.00195272;
    englishFrequency['5']=0.00189169;
    englishFrequency['%']=0.00170863;
    englishFrequency['~']=0.00152556;
    englishFrequency['=']=0.00140351;
    englishFrequency['&']=0.00134249;
    englishFrequency['`']=0.00115942;
    englishFrequency['\\']=0.00115942;
    englishFrequency[')']=0.00115942;
    englishFrequency[']']=0.0010984;
    englishFrequency['[']=0.0010984;
    englishFrequency[':']=0.000549201;
    englishFrequency['<']=0.000427156;
    englishFrequency['(']=0.000427156;
    englishFrequency['>']=0.000183067;
    englishFrequency['\"']=0.000183067;
    englishFrequency['|']=0.000122045;
    englishFrequency['\'']=0.000122045;
    englishFrequency['{']=0.000122045;
    englishFrequency['}']=6.10223e-0;

    for(int i=0;i<256;i++){
        englishFrequency[i] = englishFrequency[i]/100;
    }

    double selectedScore = INFINITY;
    int xorByte = 0;
    for(int x=0;x<256;x++){
        uint8_t* singleByteRawString = createSingleByteRawString(x, rawStringToBreakLength);
        uint8_t* rawXoredString = calloc(rawStringToBreakLength+1,sizeof(uint8_t));
        if (singleByteRawString == NULL || rawXoredString == NULL) {
            perror("malloc failed");
            exit(EXIT_FAILURE);
        }

        xorAgainstEncodedString_rawStrings(rawStringToBreak,singleByteRawString, rawXoredString, rawStringToBreakLength);

        int* characterCount = calloc(MAX_BYTE_SYMBOLS, sizeof(int));
        for(int i =0;i<rawStringToBreakLength;i++){
            uint8_t character = rawXoredString[i];
            characterCount[character]++;
        }

        // MAX_BYTE_SYMBOLS = 256
        double score = 0;
        for(int i=0;i<MAX_BYTE_SYMBOLS;i++){
            double observed = (double)characterCount[i]/(rawStringToBreakLength);
            double diff = 0;
            if(i<32 || i>126){
                diff = observed * 5.0;
            } else {
                diff = fabs(observed - englishFrequency[i]);
            }
            score+=diff;
        }
        if(score<selectedScore){
            selectedScore = score;
            xorByte = x;
        }
        free(rawXoredString);
        free(singleByteRawString);
        free(characterCount);
    }
    return xorByte;
}*/