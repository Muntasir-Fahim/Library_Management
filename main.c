#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
    int bookId;
    char bookTitle[100];
    char authorName[100];
    char bookCategory[30];
    int availableCopies;
    int totalCopies;

    struct Book *next;

} book[500];
int bookIndx = 0;

struct Member
{
    int memberId;
    char name[50];
    char studentID[20];
    char discipline[40];
    char phone[20];
} member[500];
int memberIndx = 0;

struct Book *createBookNode()
{
    struct Book *p = (struct Book *)malloc(sizeof(struct Book));

    p->next = NULL;
    return p;
}
struct Book *start = NULL;
struct Book *current = NULL;

// automatic BOOK ID

int loadId()
{
    int id;

    FILE *fptr = fopen("bookId.txt", "r");

    if (fptr == NULL)
        return 1000;

    if (fscanf(fptr, "%d", &id) != 1)
        id = 1000;

    fclose(fptr);
    return id;
}

void saveId(int id)
{
    FILE *fptr = fopen("bookId.txt", "w");

    if (fptr == NULL)
    {
        printf("\nError saving ID");
        return;
    }
    else
        fprintf(fptr, "%d", id);

    fclose(fptr);
}

int assignBookId()
{
    int id = loadId();

    id++;

    saveId(id);
    return id;

} // End auto Book ID

// Start Auto Member ID
int loadMemberId()
{
    int id;

    FILE *fptr = fopen("memberId.txt", "r");

    if (fptr == NULL)
        return 5000;

    if (fscanf(fptr, "%d", &id) != 1)
        id = 5000;

    fclose(fptr);
    return id;
}

void saveMemberId(int id)
{
    FILE *fptr = fopen("memberId.txt", "w");

    if (fptr == NULL)
    {
        printf("\nError saving ID");
        return;
    }
    else
        fprintf(fptr, "%d", id);

    fclose(fptr);
}

int assignMemberId()
{
    int id = loadMemberId();

    id++;

    saveMemberId(id);
    return id;
}
// End auto member ID

void menu()
{
    printf("\n");
    printf("--------------------------\n");
    printf("LIBRARY MANAGEMENT SYSTEM\n");
    printf("--------------------------\n");
    printf("1. BOOK MANAGEMENT\n"); // Done
    printf("2. MEMBERSHIP MANAGEMENT\n");
    printf("3. BORROW BOOK\n");
    printf("4. RETURN BOOK\n");
    printf("5. SEARCH SYSTEM\n");
    printf("6. EXIT\n");
    printf("Select Operation: ");
}

void menuForBookManagement()
{
    printf("\n");
    printf("--------------------------\n");
    printf("BOOK MANAGEMENT\n");
    printf("--------------------------\n");
    printf("1. Add Book\n");
    printf("2. Display all book\n");
    printf("3. Update book\n");
    printf("4. Search book\n");
    printf("5. Delete book\n");
    printf("6. Return to main menu\n");
    printf("Select Operation: ");
}

void menuForMemberManagement()
{
    printf("\n");
    printf("--------------------------\n");
    printf("MEMBERSHIP MANAGEMENT\n");
    printf("--------------------------\n");
    printf("1. Register Member\n");
    printf("2. Display all Member\n");
    printf("3. Update Member Data\n");
    printf("4. Search Member\n");
    printf("5. Delete Member\n");
    printf("6. Return to main menu\n");
    printf("Select Operation: ");
}

// Start load % Save Data
void loadData()
{
    FILE *fptr = fopen("bookLog.txt", "r");

    if (fptr == NULL)
    {
        printf("No existing book...");
        return;
    }

    while (1)
    {
        struct Book *p = createBookNode();
        int result = fscanf(fptr, "%d|%99[^|]|%49[^|]|%29[^|]|%d|%d", &p->bookId, p->bookTitle, p->authorName, p->bookCategory, &p->totalCopies, &p->availableCopies);

        if (result != 6)
        {
            free(p);
            break;
        }

        // node linking
        if (start == NULL)
        {
            start = p;
            current = p;
        }
        else
        {
            current->next = p;
            current = p;
        }
        bookIndx++;
    }

    // while (fscanf(fptr, "%d|%99[^|]|%49[^|]|%29[^|]|%d|%d", &book[bookIndx].bookId, book[bookIndx].bookTitle, book[bookIndx].authorName, book[bookIndx].bookCategory, &book[bookIndx].totalCopies, &book[bookIndx].availableCopies) == 6)
    // {
    //     bookIndx++;
    //     if (bookIndx >= 500)
    //         break;
    // }
    fclose(fptr);

    printf("%d books loaded successfully!\n", bookIndx);
}

