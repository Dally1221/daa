// Strassen's matrix multiplication vs conventional multiplication
#include <bits/stdc++.h>
using namespace std;
typedef vector<vector<long long>> M;
int CUT = 1; // size at or below which the classical method is used

// Conventional O(n^3) multiplication
M classic(const M&A,const M&B){
    int n=A.size(); M C(n,vector<long long>(n,0));
    for(int i=0;i<n;i++) for(int k=0;k<n;k++) for(int j=0;j<n;j++) C[i][j]+=A[i][k]*B[k][j];
    return C;
}
// Returns A + s*B  (s = +1 or -1)
M add(const M&A,const M&B,int s){
    int n=A.size(); M C(n,vector<long long>(n));
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) C[i][j]=A[i][j]+s*B[i][j];
    return C;
}
// Copy the quadrant starting at (r,c)
M part(const M&A,int r,int c){
    int h=A.size()/2; M P(h,vector<long long>(h));
    for(int i=0;i<h;i++) for(int j=0;j<h;j++) P[i][j]=A[r+i][c+j];
    return P;
}
// Strassen: 7 recursive products instead of 8 (size must be a power of 2)
M strassen(const M&A,const M&B){
    int n=A.size();
    if(n<=CUT) return classic(A,B);
    int h=n/2;
    M a=part(A,0,0),b=part(A,0,h),c=part(A,h,0),d=part(A,h,h);
    M e=part(B,0,0),f=part(B,0,h),g=part(B,h,0),k=part(B,h,h);
    M p1=strassen(add(a,d,1),add(e,k,1));
    M p2=strassen(add(c,d,1),e);
    M p3=strassen(a,add(f,k,-1));
    M p4=strassen(d,add(g,e,-1));
    M p5=strassen(add(a,b,1),k);
    M p6=strassen(add(c,a,-1),add(e,f,1));
    M p7=strassen(add(b,d,-1),add(g,k,1));
    M c11=add(add(p1,p4,1),add(p7,p5,-1),1), c12=add(p3,p5,1);
    M c21=add(p2,p4,1), c22=add(add(p1,p2,-1),add(p3,p6,1),1);
    M C(n,vector<long long>(n));
    for(int i=0;i<h;i++) for(int j=0;j<h;j++){
        C[i][j]=c11[i][j]; C[i][j+h]=c12[i][j];
        C[i+h][j]=c21[i][j]; C[i+h][j+h]=c22[i][j];
    }
    return C;
}
double ms(function<void()> f){
    auto s=chrono::steady_clock::now(); f();
    return chrono::duration<double,milli>(chrono::steady_clock::now()-s).count();
}
int main(int argc,char**argv){
    if(argc>1){ // benchmark mode
        CUT=64;
        for(int n:{64,128,256,512,1024}){
            M A(n,vector<long long>(n)),B=A;
            for(auto*X:{&A,&B}) for(auto&r:*X) for(auto&v:r) v=rand()%10;
            M x,y; double t1=0,t2=0; int R=n<=256?5:2;
            for(int i=0;i<R;i++){ t1+=ms([&]{x=classic(A,B);}); t2+=ms([&]{y=strassen(A,B);}); }
            assert(x==y);
            printf("%d %.3f %.3f\n",n,t1/R,t2/R);
        }
        return 0;
    }
    int n; cout<<"Enter order n: "<<flush; cin>>n;
    int m=1; while(m<n) m*=2;               // pad to next power of 2
    M A(m,vector<long long>(m,0)),B=A;
    cout<<"Enter matrix A row by row:\n";
    for(int i=0;i<n;i++){ cout<<" row "<<i+1<<": "<<flush; for(int j=0;j<n;j++) cin>>A[i][j]; }
    cout<<"Enter matrix B row by row:\n";
    for(int i=0;i<n;i++){ cout<<" row "<<i+1<<": "<<flush; for(int j=0;j<n;j++) cin>>B[i][j]; }
    M C=strassen(A,B), D=classic(A,B);
    cout<<"Product (Strassen):\n";
    for(int i=0;i<n;i++){ for(int j=0;j<n;j++) cout<<C[i][j]<<" "; cout<<"\n"; }
    cout<<"Matches classical method: "<<(C==D?"YES":"NO")<<"\n";
}
