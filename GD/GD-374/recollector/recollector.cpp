#include<bits/stdc++.h>
#define LL long long
#define rep(i,X,Y) for(int i=(X);i<=(Y);i++)
#define per(i,X,Y) for(int i=(X);i>=(Y);i--)
using namespace std;
const int N=5010;
const LL P=998244353;
int n; vector<int> g[N];
LL f[N][N];
LL ksm(LL a,LL b) {
    LL res=1;
    while(b) {
        if(b&1) res=(res*a)%P;
        a=(a*a)%P; b>>=1;
    }
    return res;
}
LL inv(LL x) {
    return ksm(x,P-2);
}
void dfs(int u,int fa) {
    for(auto v:g[u]) {
        if(v!=fa) {
            dfs(v,u);
        }
    }
}
void solve() {
    cin>>n; 
    rep(i,1,n) {
        g[i].clear();
        rep(j,0,n) f[i][j]=0;
    }
    rep(i,1,n-1) {
        int u,v; cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    LL tot=0;
    // rep(i,1,n) tot=(tot+ans[i])%P;
    // cout<<"    "<<l[1]<<"  "<<59*inv(18)%P<<'\n';
    // cout<<"    "<<p[2]<<"  "<<5*inv(9)%P<<'\n';
    // cout<<"    "<<ans[2]<<"  "<<4*inv(9)%P<<'\n';
    // cout<<"  "<<ans[5]<<"  "<<17*inv(18)%P<<'\n';
    cout<<(tot%P+P)%P<<'\n';
}
namespace sub1 {
    void Main() {
        cin>>n;
        rep(i,1,n-1) {
            int u,v; cin>>u>>v;
        }
        cout<<0<<"\n";
    }
}
int main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T; cin>>c>>T;
    while(T--) {
        if(c>=6&&c<=7) sub1::Main();
        else solve();
    }
    return 0;
}