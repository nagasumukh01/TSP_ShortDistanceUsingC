#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX
#define MAX 20

int final_path[MAX + 1];
int visited[MAX];
int final_res = INF;
int N;

// Copy current path to final path
void copyToFinal(int curr_path[]) {
	int i;
    for (i = 0; i < N; i++)
        final_path[i] = curr_path[i];
    final_path[N] = curr_path[0];
}

// Find first minimum edge from city i
int firstMin(int adj[MAX][MAX], int i) {
    int min = INF;
    int k;
    for (k = 0; k < N; k++)
        if (adj[i][k] < min && i != k)
            min = adj[i][k];
    return min;
}

// Find second minimum edge from city i
int secondMin(int adj[MAX][MAX], int i) {
    int first = INF, second = INF;
    int j;
    for (j = 0; j < N; j++) {
        if (i == j) continue;
        if (adj[i][j] <= first) {
            second = first;
            first = adj[i][j];
        } else if (adj[i][j] <= second && adj[i][j] != first)
            second = adj[i][j];
    }
    return second;
}

// Recursive TSP using Branch and Bound
void TSPRec(int adj[MAX][MAX], int curr_bound, int curr_weight,
            int level, int curr_path[]) {
    if (level == N) {
        if (adj[curr_path[level - 1]][curr_path[0]] != INF) {
            int curr_res = curr_weight + adj[curr_path[level - 1]][curr_path[0]];
            if (curr_res < final_res) {
                copyToFinal(curr_path);
                final_res = curr_res;
            }
        }
        return;
    }
    int i;

    for (i = 0; i < N; i++) {
        if (adj[curr_path[level - 1]][i] != INF && visited[i] == 0) {
            int temp = curr_bound;
            curr_weight += adj[curr_path[level - 1]][i];

            if (level == 1)
                curr_bound -= ((firstMin(adj, curr_path[level - 1]) + firstMin(adj, i)) / 2);
            else
                curr_bound -= ((secondMin(adj, curr_path[level - 1]) + firstMin(adj, i)) / 2);

            if (curr_bound + curr_weight < final_res) {
                curr_path[level] = i;
                visited[i] = 1;
                TSPRec(adj, curr_bound, curr_weight, level + 1, curr_path);
            }

            curr_weight -= adj[curr_path[level - 1]][i];
            curr_bound = temp;
            int j;
            
            for (j = 0; j < N; j++)
                visited[j] = 0;
                
            for (j = 0; j <= level - 1; j++)
                visited[curr_path[j]] = 1;
        }
    }
}

// TSP Driver
void TSP(int adj[MAX][MAX]) {
    int curr_path[MAX + 1];
    int curr_bound = 0;
	int i;
    for (i = 0; i < N; i++)
        curr_bound += (firstMin(adj, i) + secondMin(adj, i));
    curr_bound = (curr_bound & 1) ? curr_bound / 2 + 1 : curr_bound / 2;

    visited[0] = 1;
    curr_path[0] = 0;

    TSPRec(adj, curr_bound, 0, 1, curr_path);

    printf("\nMinimum cost: %d\n", final_res);
    printf("Optimal Path: ");
    for (i = 0; i <= N; i++)
        printf("%d ", final_path[i]);
    printf("\n");
}

// Main
int main() {
    int adj[MAX][MAX];

    printf("Welcome to Branch and Bound Solution for Travelling Salesman Problem!\n");
    printf("Enter number of cities: ");
    scanf("%d", &N);

    printf("Enter the cost matrix (use 0 to represent NO PATH between cities):\n");
    int i,j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            scanf("%d", &adj[i][j]);
            if (i != j && adj[i][j] == 0)
                adj[i][j] = INF; // Internally treat 0 as INF for non-diagonal
        }
    }

    TSP(adj);
    return 0;
}
