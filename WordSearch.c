#include <stdio.h>

typedef struct {
    int x;
    int y;
} Coordinates;

Coordinates exploreDirection(char *puzzle, int pRows, int pCols, int x, int y, short xdir, short ydir, int index, char *word, int wordLen) {
    if (index == wordLen) return (Coordinates){x-xdir, y-ydir};
    
    if (x < 0 || x >= pRows || y < 0 || y >= pCols) return (Coordinates){-1, -1};

    if (*((puzzle + x * pCols) + y) == word[index]) return exploreDirection(puzzle, pRows, pCols, x + xdir, y + ydir, xdir, ydir, index + 1, word, wordLen);

    return (Coordinates){-1, -1};
}

Coordinates explore(char *puzzle, int pRows, int pCols, int x, int y, char *word, int wordLen) {
    if(*((puzzle+x*pCols)+y) != word[0]) return (Coordinates){-1, -1};

    if (wordLen == 1) return (Coordinates){x, y};

    for(int i = -1; i <= 1; i++) {
        for(int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            if (x + i >= 0 && x + i < pRows && y + j >= 0 && y + j < pCols) {
                if(*((puzzle+(x+i)*pCols)+y+j) == word[1]) {
                    Coordinates result = (exploreDirection(puzzle, pRows, pCols, x+i, y+j, i, j, 1, word, wordLen));
                    if (result.x != -1 && result.y != -1) {
                    return result; 
                    }
                }
            }
        }
    }
    return (Coordinates){-1, -1};
}

void wordSearch(char *puzzle, int pRows, int pCols, char *words, int *wordLengths, int allocWordSize, int numWords) {
    for(int i = 0; i < pRows; i++) {
        for(int j = 0; j < pCols; j++) {
            for(int w = 0; w < numWords; w++) {
                char *currentWord = words+(w * allocWordSize);
                if(*((puzzle+i*pCols)+j) == *currentWord) {
                    Coordinates result = explore(puzzle, pRows, pCols, i, j, currentWord, wordLengths[w]);
                    Coordinates notFound = {-1, -1};
                    if (!(result.x == notFound.x && result.y == notFound.y)) {
                        printf("Found word: %s starting at [%d, %d], until [%d, %d]\n", currentWord, i, j, result.x, result.y);
                    }
                }
            }
        }

    }
}

int main() {
    char puzzle[20][20] = {
        {'D','P','Q','B','Q','N','R','I','S','W','E','E','P','L','Z','V','E','Y','P','Q'},
        {'D','U','I','Q','U','L','E','J','U','O','A','S','Q','W','P','Y','L','A','U','F'},
        {'S','T','B','Y','C','V','C','I','Z','W','G','V','W','Z','T','E','X','L','A','N'},
        {'A','M','M','N','V','Q','O','N','J','K','H','W','I','S','W','C','V','J','R','K'},
        {'N','P','M','M','J','Z','G','A','E','B','C','A','S','W','B','C','H','L','Y','G'},
        {'C','R','R','D','Q','P','N','G','J','G','K','Z','G','J','O','T','G','X','B','I'},
        {'T','O','N','A','F','M','I','R','B','Q','L','L','N','N','A','V','M','J','A','G'},
        {'U','P','E','D','I','B','Z','O','Z','R','S','E','T','X','G','G','R','F','T','X'},
        {'A','L','K','W','I','S','E','W','I','R','D','R','C','J','D','L','O','G','T','Y'},
        {'R','G','X','V','R','J','E','T','B','P','O','K','N','T','J','G','Z','L','E','R'},
        {'Y','L','B','Q','S','R','R','H','W','L','Z','W','W','O','D','V','E','X','R','T'},
        {'Y','J','D','Y','T','I','R','A','H','C','T','I','J','T','I','K','K','P','Y','I'},
        {'J','C','I','N','V','I','S','I','B','L','E','L','T','D','X','T','Y','M','Q','F'},
        {'N','R','E','O','L','G','Q','K','H','V','F','I','F','K','B','N','C','F','B','D'},
        {'U','H','E','N','Z','G','Q','R','S','H','X','U','P','R','P','L','V','E','D','L'},
        {'Y','P','J','N','K','A','C','V','D','U','T','N','E','S','E','R','P','O','L','V'},
        {'F','D','N','Q','B','G','B','Z','P','Z','N','Y','F','V','J','V','F','V','B','E'},
        {'E','B','U','O','I','Y','Q','L','H','P','J','P','E','R','M','A','N','E','N','T'},
        {'Q','Q','E','I','J','F','A','T','D','L','D','F','J','D','Q','X','Z','X','L','I'},
        {'C','I','N','T','I','Q','A','P','U','E','S','T','C','H','E','L','T','Y','F','L'}
    };

    char words[15][15] = {
        "ELECTION", "RECOGNIZE", "BATTERY", "PRAISE", "PERMANENT",
        "GROWTH", "NEGLECT", "OLD", "PRESENT", "CONTROL",
        "FAT", "SWEEP", "INVISIBLE", "CHARITY", "SANCTUARY"
    };

    int wordLengths[] = {8, 9, 7, 6, 9, 6, 7, 3, 7, 7, 3, 5, 9, 7, 9};
    int numWords = 15;
    int pRows = 20;
    int pCols = 20;
    int allocWordSize = 15;

    wordSearch((char *)puzzle, pRows, pCols, (char *)words, wordLengths, allocWordSize, numWords);

    return 0;
}