#include <stdio.h>

struct Student {
    int id;
    char name[20];
    float marks;
};

int main() {
    struct Student s[50];
    int count = 0, choice, searchId, i;

    while (1) {
        printf("\n1. Add 2. Display 3. Search 4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 4) break;

        switch (choice) {
            case 1:
                printf("Enter ID, Name, Marks: ");
                scanf("%d %s %f", &s[count].id, s[count].name, &s[count].marks);
                count++;
                break;
            case 2:
                for (i = 0; i < count; i++) {
                    printf("ID: %d | Name: %s | Marks: %.1f\n", s[i].id, s[i].name, s[i].marks);
                }
                break;
            case 3:
                printf("Enter ID to search: ");
                scanf("%d", &searchId);
                for (i = 0; i < count; i++) {
                    if (s[i].id == searchId) {
                        printf("Found! Name: %s | Marks: %.1f\n", s[i].name, s[i].marks);
                        break;
                    }
                }
                if (i == count) printf("Not found.\n");
                break;
        }
    }
    return 0;
}