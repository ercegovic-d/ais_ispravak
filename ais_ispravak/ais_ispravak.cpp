// ais_ispravak.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
typedef struct _person {
	char name[32], lastname[32];
	int yearOfBirth;
	struct _person* next;
}p;
typedef p* position;
int readFromFile(char fileName[], position head);
int printing(position head);
int deleting(position head);
int pushFront(position head);
int pushBack(position head);
int searchLastName(position head, char prez[]);
int addAfter(position head, int t,char prez[]);
int addBefore(position head, int t, char prez[]);
int deleteSelected(position head, int t, char prez[]);
int sortListByLastname(p* head);
int putDataFromListToFile(char nameOfFile[], p* head);



typedef struct _list {
	int num;
	struct _list* next;
}list;
typedef list* l_position;
int push(int min, int max);
int fillCircularStack(l_position head, int l, int min, int max, int *counter);
int printCircular(l_position head);
int deleteC(l_position head);

typedef struct _listp {
	int num, priority;
	struct _listp* next;
}listp;
typedef listp* position_;
int queueP(position_ head, int l, int min, int max, int* counter);
int sortByPriority(position_ head);
int emptyQueue(position_ head);
int printing_q(position_ head);
int emptyQueuePriority(position_ head);



int main()
{
	printf("1->vezane liste\n2->simulacija stoga i reda s prioritetom\n");
	int  odabir;
	scanf_s(" %d", &odabir);
	if (odabir == 1) {
		p head;
		head.next = NULL;
		char fileName[] = "osobe.txt";
		int p = readFromFile(fileName, &head);
		if (p == 0) {
			printf("file is suscesfully read\n");
		}
		else {
			printf("error occured\n");
			return -1;
		}
		int choice = -3;
		do {
			printf("choose\n0->end\n1->add\n2->delete\n3->sort\n4->save changes in new file\n5->print");
			scanf_s(" %d", &choice);
			int choose = -2;
			if (choice == 1) {
				printf("choose\n1->add at the end\n2->add front\n3->add after choosen\n4->add before choosen");
				scanf_s(" %d", &choose);
				if (choose == 2) {
					pushFront(&head);
				}
				if (choose == 1) {
					pushBack(&head);
				}
				if (choose == 3) {
					char lastName[20];
					int c = searchLastName(&head, lastName);
					addAfter(&head, c, lastName);
				}
				if (choose == 4) {
					char lastName[20];
					int c = searchLastName(&head, lastName);
					addBefore(&head, c, lastName);
				}
			}
			if (choice == 2) {
				printf("enter person you want to remove from list\n");
				char lastName[20];
				int c = searchLastName(&head, lastName);
				deleteSelected(&head, c, lastName);
			}
			if (choice == 3) {
				sortListByLastname(&head);
			}
			if (choice == 4) {
				char nameOfFile[] = "osobe1.txt";
				putDataFromListToFile(nameOfFile, &head);
			}
			if (choice == 5) {
				printing(&head);
			}
		} while (choice != 0);
		deleting(&head);
	}
	if (odabir == 2) {
		int o;
		printf("1->cirkularni stog\n2->red s prioritetom\n");
		srand((unsigned)time(NULL));
		scanf_s(" %d", &o);
		int mi = 1, ma = 5;
		if (o == 1) {

			printf("enter length of list\n");
			int d; 
			scanf_s(" %d", &d);
			list l1;
			l1.next = NULL;
			int o1 = -3;
			do {
				printf("add to stack->1\ndelete from stack->2\nprint->3\nend->0");
				scanf_s(" %d", &o1);
				static int i = 0;
				if (o1 == 1) {
					
					fillCircularStack(&l1, d, mi, ma,&i);
				}
				if (o1 == 3) {
					printCircular(&l1);
				}
				
			} while (o1 != 0);
			deleteC(&l1);
			printCircular(&l1);
		}
		if (o == 2) {
			int d;
			printf("enter length of list\n");
			scanf_s(" %d", &d);
			int o2;
			static int j = 0;
			listp l2;
			l2.next = NULL;
			do {
				printf("1->add to queue (by priority)\n2->remove first in queue\n3->print\n4->end");
				scanf_s(" %d", &o2);
				if (o2 == 1) {
					queueP(&l2, d, mi, ma, &j);
					sortByPriority(&l2);
				}
				if (o2 == 2) {
					emptyQueuePriority(&l2);
				}
				if (o2 == 3) {
					printing_q(&l2);
				}
			} while (o2 != 4);
			emptyQueue(&l2);
			printing_q(&l2);
		}
	}
	return 0;
}
int readFromFile(char fileName[], position head) {


	FILE* f = NULL;
	int x = fopen_s(&f, fileName, "r");
	if (x != 0 || f == NULL) {
		printf("cant open file\n");
		return -1;
	}
	else {
		printf("file is open\n");
	}
	char ime[32], prez[32];
	int god;
	while (fscanf_s(f, "%31s %31s %d", ime,
		(unsigned)_countof(ime), prez,
		(unsigned)_countof(prez), &god) == 3) {

		position pp = (position)malloc(sizeof(p));
		if (pp == NULL) {
			printf("error\nneuspjesna alokacija\n");
			return -2;

		}
		ime[strcspn(ime, "\r\n")] = '\0';
		prez[strcspn(prez, "\r\n")] = '\0';
		strcpy_s(pp->name, ime);
		strcpy_s(pp->lastname, prez);
		pp->yearOfBirth = god;

		pp->next = head->next;
		head->next = pp;
	}

	fclose(f);
	return 0;
}
int printing(position head) {
	position temp = head->next;
	if (temp == NULL) {
		printf("list is empty, can't be printed\n ");
		return -1;
	}
	while (temp != NULL) {
		printf("%31s\t%31s\t%d\n", temp->name, temp->lastname, temp->yearOfBirth);
		temp = temp->next;
	}
	return 0;
}
int deleting(position head) {
	position now = head->next;
	position temp;
	
	while (now != NULL) {
		temp = now;
		now = now->next;
		free(temp);
	}
	head->next = NULL;
	return 0;
}
int pushFront(position head) {
	position pp = (position)malloc(sizeof(p));
	if (pp == NULL) {
		printf("error\nneuspjesna alokacija\n");
		return -4;

	}
	

	char ime[32], prezime[32];
	int god;
	printf("enter name\n");
	scanf_s(" %31s", ime, (unsigned)_countof(ime));
	ime[strcspn(ime, "\r\n")] = '\0';
	strcpy_s(pp->name, ime);
	printf("enter lastname\n");
	scanf_s(" %31s", prezime, (unsigned)_countof(prezime));
	prezime[strcspn(prezime, "\r\n")] = '\0';
	strcpy_s(pp->lastname, prezime);
	printf("enteer year of birth\n");
	scanf_s(" %d", &god);
	pp->yearOfBirth = god;


	pp->next = head->next;
	head->next = pp;
	return 0;
}
int pushBack(position head) {

	position pp = (position)malloc(sizeof(p));
	if (pp == NULL) {
		printf("error\nneuspjesna alokacija\n");
		return -4;

	}


	char ime[32], prezime[32];
	int god;
	printf("enter name\n");
	scanf_s(" %31s", ime, (unsigned)_countof(ime));
	ime[strcspn(ime, "\r\n")] = '\0';
	strcpy_s(pp->name, ime);
	printf("enter lastname\n");
	scanf_s(" %31s", prezime, (unsigned)_countof(prezime));
	prezime[strcspn(prezime, "\r\n")] = '\0';
	strcpy_s(pp->lastname, prezime);
	printf("enteer year of birth\n");
	scanf_s(" %d", &god);
	pp->yearOfBirth = god;

	position now = head;
	while (now->next != NULL) {
		now = now->next;
	}
	pp->next = NULL;
	now->next = pp;

	return 0;
}
int searchLastName(position head,char prez[]) {
	char prezime[32];
	
	printf("enter last name\n");
	scanf_s(" %31s", prezime, (unsigned)_countof(prezime));
	prezime[strcspn(prezime, "\r\n")] = '\0';
	strcpy_s(prez,sizeof(prez), prezime);

	position temp = head->next;
	while (temp != NULL) {
		if (_strcmpi(temp->lastname, prezime) == 0) {
			printf("person %s is found inside a list\n",prezime);
			return 1;
		}
		temp = temp->next;
	}
	printf("person %s is not found inside a list\n", prezime);
	return -1;
}
int addAfter(position head, int t, char prez[]) {
	if (t < 0) {
		return -1;
	}
	
	position pp = (position)malloc(sizeof(p));
	if (pp == NULL) {
		printf("error\nneuspjesna alokacija\n");
		return -4;

	}
	
	char ime[32], prezime[32];
	int god;
	printf("enter name\n");
	scanf_s(" %31s", ime, (unsigned)_countof(ime));
	ime[strcspn(ime, "\r\n")] = '\0';
	strcpy_s(pp->name, ime);
	printf("enter lastname\n");
	scanf_s(" %31s", prezime, (unsigned)_countof(prezime));
	prezime[strcspn(prezime, "\r\n")] = '\0';
	strcpy_s(pp->lastname, prezime);
	printf("enteer year of birth\n");
	scanf_s(" %d", &god);
	pp->yearOfBirth = god;

	position temp = head->next;
	while (_strcmpi(temp->lastname, prez) != 0) {
		temp = temp->next;
	}

	pp->next = temp->next;
	temp->next = pp;

	return 0;

}
int addBefore(position head, int t, char prez[]) {
	if (t < 0) {
		return -1;
	}

	position pp = (position)malloc(sizeof(p));
	if (pp == NULL) {
		printf("error\nneuspjesna alokacija\n");
		return -4;

	}

	char ime[32], prezime[32];
	int god;
	printf("enter name\n");
	scanf_s(" %31s", ime, (unsigned)_countof(ime));
	ime[strcspn(ime, "\r\n")] = '\0';
	strcpy_s(pp->name, ime);
	printf("enter lastname\n");
	scanf_s(" %31s", prezime, (unsigned)_countof(prezime));
	prezime[strcspn(prezime, "\r\n")] = '\0';
	strcpy_s(pp->lastname, prezime);
	printf("enteer year of birth\n");
	scanf_s(" %d", &god);
	pp->yearOfBirth = god;

	position temp = head->next;
	while (_strcmpi(temp->next->lastname, prez) != 0) {
		temp = temp->next;
	}
	pp->next = temp->next;
	temp->next = pp;

	return 0;
}
int deleteSelected(position head, int t, char prez[]) {
	if (t < 0) {
		return -1;
	}
	position prev = head;
	position now = head->next;

	while (now != NULL) {
		if (_strcmpi(now->lastname, prez) == 0) {
			prev->next = now->next;  
			free(now);
			now = prev->next;      
		}
		else {
			prev = now;
			now = now->next;
		}
	}
	return 0;
}
int sortListByLastname(p* head) {
	
	position prev, temp, c, c1, end;

	if (head->next == NULL) {
		printf("list is empty, cant be sorted\n");
		return -5;
	}


	end = NULL;
	while (head->next != end) {
		
		prev = head;
		c = head->next;
		if (c->next != NULL) {
			c1 = c->next;
		}
		else {
			c = NULL;
			return -5;
		}
		while (c1 != end) {
			
			if (_strcmpi(c->lastname, c1->lastname) > 0) {
				temp = c1;
				prev->next = temp;
				c->next = temp->next;
				temp->next = c;

				prev = temp;
				c1 = c->next;
			}
			
			else {
				prev = c;
				c = c1;
				c1 = c1->next;
			}

		}
		end = c;
	}

	return 0;
}
int putDataFromListToFile(char nameOfFile[], p* head) {
	FILE* f = NULL;
	int x = fopen_s(&f, nameOfFile, "w");
	if (x != 0 || f == NULL) {
		printf("error, file cant be opened\n");
		return -6;
	}
	position temp = head->next;
	while (temp != NULL) {
		fprintf_s(f, "%31s %31s %d\n", temp->name, temp->lastname,
			temp->yearOfBirth);
		temp = temp->next;
	}
	fclose(f);
	return 0;
}





