// Boyer-Moore (bad character + good suffix) compared with brute force
#include <bits/stdc++.h>
using namespace std;
long long cmpCount;

vector<int> brute(const string&t,const string&p){
    vector<int>r; int n=t.size(),m=p.size();
    for(int s=0;s+m<=n;s++){
        int j=0;
        while(j<m){ cmpCount++; if(t[s+j]!=p[j]) break; j++; }
        if(j==m) r.push_back(s);
    }
    return r;
}
vector<int> boyerMoore(const string&t,const string&p){
    vector<int>res; int n=t.size(),m=p.size();
    if(m==0||m>n) return res;
    // Bad character table: last position of each character
    vector<int>last(256,-1);
    for(int i=0;i<m;i++) last[(unsigned char)p[i]]=i;
    // Good suffix table
    vector<int>shift(m+1,0),border(m+1,0);
    int i=m,j=m+1; border[i]=j;
    while(i>0){
        while(j<=m && p[i-1]!=p[j-1]){ if(!shift[j]) shift[j]=j-i; j=border[j]; }
        border[--i]=--j;
    }
    j=border[0];
    for(i=0;i<=m;i++){ if(!shift[i]) shift[i]=j; if(i==j) j=border[j]; }
    // Search: compare right to left
    int s=0;
    while(s<=n-m){
        int k=m-1;
        while(k>=0){ cmpCount++; if(p[k]!=t[s+k]) break; k--; }
        if(k<0){ res.push_back(s); s+=shift[0]; }
        else s+=max(shift[k+1], k-last[(unsigned char)t[s+k]]);
    }
    return res;
}
double ms(function<void()> f){
    auto s=chrono::steady_clock::now(); f();
    return chrono::duration<double,milli>(chrono::steady_clock::now()-s).count();
}
int main(int argc,char**argv){
    if(argc>1){ // random text over 26 letters, pattern of length 10
        mt19937 g(3); string p="algorithms";
        for(int n:{100000,500000,1000000,2000000,4000000}){
            string t(n,'a'); for(char&c:t) c='a'+g()%26;
            double t1=0,t2=0;
            for(int i=0;i<5;i++){ t1+=ms([&]{brute(t,p);}); t2+=ms([&]{boyerMoore(t,p);}); }
            printf("%d %.3f %.3f\n",n,t1/5,t2/5);
        }
        return 0;
    }
    string t,p;
    cout<<"Enter text: "<<flush; getline(cin,t);
    cout<<"Enter pattern: "<<flush; getline(cin,p);
    cmpCount=0; auto a=boyerMoore(t,p); long long c1=cmpCount;
    cmpCount=0; brute(t,p); long long c2=cmpCount;
    if(a.empty()) cout<<"Pattern not found\n";
    else { cout<<"Pattern found at index: "; for(int x:a) cout<<x<<" "; cout<<"\n"; }
    cout<<"Comparisons: Boyer-Moore = "<<c1<<", Brute force = "<<c2<<"\n";
}
