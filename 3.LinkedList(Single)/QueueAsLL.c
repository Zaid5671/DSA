#include<stdio.h>
#include<stdlib.h>

struct ListNode{
    int val;
    struct ListNode* next;
};
struct ListNode* CreateNode(int val , struct ListNode* next){
    struct ListNode* head  = (struct ListNode*)malloc(sizeof(struct ListNode));
    head->next = next;
    head->val = val;
    return head;
}

void add(struct ListNode* head,int ele){
    struct ListNode* newNode = CreateNode(ele,NULL);
    
    struct ListNode* temp = head;
    while(temp->next!=NULL){
        temp = temp->next;
    }
    temp->next = newNode;
}
void removeAtHead(struct ListNode** head){
    if (*head == NULL) {
        printf("List is Empty\n");
        return;
    }
    struct ListNode* temp = *head;
    *head = (*head)->next;
    free(temp);
}
void InsertAtHead(struct ListNode** head,int val){
    struct ListNode* temp = *head;
    struct ListNode* newNode = CreateNode(val,*head);
    *head = newNode;
}
void display(struct ListNode* head){
    while(head != NULL){
        printf("%d->",head->val); 
        head = head->next;
        if(head==NULL){
            printf("NULL");
        }
    }
    
}
int main(){
    printf("Executed\n");
    struct ListNode* head = CreateNode(1,NULL);
    add(head,2);
    add(head,3);
    add(head,4);
    removeAtHead(&head);
    removeAtHead(&head);
    removeAtHead(&head);
    removeAtHead(&head);
    removeAtHead(&head);
    InsertAtHead(&head,1);
    display(head);

    return 0;
}


