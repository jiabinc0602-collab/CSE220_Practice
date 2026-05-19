#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//Swap function

void swap(int *val1, int *val2){
    int temp = *val1;
    *val1 = *val2;
    *val2 = temp;
}

//String length function
int string_len(char *str){
    int *start = *str;
    while(*str != '\0'){      //While we are not at the end of string
        *str++;        //Increase i by the character size of str
    }
    return str - start;
}



void add_polynomials(const char *filename){
    FILE *file = fopen(filename, "r");          //Opens the file
    char *line = NULL;
    size_t buffer_size = 0;
    int *poly_result = (int*)calloc(100, sizeof(int));          //Creates array with zeros

    while(getline(&line, &buffer_size, file) != -1){
        if(line[0] == '\0'){
            continue;       // If line is a newline, then we skip.
        }

        int coeff, exp;
        
        if(sscanf(line, "%d, %d", &coeff, &exp) == 2){
            poly_result[exp] += coeff;              //adds to polynomial result;
        }
    }
    int length = sizeof(poly_result) / sizeof(poly_result[0]);
    printf(file, "Sum: ");

    for(int i = 0; i < length; i++){
        printf("%d", poly_result[i]);          //write sume of polynomial to file
    }
    fclose(file);                               //Closes file
}


typedef struct Node{
    int val;
    struct Node *next;
} Node;

Node* insert_head(Node *head, int value){
    // Creates a new node with the value
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->val = value;
    newNode->next = head;
    return newNode;
}

void free_list(Node *head){


}


