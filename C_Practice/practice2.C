#include <stdlib.h>
#include <stdio.h>
#include <string.h>

unsigned int swap_bytes(unsigned int num){
    unsigned int byte1 = (num & 0x000000FF) << 24;
    unsigned int byte2 = (num & 0x0000FF00) << 8;
    unsigned int byte3 = (num & 0x00FF0000) >> 8;
    unsigned int byte4 = (num & 0xFF000000) >> 24;
    return byte1 | byte2 | byte3 | byte4;
}

int get_diagonal_sum(int *matrix, int rows, int cols){
    int sum = 0;
    int rc = 0;
    while(rc < rows && rc < cols){
        sum += *(matrix + (rc * cols) + rc);
        rc++;
    }
    return sum;
}

int* append_value(int *arr, int *capacity, int *size, int new_val){
    if(*capacity == *size){
        int new_capacity = 2 * *capacity;
        int *temp = realloc(arr, new_capacity * sizeof(int));
        if (temp == NULL){
            printf("ERROR: Not enough available memory");
            return NULL;
        }
        arr = temp;
        *capacity = new_capacity;
    }
    *(arr + *size) = new_val;

    int s = sizeof(arr);
    *size += 1;
    return arr;
}


void filter_error(const char *infile, const char *outfile){
    FILE *file = fopen(infile, "r");
    char *line = NULL;
    size_t buffer_size = 0;

    FILE *out = fopen(outfile, "w");

    if(file == NULL || out == NULL){
        printf("Error: Could not open file");
        return;
    }

    while(getline(&line, &buffer_size, file) != -1){
        int error_code = 0;
        if(sscanf(line, "[%d]", &error_code) == 1 && error_code >= 500){
            fputs(line, out);
        }
    }

    free(line);

    fclose(file);
    fclose(out);
}


typedef struct Student{
    int id;
    float gpa;
} Student;

void save_student(const char *filename, Student *s){
    FILE *file = fopen(filename, "wb");
    if(file == NULL) return;
    fwrite(s, sizeof(Student), 1, file);
    fclose(file);
}

void load_student(const char *filename, Student *s){
    FILE *file = fopen(filename, "rb");
    if(file == NULL) return;
    fread(s, sizeof(Student), 1, file);
    fclose(file);
}


void patch_file(const char *filename, long offset, char new_char){
    FILE *file = fopen(filename, "r+");
    if(file == NULL) return;

    if(fseek(file, offset, SEEK_SET) == 0){
        char c = fgetc(file);
        printf("%c\n", c);
        fseek(file, -1, SEEK_CUR);
        fputc(new_char, file);
    }

    fclose(file);
}