void saveData()
{
    FILE *fptr = fopen("bookLog.txt", "w");

    struct Book *temp = start;

    while (temp != NULL)
    {
        fprintf(fptr, "%d|%s|%s|%s|%d|%d\n", temp->bookId, temp->bookTitle, temp->authorName, temp->bookCategory, temp->totalCopies, temp->availableCopies);
        temp = temp->next;
    }
    fclose(fptr);
}

void loadMemberData()
{
    FILE *fptr = fopen("memberLog.txt", "r");

    if (fptr == NULL)
    {
        printf("No existing Member...");
        return;
    }

    while (fscanf(fptr, "%d|%49[^|]|%19[^|]|%39[^|]|%19[^|]", &member[memberIndx].memberId, &member[memberIndx].name, &member[memberIndx].studentID, &member[memberIndx].discipline, &member[memberIndx].phone) == 5)
    {
        memberIndx++;
        if (memberIndx >= 500)
            break;
    }
    fclose(fptr);

    printf("%d Member loaded successfully!\n", memberIndx);
}

void saveMemberData()
{
    FILE *fptr = fopen("memberLog.txt", "w");

    for (int i = 0; i < memberIndx; i++)
    {
        fprintf(fptr, "%d|%s|%s|%s|%s\n", member[memberIndx].memberId, member[memberIndx].name, member[memberIndx].studentID, member[memberIndx].discipline, member[memberIndx].phone);
    }
    fclose(fptr);
}
// End load & Save Data

// Start BOOK function
void addBook()
{
    // book[bookIndx].bookId = assignBookId();
    struct Book *p = createBookNode();
    if (start == NULL)
    {
        start = p;
        current = p;
    }
    else
    {
        current->next = p;
        current = p;
    }

    p->bookId = assignBookId();

    printf("Enter Book Title: ");
    fgets(p->bookTitle, sizeof(p->bookTitle), stdin);

    printf("Enter Author Name: ");
    // fgets(book[bookIndx].authorName, sizeof(book[bookIndx].authorName), stdin);
    fgets(p->authorName, sizeof(p->authorName), stdin);

    printf("Enter Book Category: ");
    // fgets(book[bookIndx].bookCategory, sizeof(book[bookIndx].bookCategory), stdin);
    fgets(p->bookCategory, sizeof(p->bookCategory), stdin);

    char dummy[10];

    printf("Enter Total copies: ");
    fgets(dummy, sizeof(dummy), stdin);
    // book[bookIndx].totalCopies = (int)strtol(dummy, NULL, 10);
    p->totalCopies = (int)strtol(dummy, NULL, 10);

    printf("Enter Available copies: ");
    fgets(dummy, sizeof(dummy), stdin);
    // book[bookIndx].availableCopies = (int)strtol(dummy, NULL, 10);
    p->availableCopies = (int)strtol(dummy, NULL, 10);

    // Removing new line
    p->bookTitle[strcspn(p->bookTitle, "\n")] = '\0';
    p->authorName[strcspn(p->authorName, "\n")] = '\0';
    p->bookCategory[strcspn(p->bookCategory, "\n")] = '\0';

    // Storing...

    FILE *fptr = fopen("bookLog.txt", "a");

    fprintf(fptr, "%d|%s|%s|%s|%d|%d\n", p->bookId, p->bookTitle, p->authorName, p->bookCategory, p->totalCopies, p->availableCopies);
    fclose(fptr);
    printf("Book Added successfully!!!! ID: %d", p->bookId);
    bookIndx++;
    return;
}

