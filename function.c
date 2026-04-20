#include<stdio.h>
#include <string.h>
#include<stdlib.h>
#include <ctype.h>
#include"APC.h"
/* Add two big numbers represented as doubly-linked lists  */

int addition(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res_head,Dlist **res_tail)
{
    Remove_zero(head,tail,head1,tail1);// drop leading zeros

    Dlist *temp1 = *tail;
    Dlist *temp2 = *tail1;
    Dlist *res_temp1 = NULL;
    Dlist *res_temp2 = NULL;

    int carry = 0;
    while((temp1 != NULL) && (temp2 != NULL))
    {
        int num = ((temp1->data) +(temp2->data)+ carry);
        if(num>9)
        {
            carry = 1;
            num = num % 10;
        }
        else
        {
            carry = 0;
        }
        dl_insert_first(&res_temp1,&res_temp2,num);
        *res_head = res_temp1;
        *res_tail = res_temp2;
        temp1 = temp1->prev;
        temp2 = temp2->prev; 

    }
    
    if((temp1 == NULL)&&(temp2 == NULL)&&(carry == 1))
    {
        dl_insert_first(&res_temp1,&res_temp2,carry);
        *res_head = res_temp1;
        *res_tail = res_temp2;

        return SUCCESS;
    }

    if(temp1 != NULL)
    {
        while(temp1 != NULL)
        {
            int num = temp1->data + carry;
            if(num>9)
            {
                carry = 1;
                num = num%10;
            }
        
            else
            {
                carry = 0;
            }
            dl_insert_first(&res_temp1,&res_temp2,num);
            temp1 = temp1->prev;
        }
         if((temp1 == NULL)&&(temp2 == NULL)&&(carry == 1))
         {
           dl_insert_first(&res_temp1,&res_temp2,carry);// leftover carry
           *res_head = res_temp1;
           *res_tail = res_temp2;
            return SUCCESS;
        }
        *res_head = res_temp1;
        *res_tail = res_temp2;
        return SUCCESS;
    }
    if(temp2 != NULL)
    {
        while(temp2 != NULL)
        {
            int num = temp2->data + carry;
            if(num>9)
            {
                carry = 1;
                num = num%10;
            }
        
            else
            {
                carry = 0;
            }
            dl_insert_first(&res_temp1,&res_temp2,num);
            temp2 = temp2->prev;
        }
        
    
        if((temp1 == NULL)&&(temp2 == NULL)&&(carry == 1))
         {
            dl_insert_first(&res_temp1,&res_temp2,carry);
            *res_head = res_temp1;
            *res_tail = res_temp2;
            return SUCCESS;
        }
        *res_head = res_temp1;
        *res_tail = res_temp2;
        return SUCCESS;
    }

}
/* Remove leading zeros from both lists (leftmost zeros) */

void Remove_zero(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1)
{
    
    Dlist *temp1 = *head;
    Dlist *temp2 = *head1;

   

    int count1=0,count2=0;

    while((temp1 != NULL)&&(temp1->data == 0))
    {
        if(temp1->data == 0)
        {
            dl_delete_first(head,tail);// delete leading zero node
        }
        temp1 = temp1->next;
    }
    while((temp2 != NULL)&&(temp2->data == 0))
    {
        if(temp2->data == 0)
        {
            dl_delete_first(head1,tail1);
        }
        temp2 = temp2->next;
    }

}
/* Compare magnitudes of two lists: return 1 if first > second, 2 if second > first, 0 if equal */
int compare(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1)
{
    
    int count1=0,count2=0;
    Remove_zero(head,tail,head1,tail1);// ensure no leading zeros
    Dlist *temp1 = *head;
    Dlist *temp2 = *head1;

    while(temp1 != NULL)
    {
        count1++;
        temp1 = temp1->next;
    }

     while(temp2 != NULL)
    {
        count2++;
        temp2 = temp2->next;
    }
    if(count1>count2)
    {
        return 1;
    }
    else if(count1<count2)
    {
        return 2;
    }
    else
    {
        temp1 = *head;
        temp2 = *head1;
        while(temp1 != NULL && temp2 != NULL)
        {
            if(temp1->data > temp2->data)
                return 1;
            else if(temp1->data < temp2->data)
                return 2;
            else
            {
                temp1 = temp1->next;
                temp2 = temp2->next;
            }
        }
        

    }


}
/* Subtract head1 from head (assumes magnitudes, handles sign externally) */
int subtraction(Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res_head,Dlist **res_tail)
{
    int c = compare(head, tail, head1, tail1);
    int bor = 0;
    Dlist *res_temp1 = NULL;
    Dlist *res_temp2 = NULL;

    // If second number is bigger, swap lists
    if (c == 2)
    {
        Dlist *temp;

        temp = *head;
        *head = *head1;
        *head1 = temp;

        temp = *tail;
        *tail = *tail1;
        *tail1 = temp;
    }

    Dlist *temp1 = *tail;
    Dlist *temp2 = *tail1;

    // Main subtraction loop
    while (temp1 != NULL && temp2 != NULL)
    {
        int res;

        if ((temp1->data - bor) < temp2->data)
        {
            res = temp1->data - temp2->data + 10 - bor;
            bor = 1;
        }
        else
        {
            res = temp1->data - temp2->data - bor;
            bor = 0;
        }

       dl_insert_first(&res_temp1,&res_temp2,res);
        *res_head = res_temp1;
        *res_tail = res_temp2;

        temp1 = temp1->prev;
        temp2 = temp2->prev;
    }

    

    // Handle remaining digits of bigger number
    while (temp1 != NULL)
    {
        int res = temp1->data - bor;
        if (res < 0)
        {
            res += 10;
            bor = 1;
        }
        else
        {
            bor = 0;
        }

        dl_insert_first(&res_temp1,&res_temp2,res);
        *res_head = res_temp1;
        *res_tail = res_temp2;
        temp1 = temp1->prev;
    }

    // Print '-' sign if required
    if (c == 2)
    {
        printf("-");
    }

    return SUCCESS;
}


