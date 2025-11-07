#include<stdio.h>
#define size 20

int hash(int key){
return key%size;
}

void insert(int table[],int key){
int index=hash(key); 
while(table[index]!=-1){ 
    index=(index+1)%size;
}
table [index]=key;
}
  void display(int table[]){

  printf("HASH TABLE");
  for(int i=0;i<size;i++){
    printf("\n index %d=%d\n",i,table[i]);
  }
  }
int main(){
 int hashtable[size];
 for(int i=0;i<size;i++){
    hashtable[i]=-1;
 }
int key[]={20,40,60,80,100,120};
int n=sizeof(key)/sizeof(key[0]);
for(int i=0;i<n;i++){
    insert(hashtable,key[i]);
}
display(hashtable);
}