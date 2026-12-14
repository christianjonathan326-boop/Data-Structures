#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define ALPHABET_SIZE 26

struct Node{
	struct Node *children[ALPHABET_SIZE];
	int isEndOfWord;
	char description[200];
};

struct Node *createNode(){
	struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
	newNode->isEndOfWord = 0;
	newNode->description[0] = '\0';
	for(int i=0; i<ALPHABET_SIZE; i++){
		newNode->children[i] = NULL;
	}
	return newNode;
}

int countWords(char *str){
	int count =0;
	int inWord =0;
	
	for(int i=0; str[i] != '\0'; i++){
		if(str[i] == ' ' || str[i] == '\n' || str[i] == '\t'){
			inWord=0;
		} else if (inWord == 0){
			inWord = 1;
			count++;
		}
	}
	return count;
}

int hasSpace(char *str){
	for(int i=0; str[i] != '\0'; i++){
		if(str[i] == ' ')return 1;
	}
	return 0;
}

void removeNewline(char *str){
	int len = strlen(str);
	if(len>0 && str[len-1] == '\n'){
		str[len-1] = '\0';
	}
}

void clearBuffer(){
	int c;
	while((c=getchar()) != '\n' && c != EOF);
}

void insertOrUpdate(struct Node *root, char *word, char *desc, int *isUpdate){
	struct Node *curr = root;
	for(int i=0; word[i] != '\0'; i++){
		int index = word[i] - 'a';
		if(!curr->children[index]){
			curr->children[index] = createNode();
		}
		curr = curr->children[index];
	}
	if(curr->isEndOfWord){
		*isUpdate = 1;
	}else{
		*isUpdate = 0;
		curr->isEndOfWord = 1;
	}
	strcpy(curr->description, desc);
}

struct Node *searchNode(struct Node *root, char *word){
	struct Node *curr = root;
	for(int i=0; word[i] != '\0'; i++){
		int index = word[i] - 'a';
		if(!curr->children[index]){
			return NULL;
		}
		curr = curr->children[index];
	}
	return curr;
}

void displayWords(struct Node *root, char *currentWord, int level, int *count){
	if(root == NULL)return;
	if(root->isEndOfWord){
		currentWord[level] = '\0';
		(*count)++;
		printf("%d. %s\n", *count, currentWord);
	}
	for(int i=0; i<ALPHABET_SIZE; i++){
		if(root->children[i] != NULL){
			currentWord[level] = i+'a';
			displayWords(root->children[i], currentWord, level+1, count);
		}
	}
}

int isTrieEmpty(struct Node *root){
	for(int i=0; i<ALPHABET_SIZE; i++){
		if(root->children[i] !=NULL)return 0;
	}
	return 1;
}

int main(){
	struct Node *root = createNode();
	int choice;
	
	do{
		printf("\n    BOOGLE SLANG DICTIONARY    \n");
		printf("1. Relase a new slang word\n");
		printf("2. Search a slang word\n");
		printf("3. View all slang words starting with a certain prefix word\n");
		printf("4. View all slang words\n");
		printf("5. Exit\n");
		printf("Choose menu: ");
		scanf("%d", &choice);
		clearBuffer();
		
		if(choice == 1){
			char word[50];
			char desc[200];
			
			while(1){
				printf("Input a new slang word (Must be more than 1 characters and contains no space): ");
				fgets(word, sizeof(word), stdin);
				removeNewline(word);
				
				if(strlen(word)>1 && !hasSpace(word)){
					break;			
				}
			}
			
			while(1){
				printf("Input a new slang word description (Must be more than 2 words): ");
				fgets(desc, sizeof(desc), stdin);
				removeNewline(desc);
				
				if(countWords(desc)>2){
					break;
				}
			}
			
			int isUpdate = 0;
			insertOrUpdate(root, word, desc, &isUpdate);
			
			if(isUpdate){
				printf("\nSuccessfully update a slang word.\n");
			}else{
				printf("\nSuccessfully released new slang word.\n");
			}
			printf("Press enter to continue...\n");
			getchar();
			
		}else if (choice == 2){
			char word[50];
			
			while (1){
				printf("Input a slang word to be searched (Must be more than 1 character and contains no space): ");
				fgets(word, sizeof(word), stdin);
				removeNewline(word);
				
				if(strlen(word)>1 && !hasSpace(word)){
					break;
				}
			}
			
			struct Node *result = searchNode(root, word);
			if(result != NULL && result->isEndOfWord){
				printf("\nSlang word : %s\n", word);
				printf("Description : %s\n", result->description);
			} else{
				printf("\nThere is no word \"%s\" in the dictionary.\n", word);
			}
			printf("Press enter to continue...\n");
			getchar();
		}else if(choice==3){
			char prefix[50];
			printf("Input a prefix to be searched: ");
			fgets(prefix, sizeof(prefix), stdin);
			removeNewline(prefix);
			
			struct Node *prefixNode = searchNode(root, prefix);
			
			if(prefixNode == NULL){
				printf("\nThere is no prefix \"%s\" in the dictionary.\n", prefix);
			}else{
				printf("\nWords starts with \"%s\":\n", prefix);
				char tempWord[50] = "";
				strcpy(tempWord, prefix);
				int count = 0;
				displayWords(prefixNode, tempWord, strlen(prefix), &count);
				
				if(count==0){
					printf("There is no prefix \"%s\" in the dictionary.\n", prefix);
				}
			}
			printf("Press enter to continue...\n");
			getchar();
		}else if(choice==4){
			if(isTrieEmpty(root)){
				printf("\nThere is no slang word yet in the dictionary.\n");
			}else{
				printf("\nList of all slang words in the dictionary:\n");
				char tempWord[50] = "";
				int count = 0;
				displayWords(root,tempWord, 0, &count);
			}
			printf("Press enter to continue...\n");
			getchar();
		}else if(choice == 5){
			printf("\nThank You... Have a Nice Day\n");
		}
	}while(choice !=5);
	
	return 0;
}
