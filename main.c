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

};
int bookIndx = 0;

struct Member
{
    int memberId;
    char name[50];
    char studentID[20];
    char discipline[40];
    char phone[20];

    struct Member *next;
};
int memberIndx = 0;

struct BorrowBook
{
    int BorrowId;
    
    int bookId;
    int memberId;

    char borrowDate[20];
    char dueDate[20];
    char returnDate[20];

    int isReturned;//0 for NO | 1 for YES

    struct BorrowBook *next;
};
int BorrowIndx = 0;

struct Book *createBookNode()
{
    struct Book *p = (struct Book *)malloc(sizeof(struct Book));

    p->next = NULL;
    return p;
}
struct Book *start = NULL;
struct Book *current = NULL;

struct Member *createMemberNode()
{
    struct Member *p = (struct Member *)malloc(sizeof(struct Member));

    p->next = NULL;
    return p;
}
struct Member *mstart = NULL;
struct Member *mcurrent = NULL;

struct BorrowBook *createBorrowNode()
{
    struct BorrowBook *p = (struct BorrowBook *)malloc(sizeof(struct BorrowBook));

    p->next = NULL;
    return p;
}
struct BorrowBook *bstart = NULL;
struct BorrowBook *bcurrent = NULL;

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

// Start Auto borrow ID
int loadBorrowId()
{
    int id;

    FILE *fptr = fopen("borrowId.txt", "r");

    if (fptr == NULL)
        return 8000;

    if (fscanf(fptr, "%d", &id) != 1)
        id = 8000;

    fclose(fptr);
    return id;
}

void saveBorrowId(int id)
{
    FILE *fptr = fopen("borrowId.txt", "w");

    if (fptr == NULL)
    {
        printf("\nError saving ID");
        return;
    }
    else
        fprintf(fptr, "%d", id);

    fclose(fptr);
}

int assignBorrowId()
{
    int id = loadBorrowId();

    id++;

    saveBorrowId(id);
    return id;
}
//End auto borrow ID

void menu()
{
    printf("\n");
    printf("--------------------------\n");
    printf("LIBRARY MANAGEMENT SYSTEM\n");
    printf("--------------------------\n");
    printf("1. BOOK MANAGEMENT\n"); // Done
    printf("2. MEMBERSHIP MANAGEMENT\n");
    printf("3. BOOK CIRCULATION SYSTEM\n");
    // printf("4. SEARCH SYSTEM\n");
    printf("4. EXIT\n");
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

void menuForBookCirculation()
{
    printf("\n");
    printf("--------------------------\n");
    printf("BOOK CIRCULATION SYSTEM\n");
    printf("--------------------------\n");
    printf("1. Borrow Book\n");
    printf("2. Return Book\n");
    printf("3. Return to main menu\n");
    printf("Select Operation: ");
}

// Start load & Save Data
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

    while (1)
    {
        struct Member *p = createMemberNode();
        int result = fscanf(fptr, "%d|%49[^|]|%19[^|]|%39[^|]|%19[^\n]", &p->memberId, &p->name, &p->studentID, &p->discipline, &p->phone);

        if (result != 5)
        {
            free(p);
            break;
        }

        // node linking
        if (mstart == NULL)
        {
            mstart = p;
            mcurrent = p;
        }
        else
        {
            mcurrent->next = p;
            mcurrent = p;
        }
        memberIndx++;
    }
    

    // while (fscanf(fptr, "%d|%49[^|]|%19[^|]|%39[^|]|%19[^|]", &member[memberIndx].memberId, &member[memberIndx].name, &member[memberIndx].studentID, &member[memberIndx].discipline, &member[memberIndx].phone) == 5)
    // {
    //     memberIndx++;
    //     if (memberIndx >= 500)
    //         break;
    // }
    fclose(fptr);

    printf("%d Member loaded successfully!\n", memberIndx);
}

void saveMemberData()
{
    FILE *fptr = fopen("memberLog.txt", "w");

    struct Member *temp = mstart;

    while(temp != NULL)
    {
        fprintf(fptr, "%d|%s|%s|%s|%s\n", temp->memberId, temp->name, temp->studentID, temp->discipline, temp->phone);
        temp = temp -> next;
    }
    fclose(fptr);
}

void loadBorrowData()
{
    FILE *fptr = fopen("borrowLog.txt", "r");

    if (fptr == NULL)
    {
        printf("No book is borrowed...");
        return;
    }

    while (1)
    {
        struct BorrowBook *p = createBorrowNode();
        int result = fscanf(fptr, "%d|%d|%d|%19[^|]|%19[^|]|%19[^|]|%d", &p->BorrowId, &p->bookId, &p->memberId, &p->borrowDate, &p->dueDate, &p->returnDate,&p->isReturned);

        if (result != 7)
        {
            free(p);
            break;
        }

        // node linking
        if (bstart == NULL)
        {
            bstart = p;
            bcurrent = p;
        }
        else
        {
            bcurrent->next = p;
            bcurrent = p;
        }
        BorrowIndx++;
    }
    
    fclose(fptr);

    printf("%d Borrow Record successfully!\n", BorrowIndx);
}