int push(int min, int max) {

	int r = (rand() % (max - min + 1)) + min;
	return r;


}
int fillCircularStack(l_position head, int l, int min, int max,int *counter) {
	if (*counter >= l) {
		printf("you reached limit\n");
		return -5;
	}
	(*counter)++;
	printf("\nbrojac je %d\n", *counter);
	l_position _new = (l_position)malloc(sizeof(list));
	if (!_new) {
		printf(" error\n");
		return -3;
	}

	_new->num = push(min, max);

	if (head->next == NULL) {
		head->next = _new;
		_new->next = _new;
	}
	else {

		_new->next = head->next->next;
		head->next->next = _new;
		head->next = _new;
	}
	return 0;
}
int printCircular(l_position head) {
	l_position start = head->next;

	if (start == NULL) {
		printf("stack can't be printed\n");
		return -5;
	}
	l_position p = start;
	do {
		printf("%d\t", p->num);
		p = p->next;
	} while (p != start);

	return 0;
}
int deleteC(l_position head) {
	if (head->next == NULL) {
		printf("stack is empty\n");
		return -2;
	}

	l_position start = head->next;
	l_position curr = start->next;

	while (curr != start) {
		l_position temp = curr;
		curr = curr->next;
		free(temp);
	}

	free(start);
	head->next = NULL;

	return 0;
}


