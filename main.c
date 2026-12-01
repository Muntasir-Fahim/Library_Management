#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Book
{
    int bookId;
    char bookTitle[100];
    char authorName[100];
    char bookCategory[30];
    int availableCopies;
    int totalCopies;

}book[500];
int bookIndx = 0;

//automatic BOOK ID

int loadId(){
    int id;

    FILE *fptr = fopen("bookId.txt","r");
    
    if(fptr == NULL) return 1000;

    if (fscanf(fptr, "%d", &id) != 1) id = 1000;

    fclose(fptr);
    return id;
}

void saveId(int id){
    FILE* fptr = fopen("bookId.txt","w");

    if(fptr == NULL){
        printf("\nError saving ID");return;
    }
    else fprintf(fptr,"%d",id);

    fclose(fptr);
    
}

int assignBookId(){
    int id = loadId();

    id++;

    saveId(id);
    return id;

}//End auto ID

void menu(){
    printf("\n");
    printf("1. BOOK MANAGEMENT\n");//Done
    printf("2. MEMBERSHIP MANAGEMENT\n");
    printf("3. BORROW BOOK\n");
    printf("4. RETURN BOOK\n");
    printf("5. SEARCH SYSTEM\n");
    printf("6. EXIT\n");
    printf("Select Operation: ");
}

void menuForBookManagement(){
    printf("\n");
    printf("1. Add Book\n");
    printf("2. Display all book\n");
    printf("3. Update book\n");
    printf("4. Search book\n");
    printf("5. Return to main menu\n");
    printf("Select Operation: ");

}

void loadData(){
    FILE *fptr = fopen("bookLog.txt","r");

    if(fptr == NULL) {
        printf("No existing book...");
        return;
    }

    while (fscanf(fptr, "%d|%99[^|]|%49[^|]|%29[^|]|%d|%d",&book[bookIndx].bookId,book[bookIndx].bookTitle,book[bookIndx].authorName,book[bookIndx].bookCategory,&book[bookIndx].totalCopies,&book[bookIndx].availableCopies) == 6){
        bookIndx++;
        if(bookIndx >= 500) break;
    }
    fclose(fptr);

    printf("%d books loaded successfully!\n", bookIndx);
    
}

void saveData(){
    FILE *fptr = fopen("bookLog.txt","w");

    for(int i=0; i<bookIndx; i++){
        fprintf(fptr,"%d|%s|%s|%s|%d|%d\n",book[i].bookId,book[i].bookTitle,book[i].authorName,book[i].bookCategory,book[i].totalCopies,book[i].availableCopies);
        
    }
    fclose(fptr);
}

void displayAllBook(){
    if(bookIndx == 0) printf("No Books Found...\n");
    for(int i=0; i<bookIndx; i++){
        printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",book[i].bookTitle,book[i].authorName,book[i].bookCategory);
    }
}

void searchBookByTitle(){
    int flag = 0;

    printf("Enter Title: ");
    char str[100];
    fgets(str,sizeof(str),stdin);
    str[strcspn(str,"\n")] = '\0';

    for(int i=0; i<bookIndx; i++){
        if(strcmp(book[i].bookTitle,str) == 0){
            printf("Found!!!!");
            printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",book[i].bookTitle,book[i].authorName,book[i].bookCategory);
            flag++;
        }
    }
    if(flag == 0) printf("\nOpps!!! There is no book like that title.");
}

void searchBookByAuthor(){
    int flag = 0;

    printf("Enter Author Name (Careful about Letter Case): ");
    char str[100];
    fgets(str,sizeof(str),stdin);
    str[strcspn(str,"\n")] = '\0';

    for(int i=0; i<bookIndx; i++){
        if(strcmp(book[i].authorName,str) == 0){
            //printf("Found!!!!");
            printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",book[i].bookTitle,book[i].authorName,book[i].bookCategory);
            flag++;
        }
    }
    if(flag == 0) printf("\nOpps!!! There is no book of the Author.");
}
void searchBookByCategory(){
    int flag = 0;

    printf("Enter Category Name (Careful about Letter Case): ");
    char str[30];
    fgets(str,sizeof(str),stdin);
    str[strcspn(str,"\n")] = '\0';

    for(int i=0; i<bookIndx; i++){
        if(strcmp(book[i].bookCategory,str) == 0){
            //printf("Found!!!!");
            printf("\nBook Title: %s\nAuthor Name: %s\nCategory: %s\n\n",book[i].bookTitle,book[i].authorName,book[i].bookCategory);
            flag++;
        }
    }
    if(flag == 0) printf("\nOpps!!! Wrong Category...");
}

