
#include <stdio.h>
#include <string.h>

#define MAX_LOCATIONS 20
#define INF 999999

typedef struct {
    char name[100];
} Location;

Location locations[MAX_LOCATIONS];
int graph[MAX_LOCATIONS][MAX_LOCATIONS];
int locationCount = 8;

void initializeCampus();
void displayMenu();
void displayLocations();
void displayConnections();
void dijkstra(int start, int destination);
void primMST();
void addRoad(int u, int v, int distance);
int readInt(char message[], int min, int max);
int selectLocation(char message[]);
void returnToMenu();

int main() {
    int choice;
    int start, destination;

    initializeCampus();

    while (1) {
        displayMenu();

        choice = readInt("Enter your choice: ", 0, 4);

        switch (choice) {
            case 1:
                displayLocations();
                returnToMenu();
                break;

            case 2:
                displayConnections();
                returnToMenu();
                break;

            case 3:
                printf("\n========== FIND SHORTEST ROUTE ==========\n");

                start = selectLocation("Select starting location: ");

                if (start == -1) {
                    break;
                }

                destination = selectLocation("Select destination: ");

                if (destination == -1) {
                    break;
                }

                if (start == destination) {
                    printf("\nStarting and destination locations are the same.\n");
                    returnToMenu();
                    break;
                }

                dijkstra(start, destination);
                returnToMenu();
                break;

            case 4:
                primMST();
                returnToMenu();
                break;

            case 0:
                printf("\nThank you for using University Navigation System!\n");
                return 0;
        }
    }

    return 0;
}

void initializeCampus() {
    int i, j;

    strcpy(locations[0].name, "Main Gate");
    strcpy(locations[1].name, "Administration Building");
    strcpy(locations[2].name, "Academic Building");
    strcpy(locations[3].name, "CSE Department");
    strcpy(locations[4].name, "Library");
    strcpy(locations[5].name, "Cafeteria");
    strcpy(locations[6].name, "Hostel");
    strcpy(locations[7].name, "Playground");

    for (i = 0; i < MAX_LOCATIONS; i++) {
        for (j = 0; j < MAX_LOCATIONS; j++) {
            if (i == j)
                graph[i][j] = 0;
            else
                graph[i][j] = -1;
        }
    }

    addRoad(0, 1, 120);
    addRoad(0, 2, 200);
    addRoad(1, 2, 100);
    addRoad(1, 5, 180);
    addRoad(2, 3, 80);
    addRoad(2, 4, 150);
    addRoad(3, 4, 90);
    addRoad(3, 6, 250);
    addRoad(4, 5, 110);
    addRoad(4, 7, 220);
    addRoad(5, 6, 160);
    addRoad(6, 7, 300);
}

void addRoad(int u, int v, int distance) {
    graph[u][v] = distance;
    graph[v][u] = distance;
}

void displayMenu() {
    printf("\n============================================\n");
    printf("          UNIVERSITY NAVIGATION SYSTEM      \n");
    printf("============================================\n");
    printf("1. View All Campus Locations\n");
    printf("2. View Campus Connections\n");
    printf("3. Find Shortest Route (Dijkstra)\n");
    printf("4. Find Minimum Campus Network (Prim)\n");
    printf("0. Exit\n");
    printf("============================================\n");
}

int readInt(char message[], int min, int max) {
    int value;
    int result;
    char extra;

    while (1) {
        printf("%s", message);

        result = scanf("%d", &value);

        if (result == 1) {
            if (scanf("%c", &extra) == 1 && extra != '\n') {
                while (extra != '\n' && scanf("%c", &extra) == 1);
                printf("Invalid input. Please enter a number.\n");
                continue;
            }

            if (value >= min && value <= max) {
                return value;
            }
        } else {
            while (scanf("%c", &extra) == 1 && extra != '\n');
        }

        printf("Please enter a number between %d and %d.\n", min, max);
    }
}

void displayLocations() {
    int i;

    printf("\n========== CAMPUS LOCATIONS ==========\n");

    for (i = 0; i < locationCount; i++) {
        printf("%d. %s\n", i + 1, locations[i].name);
    }

    printf("======================================\n");
}

