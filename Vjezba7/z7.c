#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 256

typedef struct directory* dirPosition;
typedef struct directory {
	char* name;
	dirPosition next;            
	dirPosition subdirPosition;  
} Directory;

typedef struct _stack* stackPos;
typedef struct _stack {
	dirPosition dirLevel;
	stackPos next;
} Stack; 



dirPosition createDir(const char* name)
{
	dirPosition newDir = (dirPosition)malloc(sizeof(Directory));
	if (!newDir)
		return NULL;

	newDir->name = (char*)malloc(strlen(name) + 1);
	if (!newDir->name) {
		free(newDir);
		return NULL;
	}

	strcpy(newDir->name, name);
	newDir->next = NULL;
	newDir->subdirPosition = NULL;

	return newDir;
}


int makeDir(dirPosition curr, const char* name)
{
	dirPosition newDir = NULL;
	dirPosition prev = NULL;
	dirPosition temp = curr->subdirPosition;


	while (temp != NULL && strcmp(temp->name, name) < 0) {
		prev = temp;
		temp = temp->next;
	}
	if (temp != NULL && strcmp(temp->name, name) == 0) {
		printf("Direktorij \"%s\" vec postoji.\n", name);
		return -1;
	}

	newDir = createDir(name);
	if (!newDir) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}

	newDir->next = temp;
	if (prev == NULL)
		curr->subdirPosition = newDir;   
	else
		prev->next = newDir;

	return 0;
}

dirPosition findSubdir(dirPosition curr, const char* name)
{
	dirPosition temp = curr->subdirPosition;

	while (temp != NULL && strcmp(temp->name, name) != 0)
		temp = temp->next;

	return temp;
}


void printDir(dirPosition curr, int level)
{
	dirPosition currSubDir = NULL;
	int i = 0;

	if (curr->subdirPosition != NULL)
		currSubDir = curr->subdirPosition;

	while (currSubDir != NULL) {
		for (i = 0; i < level; i++)
			printf("  ");
		printf("<DIR> %s\n", currSubDir->name);

		printDir(currSubDir, level + 1);

		currSubDir = currSubDir->next;
	}
}


void freeDir(dirPosition dir)
{
	dirPosition temp = NULL;

	while (dir != NULL) {
		temp = dir;
		dir = dir->next;

		freeDir(temp->subdirPosition);
		free(temp->name);
		free(temp);
	}
}



int push(stackPos head, dirPosition dir)
{
	stackPos newEl = (stackPos)malloc(sizeof(Stack));
	if (!newEl) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}

	newEl->dirLevel = dir;
	newEl->next = head->next;
	head->next = newEl;

	return 0;
}

dirPosition pop(stackPos head)
{
	stackPos toDelete = head->next;
	dirPosition dir = NULL;

	if (toDelete == NULL)
		return NULL;

	dir = toDelete->dirLevel;
	head->next = toDelete->next;
	free(toDelete);

	return dir;
}


void printPath(stackPos first)
{
	if (first == NULL)
		return;

	printPath(first->next);
	printf("%s\\", first->dirLevel->name);
}

void freeStack(stackPos head)
{
	while (head->next != NULL)
		pop(head);
}


void readName(char* buffer)
{
	scanf(" %255s", buffer);
}

void printMenu(void)
{
	printf("\n1 - md   2 - cd dir   3 - cd..   4 - dir   5 - izlaz\nOdabir: ");
}

int main(void)
{
	Stack head = { .dirLevel = NULL, .next = NULL };
	dirPosition root = NULL;
	dirPosition current = NULL;
	char name[MAX_NAME] = { 0 };
	int choice = 0;
	int result = 0;

	root = createDir("C:");
	if (!root) {
		printf("Greska pri alokaciji memorije!\n");
		return -1;
	}

	current = root;

	do {
		printf("\n");
		printPath(head.next);
		printf("%s%s>", current->name, current == root ? "\\" : "");
		printMenu();

		if (scanf("%d", &choice) != 1) {

			while (getchar() != '\n');
			choice = 0;
		}

		switch (choice) {
		case 1: /* md */
			printf("Unesite naziv novog direktorija: ");
			readName(name);
			result = makeDir(current, name);
			if (result == 0)
				printf("Kreiran direktorij \"%s\".\n", name);
			break;

		case 2: /* cd */
		{
			dirPosition target = NULL;
			printf("Unesite naziv direktorija: ");
			readName(name);
			target = findSubdir(current, name);
			if (!target) {
				printf("Sustav ne moze pronaci direktorij \"%s\".\n", name);
				break;
			}
			if (push(&head, current) != 0)
				break;
			current = target;
			break;
		}

		case 3: /* cd.. */
			if (head.next == NULL) {
				printf("Vec ste u korijenskom direktoriju.\n");
				break;
			}
			current = pop(&head);
			break;

		case 4: /* dir */
			printf("Sadrzaj direktorija %s\n", current->name);
			if (current->subdirPosition == NULL)
				printf("  (prazno)\n");
			else
				printDir(current, 1);
			break;

		case 5: /* izlaz */
			printf("Izlaz.\n");
			break;

		default:
			printf("Nepoznata naredba!\n");
			break;
		}
	} while (choice != 5);

	freeStack(&head);
	freeDir(root);

	return 0;
}
