// Author: aln730
// Template: mickeelm
// Filename: day1.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Dynamic Int List
typedef struct {
    int *data;
    char *dir;       // Left or Right Directions
    int size;
    int capacity;
} List;

List *create(void) {
    List *list = malloc(sizeof(List));
    list->capacity = 16;
    list->size = 0;
    list->data = malloc(list->capacity * sizeof(int));
    list->dir  = malloc(list->capacity * sizeof(char));
    return list;
}

void append(List *list, char d, int value) {
    if (list->size == list->capacity) {
        list->capacity *= 2;
        list->data = realloc(list->data, list->capacity * sizeof(int));
        list->dir  = realloc(list->dir,  list->capacity * sizeof(char));
    }
    list->dir[list->size] = d;
    list->data[list->size] = value;
    list->size++;
}

void List_free(List *list) {
    if (!list) return;
    free(list->data);
    free(list->dir);
    free(list);
}

List *read_input(const char *filename){
    FILE *f = fopen(filename, "r");
    if (!f) {
        perror("fopen");
        exit(1);
    }

    List *list = create();

    char d;
    int v;

    while (fscanf(f, " %c%d", &d, &v) == 2) {
        append(list, d, v);
    }

    fclose(f);
    return list;
}


    // part-1
    int part1(const List *data) {
        int pos = 50;
        int pos_zero = 0;

        for (int i = 0; i < data->size; i++){
            char d = data->dir[i];
            int v = data->data[i];

            if(d == 'L') {
                pos = (pos-v)%100;
                if (pos<0) {pos+=100;}
            } else {
                //'R'
                pos = (pos+v)%100;
            }

            if (pos==0){
                pos_zero++;
            }
        }

        return pos_zero;
    }

    // part-2
    int part2(const List *data) {
        int pos = 50;
        int pos_zero = 0;

        for (int i = 0; i < data->size; i++){
            char d = data->dir[i];
            int v = data->data[i];

            if(d == 'L') {
                for (int j = 1; j <= v; j++){
                    pos = (pos-1+100)%100;
                    if (pos == 0) {pos_zero++;}
                }
            } else {
                //'R'
                for (int j = 1; j <= v; j++){
                    pos = (pos+1)%100;
                    if (pos==0) {pos_zero++;}
                }
            }
        }
        return pos_zero;
    }

int main(void) {
    List *data = read_input("input.txt");

    const char *part = getenv("part");

    if (part && strcmp(part, "part2") == 0) {
        printf("%d\n", part2(data));
    } else {
        printf("%d\n", part1(data));
    }

    List_free(data);
    return 0;
}
