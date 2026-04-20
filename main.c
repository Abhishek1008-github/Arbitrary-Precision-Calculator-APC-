/*Name : Abhishek S*
Date : 12/12/2025
Description : Arbitrary Precision Calculator Project.*/


#include<stdio.h>
#include <string.h>
#include<stdlib.h>
#include <ctype.h>
#include"APC.h"

int main(int argc , char * argv[])
{
    Dlist *head = NULL;
    Dlist *tail = NULL; // list for first number 

    Dlist *head1 = NULL;// list for second number
    Dlist *tail1 = NULL;

    Dlist *res_head = NULL;// result list
    Dlist *res_tail = NULL;
    
     printf(GREEN1"\n╔═══════════════════════════════════════════════════════════════════════════════════╗\n");
     printf(GREEN1"                           “Arbitrary Precision Calculator.”                         \n"RESET);
     printf(GREEN1"╚═══════════════════════════════════════════════════════════════════════════════════╝\n" RESET);
    
    /* Validate number of command line arguments */
    if(argc != 4)
    {
        
        printf(RED"\n❌ Error: Invalid number of arguments\n"RESET);
        printf(YELLOW"Usage: ./a.out <number1> <operator> <number2>\n\n"RESET);
        return FAILURE;
    }
        /* Validate that argv[1] contains only digits (allow optional leading + or -) */

    int i =0;
    if(argv[1][0] == '-')
        i = 1;                      // skip leading '-'
    else if(argv[1][0] == '+')
        i = 1;
    while(argv[1][i])
    {
        if(isdigit(argv[1][i]) == 0)
        {
            printf(RED"❌ Error: Both operands must be numbers\n"RESET);
            return FAILURE;
        }
        i++;
    }
    i = 0;
     if(argv[3][0] == '-')
        i = 1;
     else if(argv[3][0] == '+')
        i = 1;
    while(argv[3][i])
    {
        if(isdigit(argv[3][i]) == 0)
        {
            printf(RED"❌ Error: Both operands must be numbers\n"RESET);
            return FAILURE;
        }
        i++;
    }

        /* Validate operator — accept +, -, x (multiply), / (divide) */


    if ((strcmp(argv[2],"+") != 0) && (strcmp(argv[2],"-") != 0) && (strcmp(argv[2],"x") != 0) && (strcmp(argv[2],"/") != 0 ))
    {
        printf("Error: Invalid operator\n");
        return FAILURE;
    }
     /* Convert input strings to doubly linked lists of digits */
     convert(argv[1],&head,&tail);
    //print_list(head);
    convert(argv[3], &head1, &tail1);
    //print_list(head1);
    printf("\n");
    int sign1 = 0;    // Determine signs of the two operands (+1 or -1) 
    int sign2 = 0;
    if(argv[1][0] == '-')
        sign1 = -1;
    else
        sign1 = 1;
    if(argv[3][0] == '-')
        sign2 = -1;
    else
        sign2 = 1;
    
    if(strcmp(argv[2],"+") == 0)
    {
        printf("----------------------------------------\n");
        printf("           Operation : " GREEN1 "Addition\n"RESET);
        printf("----------------------------------------\n\n");
        
        if((sign1 > 0) && (sign2 > 0) )
        {
            addition(&head,&tail,&head1,&tail1,&res_head,&res_tail); 
            printf("Result -> : "); 
            print_list(res_head); 
            printf("----------------------------------------\n\n");  
        }
        else if((sign1 < 0 ) && (sign2 < 0))
        {
            printf("Result -> : "); 
            printf("-");
            addition(&head,&tail,&head1,&tail1,&res_head,&res_tail);   
            print_list(res_head);
            printf("----------------------------------------\n\n");
        }
        else if((sign1 > 0) && (sign2 < 0))
        {
            int i = compare(&head,&tail,&head1,&tail1);
            if(i == 0)
                printf("0");
            else if(i == 1)
            {
                subtraction(&head,&tail,&head1,&tail1,&res_head,&res_tail);
                printf("Result -> : ");
                print_list(res_head);
                printf("----------------------------------------\n\n");
            }
            else if(i==2)
            {
                printf("Result -> : "); 
                printf("-");
                subtraction(&head1,&tail1,&head,&tail,&res_head,&res_tail);
                print_list(res_head);
                printf("----------------------------------------\n\n");
            }
        }
        else if((sign1 < 0) && (sign2 > 0))
        {
            int i = compare(&head,&tail,&head1,&tail1);
            if(i == 0)
                printf("0");
            else if(i == 1)
            {
                printf("Result -> : ");
                printf("-");
                subtraction(&head,&tail,&head1,&tail1,&res_head,&res_tail);
                print_list(res_head);
                printf("----------------------------------------\n\n");
            }
            else if(i==2)
            {
                subtraction(&head1,&tail1,&head,&tail,&res_head,&res_tail); 
                printf("Result -> : ");            
                print_list(res_head);
                printf("----------------------------------------\n\n");  
            }
        }   
            res_head = NULL;
            res_tail = NULL;
    }
    else if(strcmp(argv[2],"-") == 0)
    {
        printf("----------------------------------------\n");
        printf("         Operation : " GREEN1 "Subtraction\n"RESET);
        printf("----------------------------------------\n\n");
        if((sign1 > 0 ) && (sign2 > 0))
        {
            subtraction(&head,&tail,&head1,&tail1,&res_head,&res_tail);
            printf("Result -> : ");
            print_list(res_head);
            printf("----------------------------------------\n\n");
        }
        else if((sign1 < 0 ) && (sign2 < 0))
        {
            subtraction(&head1,&tail1,&head,&tail,&res_head,&res_tail); 
            printf("Result -> : ");           
            print_list(res_head);
            printf("----------------------------------------\n\n");  
        }
        else if((sign1 > 0) && (sign2 < 0))
        {
            addition(&head1,&tail1,&head,&tail,&res_head,&res_tail);
            printf("Result -> : ");
            print_list(res_head);
            printf("----------------------------------------\n\n");  
        }
        else if((sign1 < 0) && (sign2 > 0))
        {
            printf("Result -> : ");
            printf("-");
            addition(&head1,&tail1,&head,&tail,&res_head,&res_tail);
            print_list(res_head);
            printf("----------------------------------------\n\n");
        }

        
        res_head = NULL;
        res_tail = NULL;

    }
    else if(strcmp(argv[2],"x") == 0)
    {
        printf("----------------------------------------\n");
        printf("       Operation : " GREEN1 " Multiplication\n"RESET);
        printf("----------------------------------------\n\n");
        Multiplication(&head,&tail,&head1,&tail1,&res_head,&res_tail);
        //printf("%d\n",sign1*sign2);
        if((sign1*sign2) < 0)
         printf("Result -> : ");
            printf("-");
        print_list(res_head);
        printf("----------------------------------------\n\n");
        res_head = NULL;
        res_tail = NULL;
    }
    else if(strcmp(argv[2],"/") == 0)
    {
        printf("----------------------------------------\n");
        printf("        Operation : " GREEN1 " Division\n"RESET);
        printf("----------------------------------------\n\n");
        division(&head,&tail,&head1,&tail1,&res_head,&res_tail);
        printf("Result -> : ");
        if((sign1*sign2) < 0)
            printf("-");
        print_list(res_head);
         printf("----------------------------------------\n\n");
        res_head = NULL;
        res_tail = NULL;
    }
}


