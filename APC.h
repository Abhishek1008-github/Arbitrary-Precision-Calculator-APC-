#ifndef APC_H      
#define APC_H

#define SUCCESS 0
#define FAILURE -1
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define CYAN    "\033[1;36m"
#define MAGENTA "\033[1;35m"
#define BLUE    "\033[1;34m"
#define YELLOW  "\033[33m"
#define GREEN1   "\033[32m"

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;


int convert(char str[],Dlist **head,Dlist **tail);
int dl_insert_last(Dlist **head, Dlist **tail, int data);
void print_list(Dlist *head);
int addition(Dlist **head1,Dlist **tail1,Dlist **head2,Dlist **tail2,Dlist **res_head,Dlist **res_tail);
int dl_insert_first(Dlist **head, Dlist **tail, int data);
int compare(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1);
int subtraction(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res_head,Dlist **res_tail);
int dl_delete_first(Dlist **head, Dlist **tail);
int Multiplication (Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res2_head,Dlist **res2_tail2);
int division (Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res_head,Dlist **res_tail);
int dl_delete_list(Dlist **head, Dlist **tail);
void Remove_zero(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1);


#endif
