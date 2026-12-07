//Haris Jawaid 25K-3005
#include <iostream>
#include <iomanip>
using namespace std;
enum State { EMPTY,OCCUPIED,DELETED };
class HashTable {
    int* keys;State* state;int size,active,deleted;
public:
    HashTable(int capacity) {
        size=capacity;keys=new int[size];state=new State[size];
        for(int i=0;i<size;i++){state[i]=EMPTY;keys[i]=-1;}
        active=0;deleted=0;
    }
    ~HashTable(){delete[] keys;delete[] state;}
    int insert(int key) {
        int firstDeleted=-1,start=key%size;
        for(int i=0;i<size;i++) {
            int index=(start+i)%size;
            if(state[index]==OCCUPIED&&keys[index]==key)return index;
            if(state[index]==DELETED&&firstDeleted==-1)firstDeleted=index;
            if(state[index]==EMPTY) {
                if(firstDeleted!=-1)index=firstDeleted;
                keys[index]=key;if(state[index]==DELETED)deleted--;
                state[index]=OCCUPIED;active++;return index;
            }
        }
        if(firstDeleted!=-1){keys[firstDeleted]=key;state[firstDeleted]=OCCUPIED;deleted--;active++;return firstDeleted;}
        return -1;
    }
    bool remove(int key) {
        int start=key%size;
        for(int i=0;i<size;i++) {
            int index=(start+i)%size;if(state[index]==EMPTY)return false;
            if(state[index]==OCCUPIED&&keys[index]==key){state[index]=DELETED;active--;deleted++;return true;}
        }
        return false;
    }
    int search(int key,int& probes,bool show) {
        int start=key%size;probes=0;if(show)cout<<"Probing Sequence: ";
        for(int i=0;i<size;i++) {
            int index=(start+i)%size;probes++;
            if(show){if(probes>1)cout<<" -> ";cout<<index;}
            if(state[index]==EMPTY)break;
            if(state[index]==OCCUPIED&&keys[index]==key){if(show)cout<<endl;return index;}
        }
        if(show)cout<<endl;return -1;
    }
    void display(const char* title) {
        cout<<title<<"\n\n";
        for(int i=0;i<size;i++) {
            cout<<i<<": ";
            if(state[i]==EMPTY)cout<<"EMPTY";
            else if(state[i]==DELETED)cout<<"DELETED";
            else cout<<keys[i];
            cout<<endl;
        }
    }
    void cleanup() {
        int* oldKeys=new int[size];State* oldState=new State[size];
        for(int i=0;i<size;i++){oldKeys[i]=keys[i];oldState[i]=state[i];state[i]=EMPTY;keys[i]=-1;}
        active=0;deleted=0;
        for(int i=0;i<size;i++)if(oldState[i]==OCCUPIED)insert(oldKeys[i]);
        delete[] oldKeys;delete[] oldState;
    }
    int getActive(){return active;}
    int getDeleted(){return deleted;}
    int getSize(){return size;}
};
int main() {
    int size,n;cin>>size>>n;HashTable table(size);int ids[1000];
    for(int i=0;i<n;i++){cin>>ids[i];table.insert(ids[i]);}
    int cancelledCount;cin>>cancelledCount;int cancelled[1000];
    for(int i=0;i<cancelledCount;i++)cin>>cancelled[i];
    table.display("Initial Hash Table:");
    for(int i=0;i<cancelledCount;i++)table.remove(cancelled[i]);
    int threshold,searchID;cin>>threshold>>searchID;
    table.display("Hash Table After Cancellations:");
    cout<<"\nActive Tickets: "<<table.getActive()<<"\nDeleted Positions: "<<table.getDeleted()<<endl;
    int beforeProbes;int beforeIndex=table.search(searchID,beforeProbes,true);
    cout<<"\nSearch Before Cleanup:\n";
    if(beforeIndex!=-1)cout<<"Ticket "<<searchID<<" Found at Index "<<beforeIndex<<endl;
    else cout<<"Ticket Not Found\n";
    cout<<"Total Probes: "<<beforeProbes<<endl;
    if(table.getDeleted()>=threshold){cout<<"\nCleanup Threshold Reached\nRehashing Started\n";table.cleanup();}
    table.display("\nUpdated Hash Table:");
    int afterProbes;int afterIndex=table.search(searchID,afterProbes,true);
    cout<<"\nSearch After Cleanup:\n";
    if(afterIndex!=-1)cout<<"Ticket "<<searchID<<" Found at Index "<<afterIndex<<endl;
    else cout<<"Ticket Not Found\n";
    cout<<"Total Probes: "<<afterProbes<<endl;
    cout<<"Active Tickets: "<<table.getActive()<<"\nDeleted Positions: "<<table.getDeleted()
        <<"\nTable Capacity: "<<table.getSize()<<endl;
    int reduction=beforeProbes-afterProbes;
    double percentage=beforeProbes==0?0.0:(double)reduction/beforeProbes*100.0;
    cout<<"\nReduction in Search Probes: "<<reduction<<endl;
    cout<<fixed<<setprecision(0)<<"Search Probe Reduction: "<<percentage<<"%\n";
    cout<<"\nHash Table Cleanup Successful\n";return 0;
}
