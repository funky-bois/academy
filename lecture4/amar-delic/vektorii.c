#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<math.h>

typedef struct{
    int *elements;
    int size;
    int capacity;
}vector;

//header file za sirotinju///////////////////////////////////////////////////////////////////////
int size(vector *v){
    int size = v->size;
    return size;
}

void shrink(vector *v){
    if(v->capacity<=1){return;}
    if(v->capacity >= v->size*4){
        int* newmemory = realloc(v->elements, (v->capacity)/2*sizeof(int));
        v->elements=newmemory;
        v->capacity/=2;
        if(v->capacity<1){v->capacity=1;}
    }
}


int capacity(vector *v){
    int kap = v->capacity;
    return kap;
}

int is_empty(vector *v){
    if(v->size==0){
        return true;
    }
    return false;
}

int at(vector *v, int val){
    if(val>=v->size || val<0){
        return -1;
    }
    else{
        int temp = *(v->elements+val);
        return temp;
    }
}
void push_back(vector *v, int in){
    if(v->size==v->capacity){
        int* newmemory = realloc(v->elements, (v->size)*sizeof(int)*2);
        v->elements=newmemory;
        v->capacity*=2;
    }

    v->elements[v->size]=in;
    v->size++;
}

void prepend(vector *v, int in){
    if(v->size==v->capacity){
        int* newmemory = realloc(v->elements, (v->size)*sizeof(int)*2);
        v->elements=newmemory;
        v->capacity*=2;
    }
    for(int u = v->size-1; u>=0; u--){
        v->elements[u+1]=v->elements[u];
    }
    v->elements[0]=in;
    v->size++;
}

void insert(vector *v, int index, int val){
    if(index>v->size || index<0){
        printf("Invalid index.");
        return;
    }

    if(v->size==v->capacity){
        int* newmemory = realloc(v->elements, (v->capacity)*sizeof(int)*2);
        v->elements=newmemory;
        v->capacity*=2;
    }
    for(int u = v->size-1; u>=index; u--){
        v->elements[u+1]=v->elements[u];
    }
    v->size++;
    v->elements[index]=val;
}

void printajsve(vector*v){
    for(int u = 0; u<v->size; u++){
        printf("%d ", v->elements[u]);
    }
}

int find(vector*v, int val, int start, int end){
    for(int u = start; u<end; u++){
        if(v->elements[u]==val){
            return u;
        }
    }
    return -1;
}

void delete(vector*v, int index){
    if(index>v->size || index<0){
        printf("Invalid index");
        return;
    }
    if(v->size<=0){return;}
    for(int u = index; u<v->size; u++){
        v->elements[u]=v->elements[u+1];
    }
    v->size--;
    shrink(v);
}

//////////////////////////////////////////////////////////////////////////////////

