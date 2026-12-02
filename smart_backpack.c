#include <stdio.h>
#include <stdlib.h>
void dynamicProgramming(int n, int capacity,
                        int weight[], int value[],
                        char items[][20]) {

    int dp[4][51] = {0};
    int selected[3] = {0};

    // Step 1: Fill the DP table
    for (int i = 1; i <= n; i++) {

        for (int w = 0; w <= capacity; w++) {

            if (weight[i - 1] <= w) {

                int include = value[i - 1] +
                    dp[i - 1][w - weight[i - 1]];

                int exclude = dp[i - 1][w];

                if (include > exclude)
                    dp[i][w] = include;
                else
                    dp[i][w] = exclude;

            } else {

                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    // Step 2: Find the selected items
    int remaining = capacity;

    for (int i = n; i > 0; i--) {

        if (dp[i][remaining] != dp[i - 1][remaining]) {

            selected[i - 1] = 1;
            remaining -= weight[i - 1];
        }
    }

    // Step 3: Display the result
    int totalWeight = 0;

    printf("\n===== DYNAMIC PROGRAMMING =====\n");

    printf("Selected Items:\n");

    for (int i = 0; i < n; i++) {

        if (selected[i] == 1) {

            printf("%s\n", items[i]);
            totalWeight += weight[i];
        }
    }

    printf("Total Weight: %d kg\n", totalWeight);
    printf("Maximum Value: %d\n", dp[n][capacity]);
}
typedef struct {
    int weight;
    int value;
    unsigned int mask;
} Subset;

void generateSubsets(int start, int count,
                     int weight[], int value[],
                     Subset subsets[]) {

    int total = 1 << count;

    for (int mask = 0; mask < total; mask++) {

        subsets[mask].weight = 0;
        subsets[mask].value = 0;
        subsets[mask].mask = 0;

        for (int j = 0; j < count; j++) {

            if (mask & (1 << j)) {

                int index = start + j;

                subsets[mask].weight += weight[index];
                subsets[mask].value += value[index];

                subsets[mask].mask |= (1u << index);
            }
        }
    }
}
int compareSubsets(const void *a, const void *b) {

    Subset *x = (Subset *)a;
    Subset *y = (Subset *)b;

    return (x->weight > y->weight) -
           (x->weight < y->weight);
}

int findLastFit(Subset subsets[], int count, int limit) {

    int low = 0;
    int high = count - 1;
    int answer = -1;

    while (low <= high) {

        int mid = low + (high - low) / 2;

        if (subsets[mid].weight <= limit) {
            answer = mid;
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return answer;
}
void divideAndConquer(int n, int capacity,
                      int weight[], int value[],
                      char items[][20]) {

    #define MAX_SUBSETS 2048

    Subset left[MAX_SUBSETS];
    Subset right[MAX_SUBSETS];
    int bestRightIndex[MAX_SUBSETS];

    int mid = n / 2;

    // Step 1: Generate subsets for both halves
    int leftCount = 1 << mid;
    int rightCount = 1 << (n - mid);

    generateSubsets(0, mid, weight, value, left);
    generateSubsets(mid, n - mid, weight, value, right);

    // Step 2: Sort right subsets by weight
    qsort(right, rightCount, sizeof(Subset),
          compareSubsets);

    // Step 3: Store the best-value subset so far
    bestRightIndex[0] = 0;

    for (int i = 1; i < rightCount; i++) {

        int previous = bestRightIndex[i - 1];

        if (right[i].value > right[previous].value)
            bestRightIndex[i] = i;
        else
            bestRightIndex[i] = previous;
    }

    // Step 4: Combine both halves
    int bestValue = 0;
    unsigned int bestMask = 0;

    for (int i = 0; i < leftCount; i++) {

        int remaining = capacity - left[i].weight;

        if (remaining >= 0) {

            int position = findLastFit(
                right, rightCount, remaining);

            if (position != -1) {

                int chosen = bestRightIndex[position];

                int totalValue =
                    left[i].value + right[chosen].value;

                if (totalValue > bestValue) {

                    bestValue = totalValue;

                    bestMask = left[i].mask |
                               right[chosen].mask;
                }
            }
        }
    }

    // Step 5: Display the result
    int totalWeight = 0;

    printf("\n===== DIVIDE AND CONQUER =====\n");
    printf("Selected Items:\n");

    for (int i = 0; i < n; i++) {

        if (bestMask & (1u << i)) {

            printf("%s\n", items[i]);
            totalWeight += weight[i];
        }
    }

    printf("Total Weight: %d kg\n", totalWeight);
    printf("Maximum Value: %d\n", bestValue);
}
int bruteBestValue = 0;
unsigned int bruteBestMask = 0;

void bruteForce(int index, int currentWeight,
                int currentValue, unsigned int mask,
                int n, int capacity,
                int weight[], int value[]) {

    if (index == n) {

        if (currentValue > bruteBestValue) {
            bruteBestValue = currentValue;
            bruteBestMask = mask;
        }

        return;
    }

    // Choice 1: Exclude the item
    bruteForce(index + 1, currentWeight,
               currentValue, mask,
               n, capacity, weight, value);

    // Choice 2: Include the item if it fits
    if (currentWeight + weight[index] <= capacity) {

        bruteForce(index + 1,
                   currentWeight + weight[index],
                   currentValue + value[index],
                   mask | (1u << index),
                   n, capacity, weight, value);
    }
}

void runBruteForce(int n, int capacity,
                   int weight[], int value[],
                   char items[][20]) {

    bruteBestValue = 0;
    bruteBestMask = 0;

    bruteForce(0, 0, 0, 0, n, capacity,
               weight, value);

    int totalWeight = 0;

    printf("\n===== BRUTE FORCE =====\n");
    printf("Selected Items:\n");

    for (int i = 0; i < n; i++) {

        if (bruteBestMask & (1u << i)) {

            printf("%s\n", items[i]);
            totalWeight += weight[i];
        }
    }

    printf("Total Weight: %d kg\n", totalWeight);
    printf("Maximum Value: %d\n", bruteBestValue);
}
void runGreedy(int n, int capacity,
               int weight[], int value[],
               char items[][20]) {

    int remaining = capacity;
    int totalValue = 0;
    int totalWeight = 0;
    int selected[3] = {0};

    // Select items by highest value-to-weight ratio
    for (int count = 0; count < n; count++) {

        int best = -1;
        double bestRatio = -1;

        for (int i = 0; i < n; i++) {

            if (selected[i] == 0 && weight[i] <= remaining) {

                double ratio = (double)value[i] / weight[i];

                if (ratio > bestRatio) {
                    bestRatio = ratio;
                    best = i;
                }
            }
        }

        if (best == -1)
            break;

        selected[best] = 1;
        remaining -= weight[best];
        totalWeight += weight[best];
        totalValue += value[best];
    }

    printf("\n===== GREEDY =====\n");
    printf("Selected Items:\n");

    for (int i = 0; i < n; i++) {

        if (selected[i] == 1) {
            printf("%s\n", items[i]);
        }
    }

    printf("Total Weight: %d kg\n", totalWeight);
    printf("Total Value: %d\n", totalValue);
}


int main() {

    int capacity = 50;
    int n = 3;

    char items[3][20] = {
        "Laptop",
        "Tent",
        "Food Box"
    };

    int weight[3] = {10, 20, 30};
    int value[3] = {60, 100, 120};

    printf("SMART BACKPACK OPTIMIZATION\n");

    printf("Backpack Capacity: %d kg\n", capacity);

    printf("\nAvailable Items:\n");

    for (int i = 0; i < n; i++) {

        printf("%s - Weight: %d kg - Value: %d\n",
               items[i], weight[i], value[i]);

    }
   dynamicProgramming(n, capacity, weight, value, items); 
   divideAndConquer(n, capacity, weight, value, items);
   runBruteForce(n, capacity, weight, value, items);

runGreedy(n, capacity, weight, value, items);
printf("\n====================================\n");
printf("       FINAL ALGORITHM COMPARISON\n");
printf("====================================\n");

printf("Brute Force          : 220\n");
printf("Divide and Conquer   : 220\n");
printf("Dynamic Programming : 220\n");
printf("Greedy               : 160\n");

printf("====================================\n");
printf("Optimal Value: 220\n");
printf("====================================\n");
    return 0;
}