int queueP(position_ head, int l, int min, int max, int* counter) {
	position_ h = head;
	if (*counter >= l) {
		printf("you reached limit\n");
		return -5;
	}
	(*counter)++;
	printf("\nbrojac je %d\n", *counter);
	
		position_ pp = (position_)malloc(sizeof(listp));
		if (pp == NULL) {
			printf("error\n");
			return -5;
		}

		pp->num = push(min, max);
		pp->priority = push(1, 5);
	

		while (h->next != NULL) {
			h = h->next;
		}
		h->next = pp;
		pp->next = NULL;

		
	
	return 0;
}
int sortByPriority(position_ head) {
	position_ prev, temp, c, c1, end;

	end = NULL;
	while (head->next != end) {

		prev = head;
		c = head->next;
		if (c->next != NULL) {
			c1 = c->next;
		}
		else {
			c = NULL;
			return -3;
		}
		while (c1 != end) {

			if (c->priority > c1->priority) {
				temp = c1;
				prev->next = temp;
				c->next = temp->next;
				temp->next = c;

				prev = temp;
				c1 = c->next;
			}

			else {
				prev = c;
				c = c1;
				c1 = c1->next;
			}

		}
		end = c;
	}

	return 0;

}
int emptyQueuePriority(position_ head) {
	
	
		if (head->next == NULL) {
			printf("cant remove more, list is empty\n");
			return -3;
		}
		position_ temp = head->next;
		position_ keep = temp->next;

		head->next = keep;

		free(temp);
		
		
	return 0;

}
int printing_q(position_ head) {
	position_ temp = head->next;
	if (temp == NULL) {
		printf("queue is empty, cant be printed\n");
		return -2;
	}
	while (temp != NULL) {
		printf("%d (%d)\t", temp->num, temp->priority);
		temp = temp->next;
	}
	return 0;
}
int emptyQueue(position_ head) {

	if (head->next == NULL) {
		printf("cant remove more, list is empty\n");
		return -2;
	}
	while (head->next != NULL) {
		position_ temp = head->next;
		position_ keep = temp->next;

		head->next = keep;

		free(temp);

	}

	
	return 0;

}
// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
