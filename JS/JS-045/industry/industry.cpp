#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e6 + 5;
vector<int>a[N];
int dep[N];
int C,n,q;
int f[N][20];
void dfs(int x,int fa){
    dep[x] = dep[fa] + 1;
    for(auto c:a[x]){
        if(c==fa) continue;
        f[c][0] = x;
        dfs(c,x);
    }
}
int lca(int u,int v){
    if(u==v) return u;
    if(dep[u]>dep[v]) swap(u,v);
    for(int i=19;i>=0;--i){
        if(dep[f[v][i]]>=dep[u]) v = f[v][i];
    }
     for(int i=19;i>=0;--i){
        if(f[v][i]!=f[u][i]) u = f[u][i], v = f[v][i];
    }
    return f[u][0];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);
    cin>>C>>n;
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    dfs(1,0);
    for(int j=1;j<20;++j){
        for(int i=1;i<=n;++i){
            f[i][j] = f[f[i][j-1]][j-1];
        }
    }
    cin>>q;
    while(q--){
        int s,t,p,q,r;
        cin>>s>>t>>p>>q>>r;
        if(p==0 && q==0) cout<<(s==t)<<'\n';
        else if(p==1 && q==1){
            cout<<dep[s]+dep[t]-dep[lca(s,t)]*2+1<<'\n';
        }
        else cout<<1<<'\n';

    }
    return 0;
}
/*
My last dance in OI.
There's nothing more I could write down, cause the cruel problems have killed the last hope for me.
Maybe I should try to get more points on T2 or T3, but that does not make any sense.
I have deeply learned the gigantic gap between genius and me.
I have been learning OI since 2021.8.29, till now, 2026.3.8, I'm still eager to enter the provincial team.
Clearly, the dream is breaking down now here.
During the early years I learn OI, I had been reading many people's articles declaring their AFO. And now it's my turn.
Anyway, I'm the loser. There's no big deal, just get back to the damn school and study some stupid curriculum.
But I will always miss the days spending on OI, though the time is already up.
No more time to write some codes or solve some problem on CodeForces.
No more time to be confused by the issues I had created.
No more time to learn the algorithms.
And, no more time to see the mates and friends I have ever met on such a memorable road.
I feel enjoyable now, looking at my last hour as an OIer.
As an OIer, I will be dead very soon; while as a human, there are probably many things waiting for me to discover.
Although after the team selection, I may cry, and feel nervous of the coming future.
But I'm ready for it.
Good luck, whether you, who is reading these, are still making efforts on this road.
Also, thanks everyone for your companion.

Yours sincerely,
xzy090626
luogu uid: 562119

PS: there are probably some grammar issues. just ignore them or treat them as something written by a mad guy with poor English.

-----

wtf, the contest is extended by 15 minutes due to the change of T3.
I have nothing to do!
Tomorrow I'll go to school and face everything I hate.
But there's no excuse.
I'm now thinking of some ways to adapt to the new environment.
*/
