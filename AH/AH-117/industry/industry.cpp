#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,c,m,fa[100005],d[100005],up[100005][25],po[25];
vector<int>ve[100005];
struct Que{
    int s,t,ox,oy,r;
}q[100005];
void dfs(int now,int f){
    d[now] = d[f]+1;
    fa[now] = f;
    up[now][0] = f;
    for(int i = 1;up[now][i-1];i++){
        up[now][i] = up[up[now][i-1]][i-1];
    }
    int l;
    l = ve[now].size();
    for(int i = 0;i<l;i++){
        int to;
        to = ve[now][i];
        if(to == f){
            continue;
        }
        dfs(to,now);
    }
}
int LCA(int u,int v){
    if(d[u]<d[v]){
        swap(u,v);
    }
    int st;
    for(st = 0;po[st]<=d[u]-d[v];st++);
    for(int i = st-1;d[u]!=d[v];i--){
        if(d[u]-po[i]>=d[v]){
            u = up[u][i];
        }
    }
    for(int i = 20;i>=0;i--){
        if(up[u][i]!=up[v][i]){
            u = up[u][i];
            v = up[v][i];
        }
    }
    return fa[u];
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    po[0] = 1;
    for(int i = 1;i<=20;i++){
        po[i] = po[i-1]*2;
    }
    cin>>c>>n;
    for(int i = 1;i<n;i++){
        int u,v;
        cin>>u>>v;
        ve[u].push_back(v);
        ve[v].push_back(u);
    }
    cin>>m;
    for(int i = 1;i<=m;i++){
        cin>>q[i].s>>q[i].t>>q[i].ox>>q[i].oy>>q[i].r;
    }
    fa[1] = 0;
    dfs(1,0);
    if(c == 2){
        for(int i = 1;i<=m;i++){
            if(!q[i].ox && !q[i].oy){
                cout<<(q[i].s == q[i].t?1:0)<<"\n";
            }else if(q[i].ox^q[i].oy){
                cout<<"1\n";
            }else{
                int lca;
                lca = LCA(q[i].s,q[i].t);
                cout<<d[q[i].s]-d[lca]+d[q[i].t]-d[lca]+1<<"\n";
            }
        }
    }else if(c == 1){
        int rt;
        for(int i = 1;i<=n;i++){
            if(ve[i].size() == n-1){
                rt = i;
                break;
            }
        }
        for(int i = 1;i<=m;i++){
            int h1[4],h2[4],ans;
            ans = 0;
            if(q[i].ox){
                h1[0] = 2;
                h1[1] = q[i].s;
                h1[2] = q[i].t;
                if(q[i].s!=rt && q[i].t!=rt){
                    h1[++h1[0]] = rt;
                }
            }else{
                h1[0] = 1;
                h1[1] = q[i].s;
            }
            if(q[i].oy){
                h2[0] = 2;
                h2[1] = q[i].s;
                h2[2] = q[i].t;
                if(q[i].s!=rt && q[i].t!=rt){
                    h2[++h2[0]] = rt;
                }
            }else{
                h2[0] = 1;
                h2[1] = q[i].t;
            }
            for(int j = 1;j<=h1[0];j++){
                for(int k = 1;k<=h2[0];k++){
                    if(h1[j] == rt && h2[k] == rt || h1[j] == h2[k]){
                        ans = ans+(1<=q[i].r);
                    }else if(h1[j] == rt || h2[k] == rt){
                        ans = ans+(2<=q[i].r);
                    }else{
                        ans = ans+(3<=q[i].r);
                    }
                }
            }
            cout<<ans<<"\n";
        }
    }
    return 0;
}
