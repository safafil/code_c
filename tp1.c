#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== Structure Partition (PDT) ===== */
typedef struct {
    int id;
    int size;
    int free; // 1 = Free, 0 = Busy
    char progName[20];
} Partition;

/* ===== Structure Queue Node ===== */
typedef struct node {
    char name[20];
    int size;
    int time;
    struct node *next;
} Node;

/* ===== Create Queue Node ===== */
Node* createNode(char name[], int size, int time) {
    Node* n = (Node*)malloc(sizeof(Node));
    strcpy(n->name, name);
    n->size = size;
    n->time = time;
    n->next = NULL;
    return n;
}

/* ===== Add to Queue ===== */
void enqueue(Node **head, char name[], int size, int time) {
    Node *n = createNode(name, size, time);
    if(*head == NULL) {
        *head = n;
    } else {
        Node *temp = *head;
        while(temp->next != NULL)
            temp = temp->next;
        temp->next = n;
    }
}

/* ===== Display PDT (like course example) ===== */
void displayPDT(Partition pdt[], int n) {
    printf("\n=========== PDT ===========\n");
    printf("Part\tSize\tState\tProgram\n");
    for(int i = 0; i < n; i++) {
        printf("%d\t%d\t%s\t%s\n",
               pdt[i].id,
               pdt[i].size,
               pdt[i].free ? "Free" : "Busy",
               pdt[i].free ? "---" : pdt[i].progName);
    }
}

/* ===== Display Queue as List ===== */
void displayQueue(Node *head) {
    printf("\n====== Queue (List) ======\n");
    Node *temp = head;
    while(temp != NULL) {
        printf("[ %s | %d | %d ] -> ",
               temp->name,
               temp->size,
               temp->time);
        temp = temp->next;
    }
    printf("NULL\n");
}

/* ===== First Fit ===== */
void firstFit(Partition pdt[], int np, Node **head) {
    Node *curr = *head;
    Node *prev = NULL;

    while(curr != NULL) {
        int allocated = 0;

        for(int i = 0; i < np; i++) {
            if(pdt[i].free && pdt[i].size >= curr->size) {
                pdt[i].free = 0;
                strcpy(pdt[i].progName, curr->name);

                // remove node from queue
                if(prev == NULL)
                    *head = curr->next;
                else
                    prev->next = curr->next;

                Node *toDelete = curr;
                curr = curr->next;
                free(toDelete);

                allocated = 1;
                break;
            }
        }

        if(!allocated) {
            prev = curr;
            curr = curr->next;
        }
    }
}

/* ===== Main ===== */
int main() {
    int np, nq;
    Partition pdt[20];
    Node *queue = NULL;
    char name[20];
    int size, time;

    /* === Memory Input === */
    printf("Enter number of partitions: ");
    scanf("%d", &np);

    for(int i = 0; i < np; i++) {
        pdt[i].id = i + 1;
        printf("Size of partition %d: ", i + 1);
        scanf("%d", &pdt[i].size);
        pdt[i].free = 1;
        strcpy(pdt[i].progName, "---");
    }

    /* === Queue Input === */
    printf("\nEnter number of programs: ");
    scanf("%d", &nq);

    for(int i = 0; i < nq; i++) {
        printf("Program name: ");
        scanf("%s", name);
        printf("Program size: ");
        scanf("%d", &size);
        printf("Execution time: ");
        scanf("%d", &time);

        enqueue(&queue, name, size, time);
    }

    /* === Before Allocation === */
    displayPDT(pdt, np);
    displayQueue(queue);

    /* === First Fit === */
    firstFit(pdt, np, &queue);

    /* === After Allocation === */
    printf("\n=== After First Fit ===");
    displayPDT(pdt, np);
    displayQueue(queue);

    return 0;
}