bool operation(char* inp, vector *v){
    int inp_end=-1;
    do{
        inp_end++;
    }while(inp[inp_end]!='\0');

    if(!strcmp(inp, "size()")){
        printf("%d",size(v));
        return true;
    }

    else if(!strcmp(inp, "capacity()")){
        printf("%d \n",capacity(v));
        return true;
    }

    else if(!strcmp(inp, "is_empty()")){
        printf("%d", is_empty(v));
        return true;
    }

    //check for push()
    else if(inp[0]=='p' && inp[1]=='u' && inp[2]=='s' &&
    inp[3]=='h' && inp[4]=='(' && inp[inp_end-1]==')'){
        //extract number from ()
        int val=0;
        int multiplier=1;
        for(int u = inp_end-2; u>4; u--){
            if(inp[u]-'0'<0 || inp[u]-'0'>9){return false;}
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }
        push_back(v, val);
        return true;
    }

    //check for at()
    else if(inp[0]=='a' && inp[1]=='t' && inp[2]=='(' && inp[inp_end-1]==')'){
        if(inp[2]=='(' && inp[3]==')'){
            printf("at() pozvan bez parametra");
            return true;
        }
        //extracts the int from ()
        int val=0;
        int multiplier=1;
        for(int u = inp_end-2; u>2; u--){
            if(inp[u]-'0'<0 || inp[u]-'0'>9){return false;}
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }

        int at_return = ("%d",at(v, val));
        if(at_return==-1){
            printf("std::out_of_range");
        }
        else{
            printf("%d",at_return);
        }
        return true;
    }

    //check for prepend()
    else if(inp[0]=='p' && inp[1]=='r' && inp[2]=='e' && inp[3]=='p'
    && inp[4]=='e' && inp[5] =='n'  && inp[6] == 'd' && inp[7] == '(' && inp[inp_end-1]==')'){
        //extracts the int from ()
        int val=0;
        int multiplier=1;
        for(int u = inp_end-2; u>7; u--){
            if(inp[u]-'0'<0 || inp[u]-'0'>9){return false;}
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }
        prepend(v, val);
        return true;
    }

    //check for insert()
    else if(inp[0]=='i' && inp[1]=='n' && inp[2]=='s' && inp[3]=='e'
    && inp[4]=='r' && inp[5] =='t'  && inp[6] == '(' && inp[inp_end-1]==')'){
        //extracts value to insert and index to insert at from ()
        int val=0;
        int index=0;
        int multiplier=1;
        int comma_index = 0;

        for(int u = 6; u<inp_end; u++){
            if(inp[u]==','){
                comma_index=u;
                break;
            }
            else if(u==inp_end-1){
                printf("insert() zahtjeva dva elementa (index, value)");
                return true;
            }
        }

        //extract second parameter from ()
        for(int u = inp_end-2; u>comma_index; u--){
            if(inp[u]-'0'<0 || inp[u]-'0'>9){return false;}
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }
        //extract first parameter from ()
        multiplier=1;
        for(int u = comma_index-1; u>6; u--){
            if(inp[u]-'0'<0 || inp[u]-'0'>9){return false;}
            index+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }

        insert(v, index, val);
        return true;
    }

    //check for pop()
    else if(!strcmp(inp, "pop()")){
        if(v->size==0){
            return true;
        }
        v->size--;
        shrink(v);
        return true;
    }

    //check for find()
    else if(inp[0]=='f' && inp[1] == 'i' && inp[2] == 'n' && inp[3] == 'd'
    && inp[4] == '(' && inp[inp_end-1]==')'){
        int val=0;
        int multiplier=1;
        for(int u = inp_end-2; u>4; u--){
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }

        printf("%d",find(v,val,0,v->size));
        return true;
    }

    else if(!strcmp(inp, "printajsve")){
        printajsve(v);
        return true;
    }

    //check for remove()
    else if(inp[0]=='r' && inp[1]=='e' && inp[2]=='m' && inp[3]=='o'
    && inp[4]=='v' && inp[5]=='e' && inp[6]=='(' && inp[inp_end-1]==')'){
        int val=0;
        int multiplier=1;
        for(int u = inp_end-2; u>6; u--){
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }

        int return_value=0;
        do{
            return_value = find(v, val, return_value, v->size);
            //printf("%d ", return_value);
            if(return_value!=-1){
                delete(v, return_value);
            }
        }while(return_value!=-1 ||return_value == v->size);
        return true;
    }

    //check for delete()
    else if(inp[0]=='d' && inp[1]=='e' && inp[2]=='l' && inp[3]=='e' &&
    inp[4]=='t' && inp[5]=='e' && inp[6]=='(' && inp[inp_end-1]==')'){
        int val=0;
        int multiplier=1;
        for(int u = inp_end-2; u>6; u--){
            if(inp[u]-'0'<0 || inp[u]-'0'>9){return false;}
            val+=(inp[u]-'0')*multiplier;
            multiplier*=10;
        }

        delete(v,val);
        return true;
    }

    else{
        return false;
    }
}

vector initialize(int in){
    vector v;
    int stepen=3;
    int initialmemory=0;
    do{
        stepen++;
        initialmemory=(int)pow(2, stepen);
    }while(in>initialmemory);

    v.elements = malloc(initialmemory*sizeof(int));
    v.size=0;
    v.capacity=initialmemory;
    return v;
}

int main(){
    int vectorsize=0;

    printf("Unesi broj elemenata: ");
    scanf("%d", &vectorsize);
    vector v = initialize(vectorsize);

    printf("Unesi elemente: ");

    for(int u = 0; u<vectorsize; u++){
        int in;
        scanf("%d", &in);
        push_back(&v,in);
    }


    printf("\n \n \n Ko unese razmak u unosu nek ide kuci\n \n \n");

    while(true){
        printf("\n");
        printf("Unesi operaciju ili 0 za izlaz: ");
        char inp[45];

        scanf("%s", inp);

        if(strcmp(inp, "0")==false){
            return 0;
        }

        bool operation_validity = operation(inp, &v);

        if(operation_validity==false){
            printf("%s nije validna operacija \n", inp);
        }
    }

}
