//Haris Jawaid 25K-3005
#include <iostream>
using namespace std;
const int INF=1000000000;
struct Road { int u,v,time,limit; };
int main() {
    int n,m;cin>>n>>m;Road roads[10000];int graph[100][100];
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)graph[i][j]=(i==j)?0:INF;
    for(int i=0;i<m;i++)cin>>roads[i].u>>roads[i].v>>roads[i].time>>roads[i].limit;
    int source,destination,weight;cin>>source>>destination>>weight;
    cout<<"Excluded Roads:\n";
    for(int i=0;i<m;i++) {
        if(roads[i].limit<weight)
            cout<<roads[i].u<<" - "<<roads[i].v<<" (Weight Limit: "<<roads[i].limit<<" tons)\n";
        else if(roads[i].time<graph[roads[i].u][roads[i].v]) {
            graph[roads[i].u][roads[i].v]=roads[i].time;graph[roads[i].v][roads[i].u]=roads[i].time;
        }
    }
    int dist[100],parent[100];bool visited[100]={false};
    for(int i=0;i<n;i++){dist[i]=INF;parent[i]=-1;}dist[source]=0;
    for(int c=0;c<n;c++) {
        int u=-1;
        for(int i=0;i<n;i++)if(!visited[i]&&(u==-1||dist[i]<dist[u]))u=i;
        if(u==-1||dist[u]==INF)break;
        visited[u]=true;
        for(int v=0;v<n;v++)if(!visited[v]&&graph[u][v]!=INF&&dist[u]+graph[u][v]<dist[v]) {
            dist[v]=dist[u]+graph[u][v];parent[v]=u;
        }
    }
    if(dist[destination]==INF){cout<<"\nNo Safe Transportation Route Exists\n";return 0;}
    int path[100],length=0;for(int v=destination;v!=-1;v=parent[v])path[length++]=v;
    cout<<"\nFastest Valid Route: ";
    for(int i=length-1;i>=0;i--){cout<<path[i];if(i>0)cout<<" -> ";}
    cout<<"\n\nMinimum Travel Time: "<<dist[destination]<<" hours\nTransportation Route Available\n";
    return 0;
}
