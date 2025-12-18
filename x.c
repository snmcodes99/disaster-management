/*
Q10. Write a C program to implement BFS graph traversal algorithm.

Name: Sahil Negi
Roll No: 48
Section: A1
*/

#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct Node
{
    int vertex;
    struct Node *next;
};

struct Node *adjList[MAX];
int queue[MAX], front = -1, rear = -1;

struct Node *createNode(int v)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

void addEdge(int src, int dest)
{
    struct Node *newNode = createNode(dest);
    newNode->next = adjList[src];
    adjList[src] = newNode;

    newNode = createNode(src);
    newNode->next = adjList[dest];
    adjList[dest] = newNode;
}

void enqueue(int v)
{
    if (rear == MAX - 1)
        return;
    if (front == -1)
        front = 0;
    queue[++rear] = v;
}

int dequeue()
{
    if (front == -1 || front > rear)
        return -1;
    return queue[front++];
}

void BFS(int start, int V)
{
    int visited[MAX] = {0};
    front = rear = -1;
    enqueue(start);
    visited[start] = 1;

    printf("BFS Traversal: ");
    while (front <= rear)
    {
        int curr = dequeue();
        printf("%d ", curr);

        struct Node *temp = adjList[curr];
        while (temp != NULL)
        {
            if (!visited[temp->vertex])
            {
                enqueue(temp->vertex);
                visited[temp->vertex] = 1;
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

int main()
{
    int V, E, choice;
    printf("Enter number of vertices: ");
    scanf("%d", &V);

    for (int i = 0; i < V; i++)
        adjList[i] = NULL;

    do
    {
        printf("\n1. Add Edge\n2. Perform BFS\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            int s, d;
            printf("Enter source and destination: ");
            scanf("%d %d", &s, &d);
            addEdge(s, d);
        }
        else if (choice == 2)
        {
            int start;
            printf("Enter starting node: ");
            scanf("%d", &start);
            BFS(start, V);
        }
        else if (choice == 3)
        {
            printf("Exiting...\n");
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 3);

    return 0;
}
