#include<bits/stdc++.h>
#include"perm.h"
#define For(i,s,t) for(int i=(s);i<=(t);++i)
#define Down(i,s,t) for(int i=(s);i>=(t);--i)
#define inf 0x3f3f3f3f
#define Inf (1ll<<60)
#define ls (i<<1)
#define rs (i<<1|1)
#define lowbit(x) ((x)&(-(x)))
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
inline int max(int x,int y){return x>y ? x : y;}
inline int min(int x,int y){return x<y ? x : y;}
inline ll max(ll x,ll y){return x>y ? x : y;}
inline ll min(ll x,ll y){return x<y ? x : y;}
const int N=3e4+500;
void init(int c, int t) {
    return;
}
int p[N],nw;
bool vis[N];
vector<int> Ans;
int nxt(){
    while(vis[nw]) --nw;
    vis[nw]=1;
    return nw;
}
vector<int> perm(int n) {
    For(i,0,n-1) p[i]=vis[i]=0;
    int L=0,R=n-1;
    nw=n-1;
    p[0]=query(1,n-1),vis[p[0]]=1;
    p[n-1]=query(0,n-2),vis[p[n-1]]=1;
    int lst=max(p[0],p[n-1]),res,lmn=p[0],rmn=p[n-1];
    while(R-L>=2){
        lst=max(p[L],p[R]);
        if(p[L]<p[R]){
            // cerr<<"R ";
            --R;
            res=query(L,R-1);
            if(res==rmn) 
                p[R]=nxt();
            else
                p[R]=res,vis[res]=1,rmn=res;
        }
        else{
            // cerr<<"L ";
            ++L;
            res=query(L+1,R);
            if(res==lmn) 
                p[L]=nxt();
            else
                p[L]=res,vis[res]=1,lmn=res;
        }
        // if(R-L>=90)
            // cerr<<lst<<' '<<res<<'\n';
    }
    Ans.clear();
    For(i,0,n-1) Ans.push_back(p[i]);
    // For(i,0,n-1) cerr<<p[i]<<' ';
    // cerr<<'\n';
    return Ans;
}
