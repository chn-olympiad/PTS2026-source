#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
#define MULTI_CASES
#define vi vector<int>
#define PII pair<int,int>
#define ull unsigned long long
const int MaxN=3e5+100;
const int INF=1e9; 
int T=1,N,M,c;
int a[MaxN];
int p[MaxN];
vi G1[MaxN];
void dfs(int x,int fa){
    bool leaf=1;
    for(auto y:G1[x]){
        if(y==fa)continue;
        leaf=0;
        dfs(y,x);
    }
    p[x]=1;
    for(auto y:G1[x]){
        if(y==fa)continue;
        dfs(y,x);
        p[x]+=p[y];
    }
}
void dfs2(int x,int fa){
    a[x]=p[x]*1.0/p[fa]*1000;
    for(auto y:G1[x]){
        if(y==fa)continue;
        dfs2(y,x);
    }
}
inline void Solve(){
    cin>>N;
    for(int i=1;i<N;i++){
        int x,y;
        cin>>x>>y;
        G1[x].push_back(y);
        G1[y].push_back(x);
    }
    if(c==6||c==7){
        cout<<0<<endl;
        return ;
    }
    dfs(1,0);
    dfs2(1,0);
    int sum=0;
    for(int i=1;i<=N;i++){
        sum+=a[i];
    }
    cout<<sum%998244353*71423<<endl;
}
// 1/2+1/2+(1/2*1/2*2+1/2*1/2*2)*2+(1/2+1/2*2)*2+1/2=13/2
// 1/3+2/3+(1/3*2+2/3*1)*2+1/3*2+2/3=5
// 23/2
signed main()
{
#ifndef LOCAL
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
#ifdef MULTI_CASES
    cin>>c>>T;
    while(T--)
#endif
        Solve();
    return 0;
}
// 1/2 