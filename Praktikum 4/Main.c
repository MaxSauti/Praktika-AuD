#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Node {
    int keys[3];
    int numKeys;
    struct Node *next[4];
    int isLeaf;
};

struct Node *createNode(int isLeaf) {
    struct Node *newNode = malloc(sizeof(struct Node));
    newNode->isLeaf = isLeaf;
    newNode->numKeys = 0;
    for (int i = 0; i < 4; i++) {
        newNode->next[i] = NULL;
    }
    return newNode;
}

void insertIntoNode(struct Node *node, int key) {
    int i = node->numKeys - 1;

    while(i >= 0 && node->keys[i] > key)
    {
        node->keys[i + 1] = node->keys[i];
        i--;
    }

    node->keys[i + 1] = key;
    node->numKeys++;
}

void splitChild(struct Node *parent, int childIndex) {
    struct Node *child = parent->next[childIndex];
    struct Node *right = createNode(child->isLeaf);

    right->keys[0] = child->keys[2];
    right->numKeys = 1;

    if(!child->isLeaf)
    {
        right->next[0] = child->next[2];
        right->next[1] = child->next[3];
    }

    int middle = child->keys[1];

    child->numKeys = 1;

    for(int i = parent->numKeys;
            i > childIndex;
            i--)
    {
        parent->keys[i] = parent->keys[i - 1];
        parent->next[i + 1] =
            parent->next[i];
    }

    parent->keys[childIndex] = middle;
    parent->next[childIndex + 1] = right;

    parent->numKeys++;
}

void insertNonFull(struct Node *node, int key) {
    int i = node->numKeys - 1;

    if(node->isLeaf)
    {
        while(i >= 0 && key < node->keys[i])
        {
            node->keys[i + 1] = node->keys[i];
            i--;
        }

        node->keys[i + 1] = key;
        node->numKeys++;
    }
    else
    {
        while(i >= 0 && key < node->keys[i])
        {
            i--;
        }

        i++;

        if(node->next[i]->numKeys == 3)
        {
            splitChild(node, i);

            if(key > node->keys[i])
            {
                i++;
            }
        }

        insertNonFull(node->next[i], key);
    }
}

void insert(struct Node **root, int key)
{
    struct Node *r = *root;

    if(r->numKeys == 3)
    {
        struct Node *newRoot =
            createNode(0);

        newRoot->next[0] = r;

        splitChild(newRoot, 0);

        *root = newRoot;

        insertNonFull(newRoot, key);
    }
    else
    {
        insertNonFull(r, key);
    }
}

void printSorted(struct Node *node)
{
    if(node == NULL)
        return;

    for(int i = 0; i < node->numKeys; i++)
    {
        if(!node->isLeaf)
            printSorted(node->next[i]);

        printf("%d ", node->keys[i]);
    }

    if(!node->isLeaf)
        printSorted(node->next[node->numKeys]);
}

int search(struct Node *node, int key, int *comparisons)
{
    if(node == NULL)
        return 0;

    int i = 0;

    while(i < node->numKeys)
    {
        (*comparisons)++;

        if(key == node->keys[i])
            return 1;

        if(key < node->keys[i])
            break;

        i++;
    }

    if(node->isLeaf)
        return 0;

    return search(node->next[i], key, comparisons);
}

int height(struct Node *node)
{
    if(node == NULL)
        return 0;

    if(node->isLeaf)
        return 1;

    return 1 + height(node->next[0]);
}

int countNodes(struct Node *node)
{
    if(node == NULL)
        return 0;

    int count = 1;

    if(!node->isLeaf)
    {
        for(int i = 0; i <= node->numKeys; i++)
            count += countNodes(node->next[i]);
    }

    return count;
}

void fillTree(struct Node **root) {
    srand(time(NULL));
    for (int i = 0; i < 500;) {
        int comparisons = 0;
        int value = rand() % 1000;
        if (!search(*root, value, &comparisons)) {
            insert(root, value);
            i++;
        }
    }

}

int main() {
    struct Node *root = createNode(1);
    fillTree(&root);
    printf("Sortierte Ausgabe: ");
    printSorted(root);
    printf("\n\nAnzahl Knoten: %d", countNodes(root));
    printf("\nHöhe des Baumes: %d\n\n", height(root));
    int value;
    int comparisons;

    while(1)
    {
        printf("\nZahl suchen (-1 beendet): ");
        scanf("%d", &value);

        if(value == -1)
            break;

        comparisons = 0;

        if(search(root, value, &comparisons))
            printf("Gefunden (%d Vergleiche)\n", comparisons);
        else
            printf("Nicht gefunden (%d Vergleiche)\n", comparisons);
    }
}