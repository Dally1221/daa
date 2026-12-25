// Topological sorting using DFS (with cycle detection)
#include <bits/stdc++.h>
using namespace std;

// state: 0 = unvisited, 1 = on recursion stack, 2 = finished
bool dfs(int u,const vector<vector<int>>&g,vector<int>&st,vector<int>&order){
    st[u]=1;
    for(int v:g[u]){
        if(st[v]==1) return false;                 // back edge => cycle
        if(st[v]==0 && !dfs(v,g,st,order)) return false;
    }
    st[u]=2; order.push_back(u);                   // add after all successors
    return true;
}
bool topoDFS(const vector<vector<int>>&g,vector<int>&order){
    vector<int>st(g.size(),0); order.clear();
    for(int i=0;i<(int)g.size();i++)
        if(!st[i] && !dfs(i,g,st,order)) return false;
    reverse(order.begin(),order.end());
    return true;
}
// Alternative: Kahn's in-degree (BFS) method
bool topoKahn(const vector<vector<int>>&g,vector<int>&order){
    vector<int>in(g.size(),0); order.clear();
    for(auto&l:g) for(int v:l) in[v]++;
    queue<int>q;
    for(int i=0;i<(int)g.size();i++) if(!in[i]) q.push(i);
    while(!q.empty()){
        int u=q.front(); q.pop(); order.push_back(u);
        for(int v:g[u]) if(--in[v]==0) q.push(v);
    }
    return order.size()==g.size();
}
double ms(function<void()> f){
    auto s=chrono::steady_clock::now(); f();
    return chrono::duration<double,milli>(chrono::steady_clock::now()-s).count();
}
int main(int argc,char**argv){
    if(argc>1){
        for(int n:{1000,5000,10000,20000,40000}){
            vector<vector<int>>g(n);
            for(int i=0;i<5*n;i++){ int a=rand()%n,b=rand()%n; if(a!=b) g[min(a,b)].push_back(max(a,b)); }
            vector<int>o; double t1=0,t2=0;
            for(int i=0;i<10;i++){ t1+=ms([&]{topoDFS(g,o);}); t2+=ms([&]{topoKahn(g,o);}); }
            printf("%d %.3f %.3f\n",n,t1/10,t2/10);
        }
        return 0;
    }
    int V,E; cout<<"Enter vertices and edges: "<<flush; cin>>V>>E;
    vector<vector<int>>g(V);
    for(int i=0;i<E;i++){ int u,v; cout<<"Edge "<<i+1<<" (u v): "<<flush; cin>>u>>v; g[u].push_back(v); }
    vector<int>o;
    if(!topoDFS(g,o)){ cout<<"Cycle detected: topological order not possible\n"; return 0; }
    cout<<"Topological order (DFS): "; for(int x:o) cout<<x<<" "; cout<<"\n";
}
