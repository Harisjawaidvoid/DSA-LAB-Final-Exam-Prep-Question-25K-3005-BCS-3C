//Haris Jawaid 25K-3005
#include <iostream>
using namespace std;
struct Node { int key,height;Node* left;Node* right; };
int height(Node* p){return p==NULL?0:p->height;}
int maxValue(int a,int b){return a>b?a:b;}
int balanceFactor(Node* p){return p==NULL?0:height(p->left)-height(p->right);}
Node* createNode(int key){Node* p=new Node;p->key=key;p->height=1;p->left=NULL;p->right=NULL;return p;}
Node* rightRotate(Node* y) {
    Node* x=y->left;Node* t=x->right;x->right=y;y->left=t;
    y->height=1+maxValue(height(y->left),height(y->right));
    x->height=1+maxValue(height(x->left),height(x->right));return x;
}
Node* leftRotate(Node* x) {
    Node* y=x->right;Node* t=y->left;y->left=x;x->right=t;
    x->height=1+maxValue(height(x->left),height(x->right));
    y->height=1+maxValue(height(y->left),height(y->right));return y;
}
Node* insert(Node* root,int key) {
    if(root==NULL)return createNode(key);
    if(key<root->key)root->left=insert(root->left,key);
    else if(key>root->key)root->right=insert(root->right,key);
    else return root;
    root->height=1+maxValue(height(root->left),height(root->right));int bf=balanceFactor(root);
    if(bf>1&&key<root->left->key)return rightRotate(root);
    if(bf< -1&&key>root->right->key)return leftRotate(root);
    if(bf>1&&key>root->left->key){root->left=leftRotate(root->left);return rightRotate(root);}
    if(bf< -1&&key<root->right->key){root->right=rightRotate(root->right);return leftRotate(root);}
    return root;
}
Node* minimumNode(Node* root){while(root->left!=NULL)root=root->left;return root;}
Node* deleteNode(Node* root,int key,bool& deleted) {
    if(root==NULL)return root;
    if(key<root->key)root->left=deleteNode(root->left,key,deleted);
    else if(key>root->key)root->right=deleteNode(root->right,key,deleted);
    else {
        deleted=true;
        if(root->left==NULL||root->right==NULL) {
            Node* child=root->left!=NULL?root->left:root->right;delete root;return child;
        } else {
            Node* successor=minimumNode(root->right);root->key=successor->key;
            bool ignored=false;root->right=deleteNode(root->right,successor->key,ignored);
        }
    }
    if(root==NULL)return root;
    root->height=1+maxValue(height(root->left),height(root->right));int bf=balanceFactor(root);
    if(bf>1&&balanceFactor(root->left)>=0) {
        cout<<"LL Imbalance Detected at Node "<<root->key<<"\nRight Rotation Performed\n";return rightRotate(root);
    }
    if(bf>1&&balanceFactor(root->left)<0) {
        cout<<"LR Imbalance Detected at Node "<<root->key<<"\nLeft-Right Rotation Performed\n";
        root->left=leftRotate(root->left);return rightRotate(root);
    }
    if(bf< -1&&balanceFactor(root->right)<=0) {
        cout<<"RR Imbalance Detected at Node "<<root->key<<"\nLeft Rotation Performed\n";return leftRotate(root);
    }
    if(bf< -1&&balanceFactor(root->right)>0) {
        cout<<"RL Imbalance Detected at Node "<<root->key<<"\nRight-Left Rotation Performed\n";
        root->right=rightRotate(root->right);return leftRotate(root);
    }
    return root;
}
void preorder(Node* root){if(root==NULL)return;cout<<root->key<<" ";preorder(root->left);preorder(root->right);}
int countNodes(Node* root){return root==NULL?0:1+countNodes(root->left)+countNodes(root->right);}
bool isBalanced(Node* root) {
    if(root==NULL)return true;int bf=balanceFactor(root);
    return bf>=-1&&bf<=1&&isBalanced(root->left)&&isBalanced(root->right);
}
int main() {
    int n;cin>>n;Node* root=NULL;
    for(int i=0;i<n;i++){int id;cin>>id;root=insert(root,id);}
    cout<<"Initial Preorder Traversal:\n";preorder(root);
    cout<<"\n\nInitial Tree Height: "<<height(root)<<endl;
    int cancelID;cin>>cancelID;bool deleted=false;root=deleteNode(root,cancelID,deleted);
    if(deleted) {
        cout<<"\nBooking "<<cancelID<<" Cancelled Successfully\n";
        cout<<"\nUpdated Preorder Traversal:\n";preorder(root);
        cout<<"\n\nUpdated Tree Height: "<<height(root)<<endl;
        cout<<"Remaining Reservations: "<<countNodes(root)<<endl;
        cout<<"Tree Status: "<<(isBalanced(root)?"Balanced":"Unbalanced")<<endl;
    } else cout<<"\nBooking "<<cancelID<<" Not Found\n";
    return 0;
}