void saveBorrowData()
{
    FILE *fptr = fopen("borrowLog.txt", "w");

    struct BorrowBook *temp = bstart;

    while(temp != NULL)
    {
        fprintf(fptr, "%d|%d|%d|%s|%s|%s|%d\n", temp->BorrowId, temp->bookId, temp->memberId, temp->borrowDate, temp->dueDate,temp->returnDate, temp->isReturned);
        temp = temp -> next;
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

struct Book* searchBookById(int id){
    struct Book *temp = start;

    while (temp != NULL)
    {
        if(temp->bookId == id){
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
    
}

/*
void searchBookByAuthor()
{e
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

int checkBook(int id){
    struct Book *temp = start;

    while (temp != NULL)
    {
        if(temp->bookId == id && temp->availableCopies > 0){
            return 1;
        }
        temp = temp -> next;
    }
    return 0;
}

// End Book Function

// Start Member function
void regMember()
{
    // member[memberIndx].memberId = assignMemberId();
    struct Member *p = createMemberNode();

    if (mstart == NULL)
    {
        mstart = p;
        mcurrent = p;
    }
    else
    {
        mcurrent->next = p;
        mcurrent = p;
    }

    p->memberId = assignMemberId();

    printf("Enter Name: ");
    fgets(p->name, sizeof(p->name), stdin);

    printf("Enter Student ID: ");
    fgets(p->studentID, sizeof(p->studentID), stdin);

    printf("Enter Discipline Name: ");
    fgets(p->discipline, sizeof(p->discipline), stdin);

    printf("Enter Contact Number: ");
    fgets(p->phone, sizeof(p->phone), stdin);

    // Removing new line
    p->name[strcspn(p->name, "\n")] = '\0';
    p->studentID[strcspn(p->studentID, "\n")] = '\0';
    p->discipline[strcspn(p->discipline, "\n")] = '\0';
    p->phone[strcspn(p->phone, "\n")] = '\0';

    // Storing...

    FILE *fptr = fopen("memberLog.txt", "a");

    fprintf(fptr, "%d|%s|%s|%s|%s\n", p->memberId, p->name, p->studentID, p->discipline, p->phone);
    fclose(fptr);
    printf("Member Registration successful!!!! ID: %d", p->memberId);
    memberIndx++;
    return;
}

void displayAllMember()
{
    if (memberIndx == 0) printf("No Members Found...\n");

    struct Member *temp = mstart;
        
    while(temp != NULL)
    {
        printf("\nName: %s\nStudent ID: %s\nDiscipline: %s\n\n", temp->name, temp->studentID, temp->discipline);
        temp = temp -> next;
    }
    return;
}

void upadateMember()
{
    int flag = 0;

    struct Member *temp = mstart;

    printf("Let's Update the Contact!!!\n");
    printf("Enter Member's Student ID: ");
    char str[20];
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    while(temp != NULL)
    {
        if (strcmp(temp->studentID, str) == 0)
        {
            printf("Enter New Contact: ");
            scanf("%s", &temp->phone);
            printf("\nUpadated Successfully");
            flag++;
            break;
        }
        temp = temp->next;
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
    printf("\nEnter choice: ");
    int slc;
    scanf("%d", &slc);
    getchar();
    
    struct Member *temp = mstart;

    if (slc == 1)
    {
        printf("Enter ID: ");
        int id;
        scanf("%d", &id);
        while(temp != NULL)
        {
            if (temp->memberId == id)
            {
                printf("\nID: %d\nName: %s\nStudent ID: %s\nDiscipline: %s\nContact: %s", temp->memberId, temp->name, temp->studentID, temp->discipline, temp->phone);
                return;
            }
            temp = temp -> next;
        }
    }
    else if (slc == 2)
    {
        printf("Enter Student ID: ");
        char sid[20];
        scanf("%s", &sid);
        while(temp != NULL)
        {
            if (strcmp(temp->studentID, sid) == 0)
            {
                 printf("\nID: %d\nName: %s\nStudent ID: %s\nDiscipline: %s\nContact: %s", temp->memberId, temp->name, temp->studentID, temp->discipline, temp->phone);
                return;
            }
            temp = temp -> next;
        }
    }
    else if (slc == 3)
    {
        printf("Enter Name: ");
        char name[100];
        fgets(name, sizeof(name), stdin);
        while(temp != NULL)
        {
            if (strcmp(temp->name, name) == 0)
            {
                 printf("\nID: %d\nName: %s\nStudent ID: %s\nDiscipline: %s\nContact: %s", temp->memberId, temp->name, temp->studentID, temp->discipline, temp->phone);
            }
            temp = temp -> next;
        }
        return;
    }
    else
    {
        printf("\nInvalid Choice!!!");
        searchMember();
    }
}

void deleteMember(){
    struct Member *target = mstart;
    struct Member *target_prev = NULL;

    printf("Enter Student ID: ");
    char str[20];
    fgets(str,sizeof(str),stdin);
    str[strcspn(str, "\n")] = '\0';

    while (target != NULL)
    {
        if(strcmp(target->studentID,str) == 0){
            if(target_prev == NULL){
                //first node
                mstart = mstart->next;
            }
            else{
                target_prev->next = target ->next;
            }
            free(target);
            printf("Book Deleted Successfully!!!");
            return;
        }
        target_prev = target;
        target =  target ->next;
    }
    printf("No book found.");
    
}

int checkMember(int id){
    struct Member *temp = mstart;

    while (temp != NULL)
    {
        if(temp->memberId == id){
            return 1;
        }
        temp = temp -> next;
    }
    return 0;
}
//End Member Function

//Start Borrow Function
void addBorrowBook(){
    struct BorrowBook *p = createBorrowNode();

    printf("Enter Book ID: ");
    int bookId; scanf("%d",&bookId);
    printf("Enter Member ID: ");
    int memberId; scanf("%d",&memberId);
    getchar();

    if(checkBook(bookId) && checkMember(memberId)){
        if (bstart == NULL){
            bstart = p;
            bcurrent = p;
        }
        else{
            bcurrent->next = p;
            bcurrent = p;
        }

        printf("Enter Borrow Date : ");
        fgets(p->borrowDate,sizeof(p->borrowDate),stdin);
        printf("Enter Due Date: ");
        fgets(p->dueDate,sizeof(p->dueDate),stdin);
        p->isReturned = 0;
        p->bookId = bookId;
        p->memberId = memberId;
        p->BorrowId = assignBorrowId();
        p->isReturned = 0; //Not returned
        strcpy(p->returnDate,"Not returned");
        
        struct Book *book = searchBookById(bookId);

        book->availableCopies -= 1;

        //Removing New line
        p->borrowDate[strcspn(p->borrowDate, "\n")] = '\0';
        p->dueDate[strcspn(p->dueDate, "\n")] = '\0';

        //storing
        FILE *fptr = fopen("borrowLog.txt", "a");

        fprintf(fptr, "%d|%d|%d|%s|%s|%s|%d\n", p->BorrowId, p->bookId, p->memberId, p->borrowDate, p->dueDate,p->returnDate,p->isReturned);
        fclose(fptr);
        printf("Book borrowed successfully!!!! ID: %d", p->BorrowId);
        BorrowIndx++;
    }
    else{
        printf("Book or Member Not Found!!!");
    }
}

struct BorrowBook* searchBorrowBook(int id){
    struct BorrowBook *temp = bstart;
    
    while(temp != NULL){
        if(temp -> bookId == id) return temp;

        temp = temp -> next;
    }
    return NULL;
}

void returnBook(){
    printf("\nEnter Book ID: ");
    int id; scanf("%d",&id);
    getchar();
    struct BorrowBook * borrowedBook = searchBorrowBook(id);
    
    printf("\nEnter Return Date: ");
    fgets(borrowedBook ->returnDate,sizeof(borrowedBook->returnDate),stdin);
    borrowedBook -> returnDate[strcspn(borrowedBook -> returnDate, "\n")] = '\0';
    borrowedBook -> isReturned = 1;
    
    struct Book *book = searchBookById(id);
    book -> availableCopies += 1;

    printf("Returned Successfully!!!");
}

int main()
{
    int select;
    loadData();
    loadMemberData();
    loadBorrowData();

    while (1)
    {
        menu();
        scanf("%d", &select);

        if (select == 4)
        {
            saveData();
            saveMemberData();
            saveBorrowData();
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
                    continue;
                }
                else if (ch == 5)
                {
                    deleteMember();
                    continue;
                }
                else
                {
                    printf("Invalid Choice...");
                    continue;
                }
            }
            break;
        
        case 3:
            while (1)
            {
                menuForBookCirculation();
                int ch; scanf("%d",&ch);
                getchar();
                if(ch == 3) break;
                else if(ch == 1){
                    addBorrowBook();
                    continue;
                }
                else if(ch == 2){
                    returnBook();
                    continue;
                }
                else{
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