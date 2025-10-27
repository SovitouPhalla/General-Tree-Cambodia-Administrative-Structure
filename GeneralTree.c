#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cambodia Administrative Structure Levels
#define COUNTRY_LEVEL 0
#define PROVINCE_LEVEL 1
#define DISTRICT_LEVEL 2
#define COMMUNE_LEVEL 3
#define VILLAGE_LEVEL 4
#define MAX_NAME_LENGTH 100
#define MAX_CHILDREN 50

// Administrative node structure
typedef struct AdminNode {
    char name[MAX_NAME_LENGTH];
    char id[20];
    int level;
    struct AdminNode* parent;
    struct AdminNode* children[MAX_CHILDREN];
    int childCount;
} AdminNode;

// Function prototypes
AdminNode* createNode(const char* name, const char* id, int level);
void addChild(AdminNode* parent, AdminNode* child);
//List children of X
void listChildren(AdminNode* node);
// Count Descendants of X
int countDescendants(AdminNode* node);
// Find Parent of X
AdminNode* findParent(AdminNode* node);
// Path to Root
void pathToRoot(AdminNode* node);
// Level Listing
void levelListing(AdminNode* root, int targetLevel);
void levelListingHelper(AdminNode* node, int targetLevel, int currentLevel);
// Search by Name/ID
AdminNode* searchByName(AdminNode* root, const char* name);
AdminNode* searchByID(AdminNode* root, const char* id);
// Reparent Subtree
void reparentSubtree(AdminNode* nodeToMove, AdminNode* newParent);
void displayTree(AdminNode* root, int depth);
AdminNode* buildCambodiaTree();
void displayMenu();
void freeTree(AdminNode* root);

