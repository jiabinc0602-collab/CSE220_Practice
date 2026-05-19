#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int* read_array (const char* filename, int* out_size){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL){
        printf("Failed to open file");
        return NULL;
    }
    fscanf(fp, "%d", out_size);
    int* arr = malloc(*out_size * sizeof(int));

    for(int i = 0; i < *out_size; i++){
        fscanf(fp, "%d", arr+i);
    }
    fclose(fp);
    return arr;
}


typedef struct Term {
    int coeff;
    int exp;
} Term;

char *line = NULL;

struct Term *t = malloc(sizeof(struct Term));
sscanf(line, "%dx^%d", t->coeff, t->exp);


int* sum_polynomials(const char* filename, int* final_degree){
    FILE *fp = fopen(filename, "r");
    if(fp == NULL) return;

    
    char* line = NULL;
    size_t buffer_size = 0;

    int* polysum = (int*)calloc(1, sizeof(int));
    int polysize = 1;
    while(getline(&line, &buffer_size, fp) != -1){
        int i = 1;
        int degree = line[0];
        if(line[0] == "\n"){
            continue;
        }
        // reallocation
        if(degree > polysize){
            int* temp = realloc(polysum, (degree+1) * sizeof(int));
            if(temp == NULL){
                printf("Error: Not enough memory");
                return NULL;
            } else{
                polysum = temp;
                polysize = degree+1;
            }
        }
        //sums everything in the line
        while(line[i] != "\0"){
            *(polysum + i - 1) += line[i];
            i++;
        }
    }
    *final_degree = polysize;
    fclose(fp);
    return polysum;
}

while(getline(&line, &buffer_size, fp) != -1) {
    int sum = 0, val, chars_read;
    
    char *ptr = line; // Fix 3: Create a traveling pointer!
    
    // Fix 1: Pass 'ptr' directly, add '&' to val and chars_read
    while(sscanf(ptr, "%d%n", &val, &chars_read) == 1) {
        sum += val;
        
        ptr += chars_read; // Fix 2: SLIDE THE POINTER!
    }    
    
    // Fix 4: Print using %d
    printf("Line sum: %d\n", sum);
}
free(line);

void reverse_string(char *str){
    int len = 0;
    //gets length of string
    while(*(str+len) != '\0'){
        len++;
    }
    // returns if length is 0
    if(len == 0) return;

    // create 2 pointers at start and end to swap
    int *ptr1 = str;
    int *ptr2 = *(str + len - 1);
    
    // Loop while the address of ptr1 is less than address of ptr2
    while (ptr1 < ptr2){
        // swap
        char temp = *ptr1;
        *ptr1 = *ptr2;
        *ptr2 = temp;      
    }
}

void swap_players(struct Player *p1, struct Player *p2){
    struct Player* temp = *p1;
    *p1 = *p2;
    *p2 = temp;
}


struct Record {
    int id;
    double score;
}

double get_last_score(const char* filename){
    FILE *fp = fopen(filename, "rb");
    if(fp == NULL) return -1.0;
    char* line = NULL;
    int n = 0;
    fread(n, sizeof(int), 1, fp);

    double last_score;
    if(fseek(fp, n*sizeof(int), SEEK_SET) == 0){
        char* l_score = fgets(fp);
        last_score = (double) l_score;
    }
    
    fclose(fp);
    return last_score;
}

void free_list(struct Node *head){
    
    while(head != NULL){
        struct Node *nxt = head->->next;
        free(head);
        head = nxt;
    }

}

void shift_right(int *arr, int size){
    int i = 0; int j = 1; int temp = *(arr+size-1);
    while(j < size){
        *(arr + j) = *(arr + i);
        i++; j++;
    }
    *arr = temp;
}

int get_byte_size(int *start, int *end){
    return (end-start) * sizeof(int);
}

int sum_even(int *arr, int size){
    int sum = 0;
    for(int i = 0; i < size; i+=2){
        sum += *(arr+i);
    }
    return sum;
}

void log_done(){
    FILE *fp = fopen("log.txt", "w");
    if(fp == NULL) return;
    if(fseek(fp, sizeof(char), SEEK_END) == 0){
        fprintf(fp, "Done\n");
    }
    fclose(fp);
}

void matrix_assign(int** matrix){
    *(*(matrix + 3)+5) = 42;
}

int id; int gpa;
sscanf(&line, "User: %d, GPA: %d", &id, &gpa);

int* allocate_matrix(int rows, int cols){
    int** matrix = malloc(rows*cols*sizeof(int));
    return matrix;
}

int is_odd(unsigned int num){
    return (num & 1) ? 1 : 0;
}

struct Node* get_tail(struct Node *head){
    struct Node* curr = head;
    while(curr->next != NULL){
        curr = curr->next;
    }
    return curr;
}

fseek(fp, sizeof(struct Data)*4, SEEK_SET);