/*Convert function: Convert numeric string to a doubly linked list of digits.*/

int convert(char str[],Dlist **head,Dlist **tail)
{
    int i = 0;
    if(str[0] == '-')
        i = 1;
    else if(str[0] == '+')
        i = 1;
    while(str[i] != '\0')
    {
        int num = str[i] - '0';

        dl_insert_last(head,tail,num);
        i++;
    }
    return SUCCESS;
}
int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
    {
        return FAILURE;
    }
    new->data = data;
    new->next = NULL;
    new->prev = NULL;
    
    if((*head == NULL) || (*tail == NULL))
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    else
    {
        new->prev = *tail;
        (*tail)->next =new;
        *tail = new;
        return SUCCESS;
    }
    
    return FAILURE;
}
void print_list(Dlist *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
	{
		printf("0\n");
	}
	else
	{
	    
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
		       
	    }
        printf("\n");
    	
    }
}
int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    
    Dlist *new = malloc(sizeof(Dlist));
    if(new == NULL)
    {
        return FAILURE;
    }
    new->data = data;
    new->next = NULL;
    new->prev = NULL;
    
    if((*head == NULL) || (*tail == NULL))
    {
        *head = new;
        *tail = new;
        return SUCCESS;
    }
    else
    {
        new->next = *head;
        (*head)->prev = new;
        *head = new;
        return SUCCESS;
    }
    return FAILURE;
}
int dl_delete_first(Dlist **head, Dlist **tail)
{
    if((*head) == NULL || (*tail) == NULL)
    {
        return FAILURE;
    }
    Dlist *temp = *head;
    if((*head) == (*tail))
    {
         free(temp);
        *head = NULL;
        *tail = NULL;
        return SUCCESS;
    }
    else
    {
       
        *head = temp -> next;
        free(temp);
        (*head)->prev = NULL;
        return SUCCESS;
    }
    return FAILURE;
}
    
        





