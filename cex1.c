#include <stdio.h>
#include <pthread.h>

int arr[9][9] = {
    {5,3,4,6,7,8,9,1,2},
    {6,7,2,1,9,5,3,4,8},
    {1,9,8,3,4,2,5,6,7},
    {8,5,9,7,6,1,4,2,3},
    {4,2,6,8,5,3,7,9,1},
    {7,1,3,9,2,4,8,5,6},
    {9,6,1,5,3,7,2,8,4},
    {2,8,7,4,1,9,6,3,5},
    {3,4,5,2,8,6,1,7,9}
};

int results[11] = {0};

typedef struct {
    int row;
    int column;
} parameters;

parameters subgrid_params[9];

void *check_rows(void *param) {
    for (int i = 0; i < 9; i++) {
        int seen[10] = {0};
        for (int j = 0; j < 9; j++) {
            int val = arr[i][j];
            if (val < 1 || val > 9 || seen[val]) return NULL;
            seen[val] = 1;
        }
    }
    results[0] = 1;
    return NULL;
}

void *check_columns(void *param) {
    for (int j = 0; j < 9; j++) {
        int seen[10] = {0};
        for (int i = 0; i < 9; i++) {
            int val = arr[i][j];
            if (val < 1 || val > 9 || seen[val]) return NULL;
            seen[val] = 1;
        }
    }
    results[1] = 1;
    return NULL;
}

void *check_subgrid(void *param) {
    parameters *data = (parameters *)param;
    int seen[10] = {0};

    // Calculate which subgrid this is (0-8) based on row and column
    int idx = (data->row / 3) * 3 + (data->column / 3);

    for (int i = data->row; i < data->row + 3; i++) {
        for (int j = data->column; j < data->column + 3; j++) {
            int val = arr[i][j];
            if (val < 1 || val > 9 || seen[val]) return NULL;
            seen[val] = 1;
        }
    }
    results[2 + idx] = 1;
    return NULL;
}

int main() {
    pthread_t t[9], tr, tc;

    int idx = 0;
    for (int i = 0; i < 9; i += 3) {
        for (int j = 0; j < 9; j += 3) {
            subgrid_params[idx].row    = i;
            subgrid_params[idx].column = j;
            pthread_create(&t[idx], NULL, check_subgrid, &subgrid_params[idx]);
            idx++;
        }
    }

    pthread_create(&tr, NULL, check_rows, NULL);
    pthread_create(&tc, NULL, check_columns, NULL);

    for (int i = 0; i < 9; i++)
        pthread_join(t[i], NULL);
    pthread_join(tr, NULL);
    pthread_join(tc, NULL);

    int valid = 1;
    for (int i = 0; i < 11; i++)
        if (results[i] == 0) { valid = 0; break; }

    printf("Sudoku solution is %s\n", valid ? "VALID" : "INVALID");
    return 0;
}