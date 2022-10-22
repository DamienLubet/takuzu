#include <stdio.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

bool test_dummy(char *c){
    if(c[0] == 'd'){
	if(c[1] == 'u'){
		if(c[2] == 'm'){
			if(c[3] == 'm'){
				if(c[4] == 'y'){
					if(c[5] == '\0'){
						return true;
						}
					}
				}
			}
		}
	}
	return false;
}

int main(int argc, char *argv[]){
    if(argc != 2){
        return EXIT_FAILURE;
    }
    assert(test_dummy(argv[1]) == true);
    return EXIT_SUCCESS;
}