void displayAllBook()
{
    if (bookIndx == 0)
        printf("No Books Found...\n");

    struct Book *temp = start;
    while (temp != NULL)
    {
        printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n", temp->bookTitle, temp->authorName, temp->bookCategory);
        temp = temp->next;
    }
}

void searchBook()
{
    printf("\nHow do you want to search? ");
    printf("\n1. ID");
    printf("\n2. Title");
    printf("\n3. Author Name");
    printf("\n4. Category");
    printf("\nEnter choice: ");
    int slc;
    scanf("%d", &slc);
    getchar();

    struct Book *temp = start;

    if (slc == 1)
    {
        printf("Enter ID: ");
        int id;
        scanf("%d", &id);
        while (temp != NULL){
            if (temp->bookId == id)
            {
                printf("Found!!!!");
                printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",temp->bookTitle,temp->authorName, temp->bookCategory);
                return;
            } 
            temp = temp ->next;
        }     
    }

    else if (slc == 2)
    {
        printf("Enter Book Title: ");
        char sid[100];
        // scanf("%s", &sid);
        fgets(sid,sizeof(sid),stdin);
        sid[strcspn(sid, "\n")] = '\0';
        while(temp != NULL)
        {
            if (strcmp(temp->bookTitle,sid) == 0)
            {
                printf("Found!!!!");
                printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",temp->bookTitle,temp->authorName, temp->bookCategory);
                
            } 
            temp = temp ->next;
        }
        return;
    }
    else if (slc == 3)
    {
        printf("Enter Author's Name: ");
        char name[100];
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        while(temp != NULL)
        {
            if (strcmp(temp->authorName,name) == 0)
            {
                printf("Found!!!!");
                printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",temp->bookTitle,temp->authorName, temp->bookCategory);
            } 
            temp = temp ->next;
        }
        return;
    }
    else if (slc == 4)
    {
        printf("Enter Category: ");
        char name[30];
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = '\0';
        while(temp != NULL)
        {
            if (strcmp(temp->bookCategory,name) == 0)
            {
                printf("Found!!!!");
                printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",temp->bookTitle,temp->authorName, temp->bookCategory);
            } 
            temp = temp ->next;
        }
        return;
    }
    else
    {
        printf("\nInvalid Choice!!!");
        searchBook();
    }
}

struct Book* searchPrevBookByID()
{
    printf("Enter ID: ");
    int id;scanf("%d",&id);
    // char str[100];
    // fgets(str, sizeof(str), stdin);
    // str[strcspn(str, "\n")] = '\0';

    struct Book *temp = start;
    struct Book *prev = NULL;

    while(temp != NULL)
    {
        if (temp->bookId == id)
        {
            if(prev == NULL){
                return start;
            }
            else return prev;
            
        }
        prev = temp;
        temp = temp ->next;
    }

    return NULL;
}

struct Book* searchPrevBookByTitle()
{
    printf("Enter Title: ");
    char str[100];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    struct Book *temp = start;
    struct Book *prev = NULL;

    while(temp != NULL)
    {
        if (strcmp(temp->bookTitle , str) == 0)
        {
            if(prev == NULL){
                return start;
            }
            else return prev;
            
        }
        prev = temp;
        temp = temp ->next;
    }

    return NULL;
}

/*
void searchBookByAuthor()
{
    int flag = 0;

    printf("Enter Author Name (Careful about Letter Case): ");
    char str[100];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; i < bookIndx; i++)
    {
        if (strcmp(book[i].authorName, str) == 0)
        {
            // printf("Found!!!!");
            printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n", book[i].bookTitle, book[i].authorName, book[i].bookCategory);
            flag++;
        }
    }
    if (flag == 0)
        printf("\nOpps!!! There is no book of the Author.");
}
void searchBookByCategory()
{
    int flag = 0;

    printf("Enter Category Name (Careful about Letter Case): ");
    char str[30];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; i < bookIndx; i++)
    {
        if (strcmp(book[i].bookCategory, str) == 0)
        {
            // printf("Found!!!!");
            printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n", book[i].bookTitle, book[i].authorName, book[i].bookCategory);
            flag++;
        }
    }
    if (flag == 0)
        printf("\nOpps!!! Wrong Category...");
}
*/

