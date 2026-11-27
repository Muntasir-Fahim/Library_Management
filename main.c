#include<stdio.h>

struct Book
{
    int bookId;
    char bookTitle[100];
    char authorName[100];
    char bookCategory[30];
    int availableCopies;
    int totalCopies;

}book[500];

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


int main(){
    int id = assignBookId();
    printf("%d",id);
}