void displayConnections() {
    int i, j;

    printf("\n========== CAMPUS CONNECTIONS ==========\n");

    for (i = 0; i < locationCount; i++) {
        for (j = i + 1; j < locationCount; j++) {
            if (graph[i][j] != -1) {
                printf("%s <--> %s : %d meters\n",
                       locations[i].name,
                       locations[j].name,
                       graph[i][j]);
            }
        }
    }

    printf("========================================\n");
}

int selectLocation(char message[]) {
    displayLocations();
    printf("0. Main Menu\n");

    return readInt(message, 0, locationCount) - 1;
}

void returnToMenu() {
    printf("\n0. Main Menu\n");
    readInt("Enter 0 to return: ", 0, 0);
}

void dijkstra(int start, int destination) {
    int distance[MAX_LOCATIONS];
    int visited[MAX_LOCATIONS] = {0};
    int parent[MAX_LOCATIONS];

    int i, j, u, minDistance;
    int path[MAX_LOCATIONS];
    int pathCount = 0;

    for (i = 0; i < locationCount; i++) {
        distance[i] = INF;
        parent[i] = -1;
    }

    distance[start] = 0;

    for (i = 0; i < locationCount; i++) {
        minDistance = INF;
        u = -1;

        for (j = 0; j < locationCount; j++) {
            if (!visited[j] && distance[j] < minDistance) {
                minDistance = distance[j];
                u = j;
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = 1;

        if (u == destination) {
            break;
        }

        for (j = 0; j < locationCount; j++) {
            if (graph[u][j] != -1 && !visited[j]) {
                if (distance[u] + graph[u][j] < distance[j]) {
                    distance[j] = distance[u] + graph[u][j];
                    parent[j] = u;
                }
            }
        }
    }

    printf("\n========== SHORTEST ROUTE ==========\n");

    if (distance[destination] == INF) {
        printf("No route available between these locations.\n");
        return;
    }

    u = destination;

    while (u != -1) {
        path[pathCount++] = u;
        u = parent[u];
    }

    printf("Starting Point: %s\n", locations[start].name);
    printf("Destination: %s\n", locations[destination].name);

    printf("\nShortest Route:\n");

    for (i = pathCount - 1; i >= 0; i--) {
        printf("%s", locations[path[i]].name);

        if (i > 0) {
            printf(" -> ");
        }
    }

    printf("\n\nTotal Distance: %d meters\n", distance[destination]);
    printf("====================================\n");
}

void primMST() {
    int parent[MAX_LOCATIONS];
    int key[MAX_LOCATIONS];
    int visited[MAX_LOCATIONS] = {0};

    int i, j, u, minKey;
    int totalDistance = 0;

    for (i = 0; i < locationCount; i++) {
        key[i] = INF;
        parent[i] = -1;
    }

    key[0] = 0;

    for (i = 0; i < locationCount; i++) {
        minKey = INF;
        u = -1;

        for (j = 0; j < locationCount; j++) {
            if (!visited[j] && key[j] < minKey) {
                minKey = key[j];
                u = j;
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = 1;

        for (j = 0; j < locationCount; j++) {
            if (graph[u][j] != -1 &&
                !visited[j] &&
                graph[u][j] < key[j]) {

                key[j] = graph[u][j];
                parent[j] = u;
            }
        }
    }

    for (i = 0; i < locationCount; i++) {
        if (!visited[i]) {
            printf("\nThe campus network is disconnected.\n");
            return;
        }
    }

    printf("\n========== MINIMUM CAMPUS NETWORK ==========\n");
    printf("Minimum connections required:\n\n");

    for (i = 1; i < locationCount; i++) {
        printf("%s <--> %s : %d meters\n",
               locations[parent[i]].name,
               locations[i].name,
               graph[i][parent[i]]);

        totalDistance += graph[i][parent[i]];
    }

    printf("\nTotal Minimum Network Distance: %d meters\n", totalDistance);
    printf("============================================\n");
}
