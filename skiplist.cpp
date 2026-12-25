// Skip list (insert, delete, search) compared with std::set (red-black tree)
#include <bits/stdc++.h>
using namespace std;
const int MAXL=16;
struct Node{ int key; vector<Node*>next; Node(int k,int l):key(k),next(l+1,nullptr){} };

struct SkipList{
    Node*head; int level=0; mt19937 rng{7};
    SkipList(){ head=new Node(INT_MIN,MAXL); }
    // coin toss: each extra level with probability 1/2
    int randomLevel(){ int l=0; while((rng()&1) && l<MAXL) l++; return l; }
    // Find the last node before key on every level
    Node* locate(int key,vector<Node*>&up){
        Node*x=head;
        for(int i=level;i>=0;i--){
            while(x->next[i] && x->next[i]->key<key) x=x->next[i];
            up[i]=x;
        }
        return x->next[0];
    }
    bool search(int key){ vector<Node*>up(MAXL+1,head); Node*x=locate(key,up); return x&&x->key==key; }
    bool insert(int key){
        vector<Node*>up(MAXL+1,head); Node*x=locate(key,up);
        if(x&&x->key==key) return false;          // no duplicates
        int l=randomLevel(); level=max(level,l);
        Node*n=new Node(key,l);
        for(int i=0;i<=l;i++){ n->next[i]=up[i]->next[i]; up[i]->next[i]=n; }
        return true;
    }
    bool erase(int key){
        vector<Node*>up(MAXL+1,head); Node*x=locate(key,up);
        if(!x||x->key!=key) return false;
        for(int i=0;i<(int)x->next.size();i++) up[i]->next[i]=x->next[i];
        delete x;
        while(level>0 && !head->next[level]) level--;
        return true;
    }
    void print(){
        for(int i=level;i>=0;i--){
            cout<<" L"<<i<<": ";
            for(Node*x=head->next[i];x;x=x->next[i]) cout<<x->key<<" ";
            cout<<"\n";
        }
        if(!head->next[0]) cout<<" (list is empty)\n";
    }
};
double ms(function<void()> f){
    auto s=chrono::steady_clock::now(); f();
    return chrono::duration<double,milli>(chrono::steady_clock::now()-s).count();
}
int main(int argc,char**argv){
    if(argc>1){ // time for n inserts + n searches + n deletes
        for(int n:{10000,25000,50000,100000,200000}){
            vector<int>k(n); iota(k.begin(),k.end(),0); shuffle(k.begin(),k.end(),mt19937(1));
            double t1=ms([&]{ SkipList s; for(int x:k)s.insert(x); for(int x:k)assert(s.search(x)); for(int x:k)s.erase(x); });
            double t2=ms([&]{ set<int>s; for(int x:k)s.insert(x); for(int x:k)assert(s.count(x)); for(int x:k)s.erase(x); });
            printf("%d %.3f %.3f\n",n,t1,t2);
        }
        return 0;
    }
    SkipList s; int n,x;
    cout<<"How many keys to insert: "<<flush; cin>>n;
    if(n>0){ cout<<"Enter keys: "<<flush; for(int i=0;i<n;i++){ cin>>x; s.insert(x);} }
    cout<<"Skip list:\n"; s.print();
    cout<<"Key to search: "<<flush; cin>>x; cout<<(s.search(x)?"Found\n":"Not found\n");
    cout<<"Key to delete: "<<flush; cin>>x; cout<<(s.erase(x)?"Deleted\n":"Key not present\n");
    cout<<"Skip list after delete:\n"; s.print();
}
