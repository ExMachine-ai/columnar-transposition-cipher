#include<stdio.h>
#include<string.h>
#include<stdlib.h>

//#define ROW ((strlen(plaintext) + strlen(key) - 1) / strlen(key))

int find_min( char *key );

int main()
{
    char plaintext[100];
    char key[5] = "HACK";
    char **row_plaintext;

    fgets( plaintext, 100, stdin);
    if( strlen(plaintext)> 0 && plaintext[strlen(plaintext) - 1] == '\n') {
        plaintext[strlen(plaintext) - 1] = '\0';
    }

    const size_t ROW = (strlen(plaintext) + strlen(key) - 1) / strlen(key);

    row_plaintext = (char**)malloc(ROW*sizeof(char*));

    for( size_t i=0; i<ROW; i++){
        row_plaintext[i] = &plaintext[strlen(key)*i];
    }

    for( size_t i=0; i<strlen(key); i++){
        int col = find_min( key );
        for( size_t row=0; row<ROW; row++){
            if( strlen(key) * row + col < strlen(plaintext)){
                printf("%c", row_plaintext[row][col]);
            }
        } 
    }
    
    free(row_plaintext);
    return 0;
}
int find_min( char *key )
{
    int min_index = 0;
    char min = 127;
    size_t i;
    for( i=0; i<strlen(key); i++){
        if( key[i]<min ){
            min = key[i];
            min_index = i;
        }
    }
    key[min_index] = 127;
    return min_index;
}