void upadateBook()
{
    int flag = 0;
    struct Book *temp = start;

    printf("Enter the Book's Title you want to Update(Mind letter case): ");
    char str[100];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    while (temp != NULL)
    {
        if (strcmp(temp->bookTitle, str) == 0)
        {
            // printf("Found!!!!");
            printf("Enter Upadated Total and Available Copy: ");
            scanf("%d %d", &temp->totalCopies, &temp->availableCopies);
            printf("\nUpadated Successfully");
            flag++;
        }
        temp = temp->next;
    }
    if (flag == 0)
        printf("\nNot found!!! Type Carefully!!!");
}

void deleteBook(){
    printf("\nHow do you want to Delete? ");
    printf("\n1. ID");
    printf("\n2. Title");
    printf("\nEnter Choice: ");
    int slc;
    scanf("%d", &slc);
    getchar();
    if(slc == 1){
        struct Book *target_prev = searchPrevBookByID();
        struct Book *target;

        if(start == NULL){
            printf("Library is Empty.");
            return;
        }

        if(target_prev == start){//Delete first node
            target = start;
            start = start->next;
        }

        else if(target_prev == NULL){
            printf("Book Not found!!");
            return;
        }
        else{
            target = target_prev->next;
            target_prev -> next = target -> next;
        }
        free(target);
        printf("\nSuccessfully Deleted.");
        return;
    }
    else if(slc == 2){
        struct Book *target_prev = searchPrevBookByTitle();
        struct Book *target;

        if(start == NULL){
            printf("Library is Empty.");
            return;
        }

        if(target_prev == start){//Delete first node
            target = start;
            start = start->next;
        }

        else if(target_prev == NULL){
            printf("Book Not found!!");
            return;
        }
        else{
            target = target_prev->next;
            target_prev -> next = target -> next;
        }
        free(target);
        printf("\nSuccessfully Deleted.");
        return;
    }
    else printf("Invalid Choice.");
}

// End Book Function

// Start Member function
void regMember()
{
    member[memberIndx].memberId = assignMemberId();
    printf("Enter Name: ");
    fgets(member[memberIndx].name, sizeof(member[memberIndx].name), stdin);

    printf("Enter Student ID: ");
    fgets(member[memberIndx].studentID, sizeof(member[memberIndx].studentID), stdin);

    printf("Enter Discipline Name: ");
    fgets(member[memberIndx].discipline, sizeof(member[memberIndx].discipline), stdin);

    printf("Enter Contact Number: ");
    fgets(member[memberIndx].phone, sizeof(member[memberIndx].phone), stdin);

    // Removing new line
    member[memberIndx].name[strcspn(member[memberIndx].name, "\n")] = '\0';
    member[memberIndx].studentID[strcspn(member[memberIndx].studentID, "\n")] = '\0';
    member[memberIndx].discipline[strcspn(member[memberIndx].discipline, "\n")] = '\0';
    member[memberIndx].phone[strcspn(member[memberIndx].phone, "\n")] = '\0';

    // Storing...

    FILE *fptr = fopen("memberLog.txt", "a");

    fprintf(fptr, "%d|%s|%s|%s|%s\n", member[memberIndx].memberId, member[memberIndx].name, member[memberIndx].studentID, member[memberIndx].discipline, member[memberIndx].phone);
    fclose(fptr);
    printf("Member Registration successful!!!! ID: %d", member[memberIndx].memberId);
    memberIndx++;
    return;
}

void displayAllMember()
{
    if (memberIndx == 0)
        printf("No Members Found...\n");
    for (int i = 0; i < memberIndx; i++)
    {
        printf("\nName: %s\nStudent ID: %s\nDiscipline: %s\n\n", member[i].name, member[i].studentID, member[i].discipline);
    }
    return;
}

void upadateMember()
{
    int flag = 0;

    printf("Let's Update the Contact!!!\n");
    printf("Enter Member's Student ID: ");
    char str[20];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; i < memberIndx; i++)
    {
        if (strcmp(member[i].studentID, str) == 0)
        {
            // printf("Found!!!!");
            printf("Enter New Contact: ");
            scanf("%s", &member[i].studentID);
            printf("\nUpadated Successfully");
            flag++;
            break;
        }
    }
    if (flag == 0)
        printf("\nNOT FOUND!!!");
}

