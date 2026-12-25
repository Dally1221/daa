// Generating permutations, combinations and subsets
#include <bits/stdc++.h>
using namespace std;
bool show=true; long long cnt=0;

// Print one object (or only count it while benchmarking)
void out(const vector<int>&v){
    cnt++;
    if(!show) return;
    cout<<"{";
    for(size_t i=0;i<v.size();i++) cout<<(i?" ":"")<<v[i];
    cout<<"} ";
}
// Permutations by swapping (backtracking)
void perm(vector<int>&a,int k){
    if(k==(int)a.size()){ out(a); return; }
    for(int i=k;i<(int)a.size();i++){
        swap(a[k],a[i]); perm(a,k+1); swap(a[k],a[i]);
    }
}
// Combinations of r numbers chosen from 1..n
void comb(int start,int n,int r,vector<int>&c){
    if((int)c.size()==r){ out(c); return; }
    for(int i=start;i<=n;i++){ c.push_back(i); comb(i+1,n,r,c); c.pop_back(); }
}
// Subsets using bit masks 0 .. 2^n - 1
void subsets(int n){
    for(long long mask=0;mask<(1LL<<n);mask++){
        vector<int>s;
        for(int i=0;i<n;i++) if(mask>>i&1) s.push_back(i+1);
        out(s);
    }
}
double ms(function<void()> f){
    auto s=chrono::steady_clock::now(); f();
    return chrono::duration<double,milli>(chrono::steady_clock::now()-s).count();
}
int main(int argc,char**argv){
    if(argc>1){ // benchmark: own backtracking vs STL next_permutation
        show=false;
        for(int n=6;n<=11;n++){
            vector<int>a(n); iota(a.begin(),a.end(),1);
            double t1=ms([&]{perm(a,0);});
            double t2=ms([&]{ do{ out(a); }while(next_permutation(a.begin(),a.end())); });
            printf("%d %.3f %.3f\n",n,t1,t2);
        }
        return 0;
    }
    int n,r; cout<<"Enter n and r: "<<flush; cin>>n>>r;
    if(n<0||r<0||r>n){ cout<<"Invalid input: need 0 <= r <= n\n"; return 0; }
    vector<int>a(n),c; iota(a.begin(),a.end(),1);
    cout<<"Permutations: "; cnt=0; perm(a,0); cout<<"\nTotal = "<<cnt<<"\n";
    cout<<"Combinations: "; cnt=0; comb(1,n,r,c); cout<<"\nTotal = "<<cnt<<"\n";
    cout<<"Subsets: "; cnt=0; subsets(n); cout<<"\nTotal = "<<cnt<<"\n";
}
