#include<iostream>
#include<algorithm>
using namespace std;

class Node{
public:
    string name;
    int roll,marks;
    Node *left,*right;
    Node(string n,int r,int m){
        name=n;roll=r;marks=m;
        left=right=NULL;
    }
};

Node* h[20];
int n=0;

void swapData(Node*a,Node*b){
    swap(a->name,b->name);
    swap(a->roll,b->roll);
    swap(a->marks,b->marks);
}

void insert(string name,int roll,int marks){
    h[++n]=new Node(name,roll,marks);
    if(n>1){
        if(n%2==0)h[n/2]->left=h[n];
        else h[n/2]->right=h[n];
    }
    int i=n;
    while(i>1&&h[i]->marks>h[i/2]->marks){
        swapData(h[i],h[i/2]);
        i/=2;
    }
}

void down(int i){
    int c;
    while(2*i<=n){
        c=2*i;
        if(c+1<=n&&h[c+1]->marks>h[c]->marks)c++;
        if(h[i]->marks>=h[c]->marks)break;
        swapData(h[i],h[c]);
        i=c;
    }
}

void show(){
    for(int i=1;i<=n;i++)
        cout<<h[i]->name<<" "<<h[i]->roll<<" "<<h[i]->marks<<endl;
}

void del(){
    if(n==0)return;
    cout<<"Deleted: "<<h[1]->name<<endl;
    swapData(h[1],h[n]);
    if(n%2==0)h[n/2]->left=NULL;
    else h[n/2]->right=NULL;
    delete h[n];
    h[n--]=NULL;
    if(n>0)down(1);
}

int main(){
    insert("Ali",1,80);
    insert("Ahmed",2,90);
    insert("Sara",3,85);
    insert("Usman",4,75);
    insert("Zain",5,95);
    insert("Hina",6,88);

    cout<<"Student Heap:"<<endl;
    show();
    del();
    cout<<"Updated Heap:"<<endl;
    show();
}
