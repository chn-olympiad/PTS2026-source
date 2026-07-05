#include<bits/stdc++.h>
using namespace std;
int C,n,q;
int s,t,ox,oy,r;
int in[100005];
vector<int> g[100005];
void solve1(){
    int root;
    for(int i=1;i<=n;i++){
        if(in[i]==n-1){
            root=i;
            break;
        }
    }
    while(q--){
        cin>>s>>t>>ox>>oy>>r;
        int cnt=0;
        if(s==t)ox=oy=0;
        vector<int> qx,qy;
        qx.push_back(s);
        qy.push_back(t);
        if(ox){
            qx.push_back(t);
            if(s!=root&&t!=root){
                qx.push_back(root);
            }
        }
        if(oy){
            qy.push_back(s);
            if(s!=root&&t!=root){
                qy.push_back(root);
            }
        }
        for(int i=0;i<qx.size();i++){
            for(int j=0;j<qy.size();j++){
                int tmp,rt=qx[i],rf=qy[j];
                if(rt==rf)tmp=1;
                else if(rt!=root&&rf!=root)tmp=3;
                else tmp=2;
                if(tmp<=r)cnt++;
            }
        }
        cout<<cnt<<endl;
    }
}
vector<int> qr[100005];
unordered_map<int,int> lca[100005];
int h[100005],f[100005],fu[100005];
bool vis[100005];
int root(int u){
    if(u==f[u])return u;
    return f[u]=root(f[u]);
}
void unit(int u,int v){
    int x=root(u),y=root(v);
    if(x!=y)f[x]=y;
}
void dfs(int u,int fa){
    fu[u]=fa;
    for(int i=0;i<g[u].size();i++){
        if(g[u][i]==fa)continue;
        h[g[u][i]]=h[u]+1;
        dfs(g[u][i],u);
    }
}
void tarjan(int u,int fa){
    vis[u]=1;
    for(int i=0;i<g[u].size();i++){
        if(g[u][i]==fa)continue;
        tarjan(g[u][i],u);
        unit(g[u][i],u);
    }
    for(int i=0;i<qr[u].size();i++){
        if(vis[qr[u][i]]){
            lca[u][qr[u][i]]=root(qr[u][i]);
        }
    }
}
void solve2(){
    int s[100005],t[100005],ox[100005],oy[100005],r[100005];
    for(int i=1;i<=n;i++)qr[i].clear(),f[i]=i;
    h[1]=1;
    dfs(1,0);
    for(int i=1;i<=q;i++){
        cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
        qr[s[i]].push_back(t[i]);
        qr[t[i]].push_back(s[i]);
    }
    tarjan(1,0);
    for(int i=1;i<=q;i++){
        if(s[i]==t[i])ox[i]=0,oy[i]=1;
        if(!lca[s[i]][t[i]])swap(s[i],t[i]);
        if(ox[i]+oy[i]==0)cout<<0<<endl;
        if(ox[i]+oy[i]==1)cout<<1<<endl;
        if(ox[i]+oy[i]==2)cout<<h[s[i]]+h[t[i]]-2*h[lca[s[i]][t[i]]]+1<<endl;
    }
}
void solve3(){
    int hd[100005],fd[100005];
    h[1]=1;
    dfs(1,0);
    memcpy(hd,h,sizeof(h));
    memcpy(fd,fu,sizeof(fu));
    int d=0,d1=0;
    for(int i=1;i<=n;i++){
        if(h[i]>h[d])d=i;
    }
    h[d]=1;
    dfs(d,0);
    for(int i=1;i<=n;i++){
        if(h[i]>h[d1])d1=i;
    }
    while(q--){
        cin>>s>>t>>ox>>oy>>r;
        if(hd[s]>h[s]){
            cout<<(t==fd[s])<<endl;
        }else if(hd[s]<h[s]){
            cout<<(t==f[s])<<endl;
        }else{
            if(g[d].size()>=g[d1].size())cout<<(t==fd[s])<<endl;
            else cout<<(t==f[s])<<endl;
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C>>n;
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
        in[u]++,in[v]++;
    }
    cin>>q;
    if(C==1){
        solve1();
    }
    if(C==2){
        solve2();
    }
    if(C>=3&&C<=4)solve3();
    return 0;
}
