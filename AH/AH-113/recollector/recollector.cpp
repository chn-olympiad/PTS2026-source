#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;
#define gc getchar_unlocked
#define pc putchar_unlocked
#define int long long
#define rep(i,b,e) for(int i=(b);i<=(e);i++)
#define all(x) x.begin(),x.end()
#define repi(x) for(auto it:x)
inline int in(){
    int v=0;bool f=0;char c=gc();
    while(!isdigit(c))f|=(c=='-'),c=gc();
    while(isdigit(c))v=v*10+c-'0',c=gc();
    return f?-v:v;
}
inline void out(int x){
    if(x<0)pc('-'),x=-x;
    if(x<10)pc('0'+x);
    else out(x/10),pc(x%10+'0');
}
inline void vout(int x){out(x),pc('\n');}
inline void out(vector<int>&x){repi(x)out(it),pc(' ');}
inline void vout(vector<int>x){out(x),pc('\n');}
const int N=5e3+5;
const int M=998244353;
int tst;
struct node{
    int fa=0,pre=0;
    vector<int>to;
}G[N];
int n;
int P[N];
void dfs(int x){
    repi(G[x].to)
        if(it!=G[x].fa){
            G[it].fa=x;
            dfs(it);
        }
}
int mpow(int x,int a){
    int ans=1;
    while(a){
        if(a&1)(ans*=x)%=M;
        a>>=1;(x*=x)%=M;
    }
    return ans%M;
}
int inv(int x){
    return mpow(x,M-2);
}
int nd[N];
void solve(int x){
    repi(G[x].to)if(it!=G[x].fa)solve(it);
    rep(i,0,n)nd[i]=0;nd[0]=1;
    repi(G[x].to)if(it!=G[x].fa){

    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    tst=in();int T=in();
    while(T--){
        n=in();
        rep(i,0,n+1){
            G[i].fa=G[i].pre=0;
            G[i].to.clear();
            P[i]=0;
        }
        rep(i,1,n-1){
            int x=in(),y=in();
            G[x].to.push_back(y);
            G[y].to.push_back(x);
        }
        vout(0);
    }

    return 0;
}
