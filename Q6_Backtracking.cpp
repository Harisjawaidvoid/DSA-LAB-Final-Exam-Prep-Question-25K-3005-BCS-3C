//Haris Jawaid 25K-3005
#include <iostream>
using namespace std;
const int INF=1000000000;
int main() {
    int n,m;cin>>n>>m;int graph[100][100];
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)graph[i][j]=(i==j)?0:INF;
    for(int i=0;i<m;i++){int u,v,cost;cin>>u>>v>>cost;if(cost<graph[u][v])graph[u][v]=graph[v][u]=cost;}
    int start;cin>>start;int key[100],parent[100];bool inMST[100]={false};
    for(int i=0;i<n;i++){key[i]=INF;parent[i]=-1;}key[start]=0;
    int total=0,maximum=0,selected=0;
    cout<<"Selected Fiber-Optic Connections:\n\nConnection      Installation Cost\n";
    for(int c=0;c<n;c++) {
        int u=-1;
        for(int v=0;v<n;v++)if(!inMST[v]&&(u==-1||key[v]<key[u]))u=v;
        if(u==-1||key[u]==INF)break;
        inMST[u]=true;
        if(parent[u]!=-1) {
            cout<<parent[u]<<" - "<<u<<"\t\t"<<key[u]<<endl;total+=key[u];
            if(key[u]>maximum)maximum=key[u];selected++;
        }
        for(int v=0;v<n;v++)if(!inMST[v]&&graph[u][v]<key[v]){key[v]=graph[u][v];parent[v]=u;}
    }
    if(selected!=n-1)cout<<"\nConnecting all buildings is impossible.\n";
    else {
        cout<<"\nTotal Connections Installed: "<<selected<<endl;
        cout<<"Minimum Installation Cost: "<<total<<" units\n";
        cout<<"Maximum Selected Connection Cost: "<<maximum<<" units\n";
        cout<<"\nAll Buildings Successfully Connected!\n";
    }
    return 0;
}
