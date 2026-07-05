#include<bits/stdc++.h>
using namespace std;
int c,n,m,s,t,ox,oy,r,c2dep[100005],c2fa[100005][25];
vector<int> edge[100005];
void c2dfs(int i) {
    for(int j=0;j<edge[i].size();j++) {
        int nxt=edge[i][j];
        if(c2dep[nxt]) continue;
        c2dep[nxt]=c2dep[i]+1;
        c2fa[nxt][0]=i;
        for(int i=1;i<=20;i++) {
            c2fa[nxt][i]=c2fa[c2fa[nxt][i-1]][i-1];
            if(!c2fa[nxt][i]) break;
        }
        c2dfs(nxt);
    }
}
int c2lca(int u,int v) {
    if(c2dep[u]<c2dep[v]) swap(u,v);
    while(c2dep[u]>c2dep[v]) u=c2fa[u][(int)log2(c2dep[u]-c2dep[v])];
    int t=20;
    while(u!=v) {
        while(c2fa[u][t]==c2fa[v][t]&&t) t--;
        u=c2fa[u][t],v=c2fa[v][t];
    }
    return u;
}
int c2dis(int u,int v) {
    return c2dep[u]+c2dep[v]-c2dep[c2lca(u,v)]*2+1;
}
void work() {
    if(s==t) {
        cout<<"1\n";
        return;
    }
    if(c==1) {
        int spe=edge[1].size()==1?edge[1][0]:1;
        if(t==spe) swap(s,t);
        if(s==spe) {
            if(ox) {
                if(oy) {
                    if(r==1) cout<<2;
                    else cout<<4;
                }
                else {
                    if(r==1) cout<<1;
                    else cout<<2;
                }
            }
            else {
                if(oy) {
                    if(r==1) cout<<1;
                    else cout<<2;
                }
                else {
                    if(r==1) cout<<0;
                    else cout<<1;
                }
            }
        }
        else {
            if(ox) {
                if(oy) {
                    if(r==1) cout<<3;
                    else if(r==2) cout<<7;
                    else cout<<9;
                }
                else {
                    if(r==1) cout<<1;
                    else if(r==2) cout<<2;
                    else cout<<3;
                }
            }
            else {
                if(oy) {
                    if(r==1) cout<<1;
                    else if(r==2) cout<<2;
                    else cout<<3;
                }
                else {
                    if(r<=2) cout<<0;
                    else cout<<1;
                }
            }
        }
        cout<<'\n';
        return;
    }
    if(c==2) {
        if(ox&&oy) cout<<c2dis(s,t)<<'\n';
        else if(ox||oy) cout<<"1\n";
        else cout<<"0\n";
        return;
    }
    cout<<"0\n";
}
int main() {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    for(int i=1,u,v;i<n;i++) {
        cin>>u>>v;
        edge[u].push_back(v);
        edge[v].push_back(u);
    }
    if(c==2) {
        c2dep[1]=1;
        c2dfs(1);
    }
    cin>>m;
    while(m--) {
        cin>>s>>t>>ox>>oy>>r;
        work();
    }
    return 0;
}