//Haris Jawaid 25K-3005
#include <iostream>
using namespace std;
struct Bid { int bidderID; int amount; };
bool before(Bid a,Bid b) { return a.amount!=b.amount ? a.amount>b.amount : a.bidderID<b.bidderID; }
int partition(Bid a[],int low,int high) {
    Bid pivot=a[high]; int i=low-1;
    for(int j=low;j<high;j++) if(before(a[j],pivot)) { i++; Bid t=a[i];a[i]=a[j];a[j]=t; }
    Bid t=a[i+1];a[i+1]=a[high];a[high]=t; return i+1;
}
void quickSort(Bid a[],int low,int high) {
    if(low<high) { int p=partition(a,low,high);quickSort(a,low,p-1);quickSort(a,p+1,high); }
}
Bid quickSelect(Bid a[],int low,int high,int target,int& ops) {
    if(low==high) return a[low];
    int p=partition(a,low,high);ops++;
    if(p==target) return a[p];
    if(target<p) return quickSelect(a,low,p-1,target,ops);
    return quickSelect(a,p+1,high,target,ops);
}
int main() {
    int n;cin>>n;Bid a[1000],original[1000];
    for(int i=0;i<n;i++){cin>>a[i].bidderID>>a[i].amount;original[i]=a[i];}
    int k;cin>>k;quickSort(a,0,n-1);
    cout<<"Auction Leaderboard:\n\nRank   Bidder ID     Amount\n";
    for(int i=0;i<n;i++) cout<<i+1<<"      "<<a[i].bidderID<<"           "<<a[i].amount<<endl;
    cout<<"\nHighest Bid: "<<a[0].amount<<"\nWinning Bidder: "<<a[0].bidderID<<endl;
    int ops=0;Bid result=quickSelect(original,0,n-1,k-1,ops);
    cout<<"\nQuickselect Result:\n\nRequired Rank: "<<k<<"\nBidder ID: "<<result.bidderID
        <<"\nBidding Amount: "<<result.amount<<"\nPartition Operations: "<<ops<<endl;
    return 0;
}
