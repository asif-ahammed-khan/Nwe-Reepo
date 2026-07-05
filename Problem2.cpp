#include<iostream>
#include<vector>

using namespace std;

class Queue{
private:
    int* arr;
    int front;
    int rear;
    int capacity;

public:
    Queue(int size){
        capacity = size;
        arr = new int[capacity];
        front = 0;
        rear = 0;
    }

    ~Queue(){
        delete[] arr;
    }

    void enqueue(int value){
        if(rear < capacity){
            arr[rear++] = value;
        }
    }

    int dequeue(){
        if (front < rear){
            return arr[front++];
        }
        return -1;
    }

    bool isEmpty(){
        return front == rear;
    }
};

void findShortestDistances(int n, int e, vector<int> adj[], int source){
    vector<int> distance(n + 1, -1);
    
    Queue q(n + 1);

    distance[source] = 0;
    q.enqueue(source);

    
    while (!q.isEmpty()){
        int u = q.dequeue();

        for(int v : adj[u]){
            if(distance[v] == -1){ 
                distance[v] = distance[u] + 1;
                q.enqueue(v);
            }
        }
    }

    for(int i = 1; i <= n; i++){
        cout<<"Node "<<i<< ": ";

        if(distance[i] == -1){ 
            cout<<"Unreachable"<<endl;
        }
        else{
        cout<<distance[i]<<endl;
        }
    }
}

int main(){
    int v, e;
    cout<<"Number of Vertex: ";
    cin>>v;
    cout<<"Number of Edges: ";
    cin>>e;

    vector<int> adj[v + 1];

    cout<<"Enter the edges (u v):"<<endl;
    for(int i = 0; i < e; i++){
        int u, n;
        cin>>u>>n;
        adj[u].push_back(n);
        adj[n].push_back(u);
    }

    int source;
    cout<<"Source Vertex: ";
    cin>>source;

    cout<<"Result:"<<endl;
    findShortestDistances(v, e, adj, source);

    return 0;
}