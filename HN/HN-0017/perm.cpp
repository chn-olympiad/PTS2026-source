#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
// #define int long long
#define ll long long
#define pii pair<int,int>
#define popc __builtin_popcount
#define lowbit(x) (x&-x)
#define All(v) v.begin(),v.end()
#ifdef int
const int inf=1e18;
#else 
const int inf=1e9;
#endif
const int N=3e4+5;
inline int read(){
    int x(0),t(0);
    static char ch=getchar();
    while(!isdigit(ch)) t|=ch=='-',ch=getchar();
    while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
    return t?-x:x;
}
int c;
void init(int C, int T){c=C;}
vector<int> res;
map<int,int> mp[N];
inline int ask(int l,int r){
    if(mp[l].count(r)) return mp[l][r];
    return mp[l][r]=query(l,r);
}
set<int> s;
std::vector<int> perm(int n){
    s.clear();
    for(int i=0;i<n;i++) s.emplace(i);
    for(int i=0;i<n;i++) map<int,int>().swap(mp[i]);
    res=vector<int>(n,0);
    auto findl=[&](const int lim,const int L,const int R){
        int l=R+1,r=n-1;
        while(l<r){
            int mid=l+r>>1;
            if(ask(L,mid)^lim) r=mid;
            else l=mid+1;
        }
        return r;
    };
    auto findr=[&](const int lim,const int L,const int R){
        int l=0,r=L-1;
        while(l<r){
            int mid=l+r+1>>1;
            if(ask(mid,R)^lim) l=mid;
            else r=mid-1;
        }
        return r;
    };
    int l=findl(0,0,-1),r=l,now=1;
    res[l]=0;
    s.erase(l);
    while(now<n){
        const int lim=ask(l,r);
        if(l&&ask(0,r)!=lim){
            int p=findr(lim,l,r);
            l=p;
            res[p]=now++;
            s.erase(p);
        }
        else{
            int p=findl(lim,l,r);
            r=p;
            res[p]=now++;
            s.erase(p);
        }
        for(auto it=s.lower_bound(l);now!=ask(l,r);it=s.erase(it)) res[*it]=now++;
    }
    return res;
}