/* Multiply two big numbers via repeated single-digit products and adds */

int Multiplication (Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res2_head,Dlist **res2_tail)
{

    Remove_zero(head,tail,head1,tail1);
    int count = 0;
    int carry = 0;
    int num;

    Dlist *temp1 = *tail;
    Dlist *temp2 = *tail1;

    Dlist *res1_head = NULL;
    Dlist *res1_tail = NULL;

    dl_insert_last(res2_head, res2_tail, 0);

    while (temp2 != NULL)
    {
        temp1 = *tail;   // reset pointer for first number

        while (temp1 != NULL)
        {
            num = temp1->data * temp2->data + carry;

            if (num > 9)
            {
                carry = num / 10;
                num = num % 10;
            }
            else
            {
                carry = 0;
            }

            dl_insert_first(&res1_head, &res1_tail, num);
            temp1 = temp1->prev;
        }

        if (carry != 0)
        {
            dl_insert_first(&res1_head, &res1_tail, carry);
        }

        int shift = count;
        while (shift--)
        {
            dl_insert_last(&res1_head, &res1_tail, 0);
        }

        addition(&res1_head, &res1_tail,
                 res2_head, res2_tail,
                 res2_head, res2_tail);

        dl_delete_list(&res1_head, &res1_tail);

        /*reset carry before next multiplication row */
        carry = 0;

        temp2 = temp2->prev;
        count++;
    }

    return SUCCESS;
}


/* Delete entire list and free nodes */

int dl_delete_list(Dlist **head, Dlist **tail)
{
    if(*head == NULL)
    {
         return FAILURE;
    }
    Dlist*temp = *head;
    
    
    if(*head == *tail)
    {
            *head = NULL;
            *tail = NULL;
            free(temp);
            return SUCCESS;
    }
    while((*head)!=NULL)
    {
        *head = temp->next;
        free(temp);
        temp = *head;
    }
    
    *tail = NULL;
     return SUCCESS;

}
/* Integer division implemented by repeated subtraction*/

int division (Dlist **head,Dlist **tail,Dlist **head1,Dlist **tail1,Dlist **res_head,Dlist **res_tail)
{
    int i = compare(head,tail,head1,tail1);

    Dlist *count_head = NULL;
    Dlist *count_tail = NULL;

    dl_insert_last(&count_head, &count_tail, 0);

    Dlist *one_head = NULL;
    Dlist *one_tail = NULL;

    dl_insert_last(&one_head, &one_tail, 1);


    if(i == 1) // dividend > divisor
    {
        while(compare(head,tail,head1,tail1) != 2)// while dividend >= divisor
        {
             subtraction(head,tail,head1,tail1,head,tail);
             addition(&count_head,&count_tail,&one_head,&one_tail,&count_head,&count_tail);

        }
        *res_head = count_head;
        *res_tail = count_tail;
        return SUCCESS;
    }
    
    else if(i == 0)
    {
        dl_insert_first(res_head,res_tail,1);
        return SUCCESS;
    }
    else      // divisor > dividend
        return FAILURE;
    

}
