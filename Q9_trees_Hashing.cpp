//Haris Jawaid 25K-3005
#include <iostream>
using namespace std;
struct Node { int data;Node* left;Node* right; };
Node* createTree(int a[],int n,int i) {
    if(i>=n||a[i]==-1)return NULL;
    Node* p=new Node;p->data=a[i];p->left=createTree(a,n,2*i+1);p->right=createTree(a,n,2*i+2);return p;
}
void inorder(Node* p){if(p==NULL)return;inorder(p->left);cout<<p->data<<" ";inorder(p->right);}
bool isBST(Node* p,long long low,long long high) {
    if(p==NULL)return true;
    if(p->data<=low||p->data>=high)return false;
    return isBST(p->left,low,p->data)&&isBST(p->right,p->data,high);
}
int height(Node* p) {
    if(p==NULL)return 0;
    int l=height(p->left),r=height(p->right);return 1+(l>r?l:r);
}
int balanceFactor(Node* p){return p==NULL?0:height(p->left)-height(p->right);}
void displayAll(Node* p) {
    if(p==NULL)return;
    displayAll(p->left);
    cout<<p->data<<"\t"<<height(p)<<"\t\t"<<balanceFactor(p)<<endl;
    displayAll(p->right);
}
void countImbalanced(Node* p,int& count) {
    if(p==NULL)return;
    int bf=balanceFactor(p);if(bf< -1||bf>1)count++;
    countImbalanced(p->left,count);countImbalanced(p->right,count);
}
void displayImbalanced(Node* p) {
    if(p==NULL)return;
    displayImbalanced(p->left);
    int bf=balanceFactor(p);if(bf< -1||bf>1)cout<<p->data<<": Balance Factor = "<<bf<<endl;
    displayImbalanced(p->right);
}
int main() {
    int n;cin>>n;int a[100];for(int i=0;i<n;i++)cin>>a[i];
    Node* root=createTree(a,n,0);
    cout<<"Inorder Traversal:\n";inorder(root);cout<<"\n\n";
    bool bst=isBST(root,-2147483649LL,2147483648LL);
    cout<<"BST Validation: "<<(bst?"Valid":"Invalid")<<endl;
    int h=height(root),count=0;countImbalanced(root,count);
    if(count==0){cout<<"\nNode\tHeight\t\tBalance Factor\n";displayAll(root);}
    else{cout<<"\nImbalanced Nodes:\n";displayImbalanced(root);}
    cout<<"\nTree Height: "<<h<<"\nTotal Imbalanced Nodes: "<<count<<endl;
    cout<<"\nAVL Validation: "<<(bst&&count==0?"Valid":"Invalid")<<endl;
    return 0;
}
