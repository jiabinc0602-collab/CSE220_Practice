#include <stdlib.h>
#include <stdio.h>
#include <string.h>

FILE *fp = fopen("data.bin", "wb");
if(fp == NULL) return;
fwrite(&myNode, sizeof(struct Node), 1, fp);

fclose(fp);

int capacity = 10;
int *arr = malloc(capacity * sizeof(int));

capacity = capacity * 2;
temp = realloc(arr, capacity);
if(temp == NULL){
    printf("Error: Failed to reallocate memory");
    return;
} else{
    arr = temp;
}


void insert_head(struct Node *head, int val) {
    struct Node *new_node = (struct Node *)malloc(sizeof(struct Node));
    new_node->data = val;
    new_node->next = head;
    
    *head = new_node;
}

unsigned char get_third_byte(unsigned int num) {
    return (num >> 16) & 0xFF;
}