// Create a new administrative node
AdminNode* createNode(const char* name, const char* id, int level) {
    AdminNode* newNode = (AdminNode*)malloc(sizeof(AdminNode));
    if (!newNode) {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    
    strncpy(newNode->name, name, MAX_NAME_LENGTH - 1);
    newNode->name[MAX_NAME_LENGTH - 1] = '\0';
    strncpy(newNode->id, id, 19);
    newNode->id[19] = '\0';
    newNode->level = level;
    newNode->parent = NULL;
    newNode->childCount = 0;
    
    for (int i = 0; i < MAX_CHILDREN; i++) {
        newNode->children[i] = NULL;
    }
    
    return newNode;
}

// Add child to parent node
void addChild(AdminNode* parent, AdminNode* child) {
    if (!parent || !child || parent->childCount >= MAX_CHILDREN) {
        printf("Cannot add child: invalid parameters or parent full\n");
        return;
    }
    
    parent->children[parent->childCount] = child;
    child->parent = parent;
    parent->childCount++;
}

// Operation 1: List children of X
void listChildren(AdminNode* node) {
    if (!node) {
        printf("Node not found!\n");
        return;
    }
    
    printf("\n=== Children of %s ===\n", node->name);
    if (node->childCount == 0) {
        printf("No children found.\n");
        return;
    }
    
    for (int i = 0; i < node->childCount; i++) {
        printf("%d. %s (ID: %s)\n", i + 1, 
               node->children[i]->name, node->children[i]->id);
    }
    printf("Total children: %d\n", node->childCount);
}

// Operation 2: Count descendants of X
int countDescendants(AdminNode* node) {
    if (!node) return 0;
    
    int count = 0;
    for (int i = 0; i < node->childCount; i++) {
        count += 1 + countDescendants(node->children[i]);
    }
    return count;
}

// Operation 3: Find parent of X
AdminNode* findParent(AdminNode* node) {
    if (!node) {
        printf("Node not found!\n");
        return NULL;
    }
    
    if (!node->parent) {
        printf("%s is the root node (no parent).\n", node->name);
        return NULL;
    }
    
    printf("Parent of %s is: %s (ID: %s)\n", 
           node->name, node->parent->name, node->parent->id);
    return node->parent;
}

// Operation 4: Path to root
void pathToRoot(AdminNode* node) {
    if (!node) {
        printf("Node not found!\n");
        return;
    }
    
    printf("\n=== Path from %s to Root ===\n", node->name);
    AdminNode* current = node;
    int level = 0;
    
    while (current) {
        for (int i = 0; i < level; i++) printf("  ");
        printf("%s (ID: %s, Level: %d)\n", 
               current->name, current->id, current->level);
        current = current->parent;
        level++;
    }
}

// Operation 5: Level listing
void levelListing(AdminNode* root, int targetLevel) {
    if (!root) {
        printf("Tree is empty!\n");
        return;
    }
    
    const char* levelNames[] = {"Country", "Province/Capital", "District/Khan", 
                               "Commune/Sangkat", "Village"};
    
    printf("\n=== All %s (Level %d) ===\n", 
           levelNames[targetLevel], targetLevel);
    levelListingHelper(root, targetLevel, 0);
}

void levelListingHelper(AdminNode* node, int targetLevel, int currentLevel) {
    if (!node) return;
    
    if (currentLevel == targetLevel) {
        printf("- %s (ID: %s)\n", node->name, node->id);
        return;
    }
    
    for (int i = 0; i < node->childCount; i++) {
        levelListingHelper(node->children[i], targetLevel, currentLevel + 1);
    }
}

// Operation 6: Search by name
AdminNode* searchByName(AdminNode* root, const char* name) {
    if (!root || !name) return NULL;
    
    if (strcmp(root->name, name) == 0) {
        return root;
    }
    
    for (int i = 0; i < root->childCount; i++) {
        AdminNode* result = searchByName(root->children[i], name);
        if (result) return result;
    }
    
    return NULL;
}

// Search by ID
AdminNode* searchByID(AdminNode* root, const char* id) {
    if (!root || !id) return NULL;
    
    if (strcmp(root->id, id) == 0) {
        return root;
    }
    
    for (int i = 0; i < root->childCount; i++) {
        AdminNode* result = searchByID(root->children[i], id);
        if (result) return result;
    }
    
    return NULL;
}

// Operation 7: Reparent subtree
void reparentSubtree(AdminNode* nodeToMove, AdminNode* newParent) {
    if (!nodeToMove || !newParent) {
        printf("Invalid nodes for reparenting!\n");
        return;
    }
    
    if (nodeToMove->parent == NULL) {
        printf("Cannot move root node!\n");
        return;
    }
    
    // Remove from old parent
    AdminNode* oldParent = nodeToMove->parent;
    for (int i = 0; i < oldParent->childCount; i++) {
        if (oldParent->children[i] == nodeToMove) {
            // Shift remaining children
            for (int j = i; j < oldParent->childCount - 1; j++) {
                oldParent->children[j] = oldParent->children[j + 1];
            }
            oldParent->children[oldParent->childCount - 1] = NULL;
            oldParent->childCount--;
            break;
        }
    }
    
    // Add to new parent
    addChild(newParent, nodeToMove);
    
    printf("Successfully moved %s from %s to %s\n", 
           nodeToMove->name, oldParent->name, newParent->name);
}

// Display tree structure
void displayTree(AdminNode* root, int depth) {
    if (!root) return;
    
    for (int i = 0; i < depth; i++) {
        printf("  ");
    }
    printf("└─ %s (ID: %s, Level: %d)\n", root->name, root->id, root->level);
    
    for (int i = 0; i < root->childCount; i++) {
        displayTree(root->children[i], depth + 1);
    }
}

// Build sample Cambodia administrative tree
AdminNode* buildCambodiaTree() {
    // Root: Cambodia
    AdminNode* cambodia = createNode("Cambodia", "KH", COUNTRY_LEVEL);
    
    // Level 1: Provinces and Phnom Penh
    AdminNode* phnomPenh = createNode("Phnom Penh", "PP", PROVINCE_LEVEL);
    AdminNode* siemReap = createNode("Siem Reap Province", "SR", PROVINCE_LEVEL);
    AdminNode* battambang = createNode("Battambang Province", "BB", PROVINCE_LEVEL);
    
    addChild(cambodia, phnomPenh);
    addChild(cambodia, siemReap);
    addChild(cambodia, battambang);
    
    // Level 2: Districts/Khan under Phnom Penh
    AdminNode* chamkarMon = createNode("Chamkar Mon", "PP01", DISTRICT_LEVEL);
    AdminNode* daunPenh = createNode("Daun Penh", "PP02", DISTRICT_LEVEL);
    AdminNode* prampir = createNode("Prampir Meakkakra", "PP03", DISTRICT_LEVEL);
    
    addChild(phnomPenh, chamkarMon);
    addChild(phnomPenh, daunPenh);
    addChild(phnomPenh, prampir);
    
    // Level 2: Districts under Siem Reap
    AdminNode* siemReapCity = createNode("Siem Reap City", "SR01", DISTRICT_LEVEL);
    AdminNode* angkor = createNode("Angkor Chum", "SR02", DISTRICT_LEVEL);
    
    addChild(siemReap, siemReapCity);
    addChild(siemReap, angkor);
    
    // Level 3: Sangkats under Chamkar Mon
    AdminNode* toulSvayPrey = createNode("Sangkat Toul Svay Prey I", "PP0101", COMMUNE_LEVEL);
    AdminNode* tongLePchum = createNode("Sangkat Tonle Bassac", "PP0102", COMMUNE_LEVEL);
    
    addChild(chamkarMon, toulSvayPrey);
    addChild(chamkarMon, tongLePchum);
    
    // Level 3: Sangkats under Daun Penh
    AdminNode* phsarKandal = createNode("Sangkat Phsar Kandal I", "PP0201", COMMUNE_LEVEL);
    AdminNode* cheyChumneas = createNode("Sangkat Chey Chumneas", "PP0202", COMMUNE_LEVEL);
    
    addChild(daunPenh, phsarKandal);
    addChild(daunPenh, cheyChumneas);
    
    // Level 3: Communes under Siem Reap City
    AdminNode* salaKomraeuk = createNode("Sala Komraeuk", "SR0101", COMMUNE_LEVEL);
    AdminNode* svaydangkum = createNode("Svay Dangkum", "SR0102", COMMUNE_LEVEL);
    
    addChild(siemReapCity, salaKomraeuk);
    addChild(siemReapCity, svaydangkum);
    
    // Level 4: Villages under some communes
    AdminNode* village1 = createNode("Phum Toul Svay Prey", "PP010101", VILLAGE_LEVEL);
    AdminNode* village2 = createNode("Phum Boeng Keng Kong", "PP010102", VILLAGE_LEVEL);
    
    addChild(toulSvayPrey, village1);
    addChild(toulSvayPrey, village2);
    
    AdminNode* village3 = createNode("Phum Phsar Kandal", "PP020101", VILLAGE_LEVEL);
    addChild(phsarKandal, village3);
    
    AdminNode* village4 = createNode("Phum Sala Komraeuk", "SR010101", VILLAGE_LEVEL);
    AdminNode* village5 = createNode("Phum Wat Bo", "SR010102", VILLAGE_LEVEL);
    
    addChild(salaKomraeuk, village4);
    addChild(salaKomraeuk, village5);
    
    return cambodia;
}

// Display operation menu
void displayMenu() {
    printf("\n=== Cambodia Administrative Tree Operations ===\n");
    printf("1. List children of administrative unit\n");
    printf("2. Count descendants of administrative unit\n");
    printf("3. Find parent of administrative unit\n");
    printf("4. Show path to root\n");
    printf("5. List all units at specific level\n");
    printf("6. Search by name\n");
    printf("7. Search by ID\n");
    printf("8. Reparent subtree (move unit)\n");
    printf("9. Display entire tree structure\n");
    printf("0. Exit\n");
    printf("Choose an operation: ");
}

// Free tree memory
void freeTree(AdminNode* root) {
    if (!root) return;
    
    for (int i = 0; i < root->childCount; i++) {
        freeTree(root->children[i]);
    }
    
    free(root);
}

int main() {
    printf("Cambodia Administrative Structure - General Tree Implementation\n");
    printf("==============================================================\n\n");
    
    // Build the tree
    AdminNode* cambodiaTree = buildCambodiaTree();
    if (!cambodiaTree) {
        printf("Failed to build Cambodia tree!\n");
        return 1;
    }
    
    int choice;
    char searchName[MAX_NAME_LENGTH];
    char searchID[20];
    char moveNodeName[MAX_NAME_LENGTH];
    char newParentName[MAX_NAME_LENGTH];
    int level;
    AdminNode* foundNode;
    AdminNode* moveNode;
    AdminNode* newParent;
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // consume newline
        
        switch (choice) {
            case 1:
                printf("Enter name of administrative unit: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = 0; // remove newline
                
                foundNode = searchByName(cambodiaTree, searchName);
                if (foundNode) {
                    listChildren(foundNode);
                } else {
                    printf("Administrative unit '%s' not found!\n", searchName);
                }
                break;
                
            case 2:
                printf("Enter name of administrative unit: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                
                foundNode = searchByName(cambodiaTree, searchName);
                if (foundNode) {
                    int descendants = countDescendants(foundNode);
                    printf("Total descendants of %s: %d\n", foundNode->name, descendants);
                } else {
                    printf("Administrative unit '%s' not found!\n", searchName);
                }
                break;
                
            case 3:
                printf("Enter name of administrative unit: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                
                foundNode = searchByName(cambodiaTree, searchName);
                if (foundNode) {
                    findParent(foundNode);
                } else {
                    printf("Administrative unit '%s' not found!\n", searchName);
                }
                break;
                
            case 4:
                printf("Enter name of administrative unit: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                
                foundNode = searchByName(cambodiaTree, searchName);
                if (foundNode) {
                    pathToRoot(foundNode);
                } else {
                    printf("Administrative unit '%s' not found!\n", searchName);
                }
                break;
                
            case 5:
                printf("Enter level (0=Country, 1=Province, 2=District, 3=Commune, 4=Village): ");
                scanf("%d", &level);
                
                if (level >= 0 && level <= 4) {
                    levelListing(cambodiaTree, level);
                } else {
                    printf("Invalid level! Please enter 0-4.\n");
                }
                break;
                
            case 6:
                printf("Enter name to search: ");
                fgets(searchName, sizeof(searchName), stdin);
                searchName[strcspn(searchName, "\n")] = 0;
                
                foundNode = searchByName(cambodiaTree, searchName);
                if (foundNode) {
                    printf("Found: %s (ID: %s, Level: %d)\n", 
                           foundNode->name, foundNode->id, foundNode->level);
                } else {
                    printf("Administrative unit '%s' not found!\n", searchName);
                }
                break;
                
            case 7:
                printf("Enter ID to search: ");
                fgets(searchID, sizeof(searchID), stdin);
                searchID[strcspn(searchID, "\n")] = 0;
                
                foundNode = searchByID(cambodiaTree, searchID);
                if (foundNode) {
                    printf("Found: %s (ID: %s, Level: %d)\n", 
                           foundNode->name, foundNode->id, foundNode->level);
                } else {
                    printf("Administrative unit with ID '%s' not found!\n", searchID);
                }
                break;
                
            case 8:
                printf("Enter name of unit to move: ");
                fgets(moveNodeName, sizeof(moveNodeName), stdin);
                moveNodeName[strcspn(moveNodeName, "\n")] = 0;
                
                printf("Enter name of new parent: ");
                fgets(newParentName, sizeof(newParentName), stdin);
                newParentName[strcspn(newParentName, "\n")] = 0;
                
                moveNode = searchByName(cambodiaTree, moveNodeName);
                newParent = searchByName(cambodiaTree, newParentName);
                
                if (moveNode && newParent) {
                    reparentSubtree(moveNode, newParent);
                } else {
                    printf("One or both administrative units not found!\n");
                }
                break;
                
            case 9:
                printf("\n=== Complete Cambodia Administrative Tree ===\n");
                displayTree(cambodiaTree, 0);
                break;
                
            case 0:
                printf("Exiting program. Goodbye!\n");
                freeTree(cambodiaTree);
                return 0;
                
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
        
        printf("\nPress Enter to continue...");
        getchar();
    }
    
    return 0;
}
