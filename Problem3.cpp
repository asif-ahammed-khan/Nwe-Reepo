#include <iostream>
#include <vector>
using namespace std;

class Stack{
    int arr[100];
    int top;

public:
    Stack(){
        top = -1;
    }

    void push(int x){
        arr[++top] = x;
    }

    void pop(){
        top--;
    }

    bool contains(int x){
        for(int i = 0; i <= top; i++){
            if(arr[i] == x)
                return true;
        }
        return false;
    }
};

vector<vector<int>> graph;
vector<bool> visited;
Stack st;
int cycle_u = -1, cycle_v = -1;

void DFS(int u){
    visited[u] = true;
    st.push(u);

    for(int v : graph[u]){
        if(!visited[v]){
            cout<<"Edge_"<<u<<v <<": TE"<<endl;
            DFS(v);
        }
        else if(st.contains(v)){
            cout<<"Edge_"<<u<<v<<": BE"<<endl;
            cycle_u = u;
            cycle_v = v;
        }
    }

    st.pop();
}

int main(){
    int v, e;

    cout<<"Number of vertex: ";
    cin>>v;
     cout<<"Number of edges: ";
    cin>>e;

    graph.resize(v + 1);
    visited.resize(v + 1, false);

     cout<<"Enter the directed edges: "<<endl;
    for(int i = 0; i < e; i++){
        int x, y;
        cin>>x>>y;
        graph[x].push_back(y);
    }

    for(int i = 1; i <= v; i++){
        if(!visited[i]){
            DFS(i);
        }
    }

    if(cycle_u != -1){
        cout<<"The cycle is created due to the edge "<<cycle_u<<cycle_v;
    }

    return 0;
}
