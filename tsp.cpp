// Travelling Salesperson Problem: Branch-and-Bound vs brute force
#include <bits/stdc++.h>
using namespace std;
int n,best; vector<vector<int>>d; vector<int>mn,path,bestPath; long long nodes;

// Bound = cost so far + cheapest outgoing edge of every city still to be left
void bnb(int u,int cost,int bound,vector<bool>&vis){
    nodes++;
    if((int)path.size()==n){
        if(cost+d[u][0]<best){ best=cost+d[u][0]; bestPath=path; }
        return;
    }
    for(int v=1;v<n;v++){
        if(vis[v]) continue;
        int c=cost+d[u][v], b=bound-mn[u];
        if(c+b>=best) continue;                 // prune
        vis[v]=true; path.push_back(v);
        bnb(v,c,b,vis);
        path.pop_back(); vis[v]=false;          // backtrack
    }
}
void solveBnB(){
    best=INT_MAX; nodes=0; mn.assign(n,INT_MAX); int total=0;
    for(int i=0;i<n;i++){ for(int j=0;j<n;j++) if(i!=j) mn[i]=min(mn[i],d[i][j]); if(n>1) total+=mn[i]; }
    if(n==1){ best=0; bestPath={0}; return; }
    vector<bool>vis(n,false); vis[0]=true; path={0};
    bnb(0,0,total,vis);
}
int solveBrute(){
    vector<int>a; for(int i=1;i<n;i++) a.push_back(i);
    int res=INT_MAX;
    do{
        int c=0,u=0; for(int v:a){ c+=d[u][v]; u=v; }
        res=min(res,c+d[u][0]);
    }while(next_permutation(a.begin(),a.end()));
    return res;
}
double ms(function<void()> f){
    auto s=chrono::steady_clock::now(); f();
    return chrono::duration<double,milli>(chrono::steady_clock::now()-s).count();
}
int main(int argc,char**argv){
    if(argc>1){
        mt19937 g(5);
        for(n=6;n<=12;n++){
            d.assign(n,vector<int>(n,0));
            for(int i=0;i<n;i++) for(int j=0;j<n;j++) if(i!=j) d[i][j]=10+g()%90;
            int r; double t1=ms([&]{r=solveBrute();}), t2=ms([&]{solveBnB();});
            assert(r==best);
            printf("%d %.3f %.3f\n",n,t1,t2);
        }
        return 0;
    }
    cout<<"Enter number of cities: "<<flush; cin>>n;
    d.assign(n,vector<int>(n));
    cout<<"Enter cost matrix:\n";
    for(int i=0;i<n;i++){ cout<<" row "<<i<<": "<<flush; for(int j=0;j<n;j++) cin>>d[i][j]; }
    solveBnB();
    cout<<"Optimal tour: "; for(int x:bestPath) cout<<x<<" -> "; cout<<"0\n";
    cout<<"Minimum cost: "<<best<<"\n";
    cout<<"Nodes explored: "<<nodes<<"\n";
    if(n>1) cout<<"Brute force cost: "<<solveBrute()<<"\n";
}
