#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);i++)
#define rf(i,a,b) for(int i=(a);i>=(b);i--)
#define pii pair<int,int>
#define LL long long
#define all(a) (a).begin(),(a).end()
#define FRE(f) freopen(f".in","r",stdin),freopen(f".out","w",stdout)
#ifdef DB
void db(auto&&x,auto&&...y){cout<<x<<",";if constexpr(sizeof...(y))db(y...);}
#define Z(x...) cout<<"#"<<__LINE__<<" "<<#x<<" = ";db(x);cout<<"\n";
#define ZZ(x,l,r) cout<<"#"<<__LINE__<<" "<<#x<<" = ";fr(IT,l,r)cout<<x[IT]<<" ";cout<<"\n";
#else
#define Z(...)
#define ZZ(...)
#define assert(...)
#endif
#define eb emplace_back
const int N=1e3+33;
#define popcnt __builtin_popcount
typedef vector<int> vint;
typedef double RL;
mt19937 gen(random_device{}());
int C,T;
int n,m,k,P,e[N][N];
void init(int c,int t){
    return;
}

int ans;
vector<vector<int>>op;
void apply(vint vc){
    sort(all(vc));
    op.eb(vc);
    fr(i,0,(int)vc.size()-1){
        fr(j,0,i-1){
            e[vc[i]][vc[j]]^=1;
        }
    }
}
void _rand(){
    vint vc;
    set<int>st;
    fr(_,1,k){
        int i=gen()%n+1;
        while(st.count(i))i=gen()%n+1;
        vc.eb(i);
        st.insert(i);
    }
    apply(vc);
}
void _undo(){
    apply(op.back());
    assert(op.size()>=2);
    op.pop_back();
    op.pop_back();
}
bool work(){
    fr(z,0,(1<<n)-1)if(popcnt(z)==k){
        int cnt=0;
        fr(i,1,n)if(z>>i-1&1){
            fr(j,1,i-1)if(z>>j-1&1){
                cnt+=e[i][j];
            }
        }
        int all=k*(k-1)/2;
        if((all-cnt)>cnt){
            vint vc={};
            fr(i,1,n)if(z>>i-1&1)vc.eb(i);
            apply(vc);
            return true;
        }
    }
    return false;
}
void prt(){
    
    // fr(i,1,n){
    //     fr(j,1,i-1){
    //         cout<<e[i][j]<<" ";
    //     }cout<<"\n";
    // }
}
int calc(){
    int an=0;
    fr(i,1,n){
        fr(j,1,i-1){
            an+=e[i][j];
        }
    }
    return an;
}
void so(){
    while(1){
        if(!work()){
            break;
        }
        prt();
    }

    
}
void starmap(int nn, int mm, int kk, int pp, std::vector<int> u,
    std::vector<int> v) {
    ::n=nn;
    ::m=mm;
    ::k=kk;
    ::P=pp;
    assert(u.size()==m && v.size()==m);
    ans=0;op.clear();
    fr(i,1,n){
        fr(j,1,n){
            e[i][j]=0;
        }
    }
    fr(i,0,m-1){
        Z(u[i],v[i]);
        e[u[i]][v[i]]=1;
        e[v[i]][u[i]]=1;
    }
    so();
    int an=calc();
    Z(an);
    report(an);
    for(vint vc:op){
        ZZ(vc,0,(int)vc.size()-1);
        assert(vc.size()==k);
        invert(vc);
    }
}