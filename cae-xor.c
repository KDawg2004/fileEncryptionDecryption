//Author: Kaevin Barta
//Date: 10/14/25
//file: cae-xor.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define WORD_SIZE 1000

/*
Pops up a little help menu that will display all options
and flags avalible for command line args aswell as how
to use them.
*/
void helpMan(void);

/*
This function shifts A ascii value by the appropiate amount and returns it
@param input: the char to be shifted
@param kayChar: the key we are shifting the input by
@param decrypt: flag that tells us to shift - or +
@returns encrpted or decrypted ascii printable value.
*/
char caesarShiftChar(char input, char keyChar,int decrypt);

/*
This function is very simple, xor a char with the key and return it
@param input: input char from buffer
@param keyChar: what we will xor input by
@returns char: may or may not be printable, how ever if returning from decrypt it will always be printable.
*/
char xorChar(char input, char keyChar);

int main(int argc, char *argv[]){
	//all varibles are declared up here because of errors with complier flags(C90)
	int encrypt = 1; //default will be encryption
	//c strings
	char *caeKey = NULL;
	char *xorKey = NULL;
	int opt;
	size_t caeLen, xorLen;
	//index counters
	size_t caeI = 0;
	size_t xorI = 0;
	//for the word they are about t throw us
	unsigned char buffer[WORD_SIZE];
	//number of bytes read from input
	ssize_t n;

	//Loop through command line args
	// c and x expect an argument to be provided
	// e, d, and h do not require args
	while(( opt = getopt(argc, argv, "edc:x:h")) != -1){
		switch (opt){
			case 'e': //encrypt
				encrypt = 1;
				break;
			case 'd': //decrypt
				encrypt = 0;
				break;
			case 'c': //cae key string
				caeKey = optarg;
				break;
			case 'x': //Xor key string
				xorKey = optarg;
				break;
			case 'h': //Help
				helpMan();
				exit(EXIT_SUCCESS);
				break;
			default: //Problem with args
				helpMan();
				exit(EXIT_FAILURE);
				break;
		}
	}

	//get the lengths of the key(for if they wrap)
	caeLen = caeKey ? strlen(caeKey) : 0; // if it is empty, its 0
	xorLen = xorKey ? strlen(xorKey) : 0;

	//Read input, function by one char at a time
	while((n = read(STDIN_FILENO, buffer, sizeof(buffer))) > 0) {
		for(ssize_t i = 0; i < n; i++){
			unsigned char ch = buffer[i];
			//ENCRIPTION
			if(encrypt){
				if(caeLen && isprint(ch))
					ch = caesarShiftChar(ch, caeKey[caeI++ % caeLen], 0);//mod to wrap, and increment index
				if(xorLen)//if theres anything there
					ch = xorChar(ch, xorKey[xorI++ % xorLen]);
			} else {
			//DECRYPT ( OPPOSITE ORDER )
				if(xorLen)
					ch = xorChar(ch, xorKey[xorI++ % xorLen]);
				if(caeLen && isprint(ch))
					ch = caesarShiftChar(ch, caeKey[caeI++ % caeLen], 1);
			}
			buffer[i] = ch;//store decrypted/encrypted char
		}
		write(STDOUT_FILENO, buffer, n); //wriet file data from stdout to the buffer	
	}
	
	if(n < 0) { //nothing was read
		perror("Read");//throw error
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

//-----Function Declarations---------

void helpMan(void){
	fprintf(stderr, "./cea-xor [-e or -d] [-c key] [-x key] [-h]\n");
	fprintf(stderr, "-e Encrpt\n");
	fprintf(stderr, "-d Decrypt\n");
	fprintf(stderr, "-c caeser cipher string key\n");
	fprintf(stderr, "-x xor cipher string key\n");
	fprintf(stderr, "-h show the help screen\n");
}

char caesarShiftChar(char input, char keyChar, int decrypt){
	//94 printable chars
	const unsigned int START = 32;
	const unsigned int END = 126;
	const int RANGE = END - START + 1;
	int shift, newPosition;

	//get shift by looking at key char
	shift = keyChar - START;
	
	if(decrypt)
		shift = -shift;//this works because if the same key is provided then: (a+3)->d then (d-3)->a

	if(!isprint(input))//if what we just got isnt even a char then just return what ever it is(new line problem or wrong key)
		return input;

	/*
	the math here follows that, 
	(input - start) ==  an x in 0-94
	x (+ or -) shift == an encrpyted/decrpyed x (THAT COULD BE NEGITIVE!)
	x + range % range == a correctly preformed modulo on a number that could be negitive
	*/
	newPosition = (input - START + shift + RANGE) % RANGE;//calculate new pos in range
	return (char)(START + newPosition);//change back to acsii values
}

char xorChar(char input, char keyChar){
	return input ^ keyChar;//xor input char w/ keychar
}

