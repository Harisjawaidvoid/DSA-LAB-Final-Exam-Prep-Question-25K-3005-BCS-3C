//Haris Jawaid 25K-3005
#include <iostream>
#include <iomanip>
using namespace std;
long long inversions=0;
void merge(int a[],int low,int mid,int high) {
    int temp[1000],i=low,j=mid+1,k=0;
    while(i<=mid&&j<=high) {
        if(a[i]<=a[j]) temp[k++]=a[i++];
        else { temp[k++]=a[j++];inversions+=mid-i+1; }
    }
    while(i<=mid) temp[k++]=a[i++];
    while(j<=high) temp[k++]=a[j++];
    for(i=0;i<k;i++) a[low+i]=temp[i];
    for(i=low;i<=high;i++) cout<<a[i]<<" "; cout<<endl;
}
void mergeSort(int a[],int low,int high) {
    if(low>=high)return;
    int mid=(low+high)/2;mergeSort(a,low,mid);mergeSort(a,mid+1,high);merge(a,low,mid,high);
}
int main() {
    int n;cin>>n;int a[1000];for(int i=0;i<n;i++)cin>>a[i];
    cout<<"Merged Subarrays:\n\n";mergeSort(a,0,n-1);
    cout<<"\nCorrected Production Sequence:\n";for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<endl;
    long long maximum=(long long)n*(n-1)/2;
    double disorder=maximum==0?0.0:(double)inversions/maximum*100.0;
    cout<<"\nTotal Inversions: "<<inversions<<"\nMaximum Possible Inversions: "<<maximum<<endl;
    cout<<fixed<<setprecision(2)<<"Production Disorder: "<<disorder<<"%\n\nClassification:\n";
    if(disorder==0)cout<<"Fully Organized\n";
    else if(disorder<=25)cout<<"Slightly Disorganized\n";
    else if(disorder<=50)cout<<"Moderately Disorganized\n";
    else cout<<"Highly Disorganized\n";
    return 0;
}
