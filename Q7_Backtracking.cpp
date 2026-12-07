//Haris Jawaid 25K-3005
#include <iostream>
using namespace std;
int tasks[12],assignment[12],teamSum[12],n,k,target;
bool distribute(int index) {
    if(index==n) {
        for(int i=0;i<k;i++) if(teamSum[i]!=target) return false;
        return true;
    }
    for(int i=0;i<k;i++) {
        if(teamSum[i]+tasks[index]<=target) {
            teamSum[i]+=tasks[index];assignment[index]=i;
            if(distribute(index+1)) return true;
            teamSum[i]-=tasks[index];
            if(teamSum[i]==0) break;
        }
    }
    return false;
}
int main() {
    cin>>n;int total=0;
    for(int i=0;i<n;i++){cin>>tasks[i];total+=tasks[i];}
    cin>>k;cout<<"Total Workload: "<<total<<" Hours\n";
    if(k<=0||k>n||total%k!=0){cout<<"Equal Workload Distribution Impossible!\n";return 0;}
    target=total/k;cout<<"Required Workload per Team: "<<target<<" Hours\n";
    for(int i=0;i<k;i++)teamSum[i]=0;
    if(distribute(0)) {
        for(int i=0;i<k;i++){cout<<"\nTeam "<<i+1<<": ";for(int j=0;j<n;j++)if(assignment[j]==i)cout<<tasks[j]<<" ";}
        cout<<"\n\nEqual Workload Distribution Successful!\n";
    } else cout<<"Equal Workload Distribution Impossible!\n";
    return 0;
}
