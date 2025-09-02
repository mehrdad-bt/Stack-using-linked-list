#include <stdio.h>
#include <stdlib.h>

/*Structures and Global variables*/

typedef struct Stack{
    int data;
    struct Stack *next;
}Stack;

typedef struct NonePointerStack{
    int data;
}NonePointerStack;

Stack *top = NULL;
int d_nums;

/*Function Prototypes*/

void push();
void pop();
void peek();
void save();
void Start();
void FreeMemory();
void PrintAll();
void Search(void);

void (*op[6])(void) = 
{
    push,
    pop,
    peek,
    PrintAll,
    Search,
    save
};


void Menu(int choice, void(*op[])(void)){

    op[choice]();

}

int main(){

    int choice=0;
    Start();
    do{
        printf("Enter an option:\n1=Push\n2=Pop\n3=Peek\n4=Print All\n5=Search\n6=Save\n7=Exit\n");
        scanf("%d", &choice);
        Menu(choice-1, op);
    }while(choice != 7);

    FreeMemory();


    return 0;
}

void Start(){

    NonePointerStack temp;
    Stack *record;

    FILE *fp = fopen("database.hex","rb");
    if(fp == NULL)
    {
        printf("file has not been loaded!\n");
        return;
    }
    fread(&d_nums, sizeof(d_nums), 1, fp);
    for(int i = 0; i < d_nums; i++){
      
        record = (Stack*)malloc(sizeof(Stack));
            if(record == NULL)
            {
                printf("memory allocation failed!\n");
                return;
            }
            fread(&temp, sizeof(NonePointerStack), 1, fp);
            record->data = temp.data;
            record->next = top;
            top = record;
           
            
        }

    
    fclose(fp);
    
}

void push(void){

    int data;
    Stack *record = (Stack*)malloc(sizeof(Stack));
    if(record == NULL)
    {
        printf("Memory allocation failde!\n");
        return;
    }
    printf("Please Enter your Data:\n");
    scanf("%d", &data);
    record->data = data;
    if(top == NULL)
    {
        top = record;
        top->next = NULL;
    }
    else
    {
        record->next = top;
        top = record;
        
    }
    d_nums++;
}

void pop(void){
    Stack *tmp;

    if(top == NULL)
    {
        printf("No data ramains to pop!\n");
        return;
    }
    tmp = top->next;
    free(top);
    top = tmp;
    d_nums--;

}

void peek(){
    if(top == NULL)
    {
        printf("there is no data to show!\n");
        return;
    }
    printf("Peek is:%d\n", top->data);
}

void save(){

    NonePointerStack tmp;
    Stack *current = top;

    FILE *fp = fopen("database.hex","wb");
    if(fp == NULL)
    {
        printf("File has not been opened!\n");
        return;
    }
    fwrite(&d_nums, sizeof(d_nums), 1, fp);
    while(current != NULL)
    {
        tmp.data = current->data;
        current = current->next;
        fwrite(&tmp, sizeof(NonePointerStack), 1, fp);
    }
    printf("%d Datas has been saved!\n", d_nums);
    fclose(fp);


}

void FreeMemory(){
    Stack *tmp;
    while(top != NULL)
    {
    tmp = top->next;
    free(top);
    top = tmp;
    }
}

void PrintAll(){

    Stack *tmp=top;

    while(tmp != NULL)
    {
        printf("%d\n", tmp->data);
        tmp = tmp->next;
    }

}

void Search(){

    Stack *tmp = top;
    int data;
    int pos = 1;
    printf("Enter Data to Search:\n");
    scanf("%d", &data);
    
    while(tmp != NULL)
    {
        if(tmp->data == data)
        {
            printf("Position of %d is :%d\n", data, pos);
        }
        tmp = tmp->next;
        pos++;
    }

}