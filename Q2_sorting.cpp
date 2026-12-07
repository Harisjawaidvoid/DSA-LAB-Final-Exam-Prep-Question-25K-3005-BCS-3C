//Haris Jawaid 25K-3005
#include <iostream>
#include <string>
using namespace std;
struct Student { int id; string name; int score; };
void countingSort(Student a[], int n, int exp) {
    Student output[1000]; int count[10] = {0};
    for (int i=0;i<n;i++) count[(a[i].score/exp)%10]++;
    for (int i=1;i<10;i++) count[i]+=count[i-1];
    for (int i=n-1;i>=0;i--) { int d=(a[i].score/exp)%10; output[--count[d]]=a[i]; }
    for (int i=0;i<n;i++) a[i]=output[i];
}
void radixSort(Student a[], int n) {
    for (int exp=1;1000/exp>0;exp*=10) countingSort(a,n,exp);
    int i=0;
    while(i<n) {
        int j=i+1; while(j<n && a[j].score==a[i].score) j++;
        for(int l=i,r=j-1;l<r;l++,r--) { Student t=a[l]; a[l]=a[r]; a[r]=t; }
        i=j;
    }
    for(int l=0,r=n-1;l<r;l++,r--) { Student t=a[l]; a[l]=a[r]; a[r]=t; }
    i=0;
    while(i<n) {
        int j=i+1; while(j<n && a[j].score==a[i].score) j++;
        for(int l=i,r=j-1;l<r;l++,r--) { Student t=a[l]; a[l]=a[r]; a[r]=t; }
        i=j;
    }
}
int main() {
    int n; cin>>n; Student a[1000];
    for(int i=0;i<n;i++) cin>>a[i].id>>a[i].name>>a[i].score;
    int seats,threshold; cin>>seats>>threshold; radixSort(a,n);
    cout<<"Merit List:\n\nRank   ID     Name      Score\n";
    for(int i=0;i<n;i++) cout<<i+1<<"      "<<a[i].id<<"    "<<a[i].name<<"    "<<a[i].score<<endl;
    cout<<"\nAdmitted Students:\n";
    for(int i=0;i<seats;i++) cout<<a[i].name<<" "; cout<<endl;
    cout<<"\nScholarship Eligible Students:\n"; int sc=0;
    for(int i=0;i<seats;i++) if(a[i].score>=threshold) { cout<<a[i].name<<" "; sc++; }
    cout<<"\n\nWaiting List:\n";
    for(int i=seats;i<n;i++) cout<<a[i].name<<" "; cout<<endl;
    cout<<"\nAdmission Cutoff Score: "<<a[seats-1].score<<endl;
    cout<<"Total Admitted Students: "<<seats<<endl;
    cout<<"Total Scholarship Students: "<<sc<<endl;
    return 0;
}