void upadateBook(){
    int flag = 0;

    printf("Enter the Book's Title you want to Update(Mind letter case): ");
    char str[100];
    fgets(str,sizeof(str),stdin);
    str[strcspn(str,"\n")] = '\0';

    for(int i=0; i<bookIndx; i++){
        if(strcmp(book[i].bookTitle,str) == 0){
            //printf("Found!!!!");
            printf("Enter Upadated Total and Available Copy: ");
            scanf("%d %d",&book[i].totalCopies,&book[i].availableCopies);
            printf("\nUpadated Successfully");
            flag++;
        }
    }
    if(flag == 0) printf("\nNot found the desired book. Type Carefully!!!");
}



int main(){
    int select;
    loadData();

    while (1)
    {
        menu();
        scanf("%d",&select);

        if(select == 6) {
            saveData();
            break;
        }
        switch (select)
        {
            case 1:
                while(1){
                    menuForBookManagement();
                    int ch; scanf("%d",&ch);
                    getchar();
                    if(ch == 5) break;
                    else if(ch == 1){
                        book[bookIndx].bookId = assignBookId();
                        printf("Enter Book Title: ");
                        fgets(book[bookIndx].bookTitle,sizeof(book[bookIndx].bookTitle),stdin);
                        

                        printf("Enter Author Name: ");
                        fgets(book[bookIndx].authorName,sizeof(book[bookIndx].authorName),stdin);
                        

                        printf("Enter Book Category: ");
                        fgets(book[bookIndx].bookCategory,sizeof(book[bookIndx].bookCategory),stdin);

                        char dummy[10];

                        printf("Enter Total copies: ");
                        fgets(dummy,sizeof(dummy),stdin);
                        book[bookIndx].totalCopies = (int) strtol(dummy,NULL,10);

                        printf("Enter Available copies: ");
                        fgets(dummy,sizeof(dummy),stdin);
                        book[bookIndx].availableCopies = (int) strtol(dummy,NULL,10);

                        //Removing new line
                        book[bookIndx].bookTitle[strcspn(book[bookIndx].bookTitle,"\n")] = '\0';
                        book[bookIndx].authorName[strcspn(book[bookIndx].authorName,"\n")] = '\0';
                        book[bookIndx].bookCategory[strcspn(book[bookIndx].bookCategory,"\n")] = '\0';


                        //Storing...

                        FILE *fptr = fopen("bookLog.txt","a");

                        fprintf(fptr,"%d|%s|%s|%s|%d|%d\n",book[bookIndx].bookId,book[bookIndx].bookTitle,book[bookIndx].authorName,book[bookIndx].bookCategory,book[bookIndx].totalCopies,book[bookIndx].availableCopies);
                        fclose(fptr);
                        printf("Book Added successfully!!!! ID: %d",book[bookIndx].bookId);
                        bookIndx++;
                        continue;
                        
                    }
                    else if(ch == 2){
                        displayAllBook();  
                        continue;
                    }
                    else if(ch == 3){
                        upadateBook();
                        continue;
                    }
                    else if(ch == 4){
                        printf("Which way you want to search? \n1.By Title\n2.By Author\n3.By Category");
                        printf("\nEnter Choice: ");
                        int slc;
                        scanf("%d",&slc);
                        getchar();
                        if(slc == 1) searchBookByTitle();
                        else if(slc == 2) searchBookByAuthor();
                        else if(slc == 3) searchBookByCategory();
                        else printf("Invalid Choice...");
                        continue;
                    }
                    else{
                        printf("Invalid Choice...");
                        continue;
                    }
                }
                
            break;

            case 6:
                break;
            default:
                printf("Invalid Choice....");
        }
        //break;
    }
    
}