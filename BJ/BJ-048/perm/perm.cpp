#include <bits/stdc++.h>
#include "perm.h"
#define rep(i,a,b,c)    for(int i=(a);i<=(b);i+=(c))
#define per(i,a,b,c)    for(int i=(a);i>=(b);i-=(c))
#define i32 signed
#define pb push_back
#define vint vector<int>
#define pii pair<int,int>
#define vpii vector<pii>
using namespace std;
bool Mbe;

const int mod=998244353;
const int maxn=3.2e4;
const int inf=(sizeof(int)==4?0x3f3f3f3f:0x3f3f3f3f3f3f3f3f);

int fpow(int x,int y){
    int ret=1;
    for(;y;y>>=1,x=1ll*x*x%mod) if(y&1) ret=1ll*ret*x%mod;
    return ret;
}

void init(int ,int ){

}
map<pii,int> mp;
int ask(int x,int y){
    if(mp.count({x,y})) return mp[{x,y}];
    return  mp[{x,y}]=query(x,y);
}

int p[maxn];
// vint vec[maxn];
int ip[maxn];

vint perm(int n){
    mp.clear();
    rep(i,0,n-1,1)  p[i]=-1,ip[i]=-1;
    p[0]=ask(1,n-1);
    int lst=p[0];
    if(lst) rep(i,1,n-2,1){
        if(ask(i+1,n-1)!=lst){
           lst=p[i]=ask(i+1,n-1);
            if(!p[i])   break ;
        }
    }
    lst=p[n-1]=ask(0,n-2);
    if(lst) per(i,n-2,1,1){
        if(p[i]==0) break ;
        if(ask(0,i-1)!=lst){
            lst=p[i]=ask(0,i-1);
        }
    }
    // p[n-1]=ask(0,n-2);
    rep(i,0,n-1,1)  if(p[i]!=-1)    ip[p[i]]=i;
    int l=ip[0],r=ip[0];queue<int> vec;
    rep(i,1,n-1,1){
        if(ip[i]==-1){
           p[vec.front()]=i;vec.pop();
        }else{
            int c=ip[i];
            if(c<l){
                rep(j,c+1,l-1,1)    vec.push(j);l=c;
            }else{
                rep(j,r+1,c-1,1)    vec.push(j);r=c;
            }
        }
    }
    assert(vec.empty());
    // set<int> se;rep(i,0,n-1,1)  se.insert(i);
    // rep(i,0,n-1,1)  if(p[i]!=-1)    se.erase(i);
    // rep(i,0,n-1,1)  cerr<<p[i]<<" \n"[i==n-1];
    vint ret(p,p+n);return ret;
}

/*
bool Med;
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);cerr<<"Used:"<<fixed<<setprecision(2)<<" "<<(&Mbe-&Med)/1048576.0<<endl;
    return 0;
}
*/