void searchMember()
{
    printf("\nHow do you want to search? ");
    printf("\n1. ID");
    printf("\n2. Student ID");
    printf("\n3. Name");
    printf("Enter choice: ");
    int slc;
    scanf("%d", &slc);
    getchar();

    if (slc == 1)
    {
        printf("Enter ID: ");
        int id;
        scanf("%d", &id);
        for (int i = 0; i < memberIndx; i++)
        {
            if (member[i].memberId == id)
            {
                printf("\nID: %d\nName: %s\nStudent ID: %s\nDiscipline: %s\nContact: %s", member[i].memberId, member[i].name, member[i].studentID, member[i].discipline, member[i].phone);
                return;
            }
        }
    }
    else if (slc == 2)
    {
        printf("Enter Student ID: ");
        char sid[20];
        scanf("%s", &sid);
        for (int i = 0; i < memberIndx; i++)
        {
            if (strcmp(member[i].studentID, sid) == 0)
            {
                printf("\nID: %d\nName: %s\nStudent ID: %s\nDiscipline: %s\nContact: %s", member[i].memberId, member[i].name, member[i].studentID, member[i].discipline, member[i].phone);
                return;
            }
        }
    }
    else if (slc == 3)
    {
        printf("Enter Name: ");
        char name[100];
        fgets(name, sizeof(name), stdin);
        for (int i = 0; i < memberIndx; i++)
        {
            if (strcmp(member[i].name, name) == 0)
            {
                printf("\nID: %d\nName: %s\nStudent ID: %s\nDiscipline: %s\nContact: %s", member[i].memberId, member[i].name, member[i].studentID, member[i].discipline, member[i].phone);
            }
        }
        return;
    }
    else
    {
        printf("\nInvalid Choice!!!");
        searchMember();
    }
}

int main()
{
    int select;
    loadData();
    loadMemberData();

    while (1)
    {
        menu();
        scanf("%d", &select);

        if (select == 6)
        {
            saveData();
            saveMemberData();
            break;
        }
        switch (select)
        {
        case 1:
            while (1)
            {
                menuForBookManagement();
                int ch;
                scanf("%d", &ch);
                getchar();
                if (ch == 6)
                    break;
                else if (ch == 1)
                {
                    addBook();
                    continue;
                }
                else if (ch == 2)
                {
                    displayAllBook();
                    continue;
                }
                else if (ch == 3)
                {
                    upadateBook();
                    continue;
                }
                else if (ch == 4)
                {
                    // printf("Which way you want to search? \n1.By Title\n2.By Author\n3.By Category");
                    // printf("\nEnter Choice: ");
                    // int slc;
                    // scanf("%d", &slc);
                    // getchar();
                    // if (slc == 1)
                    //     searchBookByTitle();
                    // else if (slc == 2)
                    //     searchBookByAuthor();
                    // else if (slc == 3)
                    //     searchBookByCategory();
                    // else
                    //     printf("Invalid Choice...");
                    searchBook();
                    continue;
                }
                else if (ch == 5)
                {
                    deleteBook();
                    continue;
                }
                else
                {
                    printf("Invalid Choice...");
                    continue;
                }
            }

            break;

        case 2:
            while (1)
            {
                menuForMemberManagement();
                int ch;
                scanf("%d", &ch);
                getchar();
                if (ch == 6)
                    break;
                else if (ch == 1)
                {
                    regMember();
                    continue;
                }
                else if (ch == 2)
                {
                    displayAllMember();
                    continue;
                }
                else if (ch == 3)
                {
                    upadateMember();
                    continue;
                }
                else if (ch == 4)
                {
                    searchMember();
                }
                else if (ch == 5)
                {
                    printf("Not Implemented Yet.");
                }
                else if (ch == 6)
                {
                    break;
                }
                else
                {
                    printf("Invalid Choice...");
                    continue;
                }
            }

            break;
        default:
            printf("Invalid Choice....");
        }
        // break;
    }
}