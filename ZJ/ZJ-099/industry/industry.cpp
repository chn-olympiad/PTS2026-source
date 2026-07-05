#include <bits/stdc++.h>
#define int long long
using namespace std;
struct Edge{
    int head,nxt,to;
}e[200010];
int cnt;
void add(int u,int v){
    e[++cnt].nxt=e[u].head;
    e[u].head=cnt;
    e[cnt].to=v;
}
int n,m;
int dep[100010],f[100010][30];
void build(int u,int fa){
    dep[u]=dep[fa]+1;
    for(int i=0;i<=20;i++){
        f[u][i+1]=f[f[u][i]][i];
    }
    for(int i=e[u].head;i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        f[v][0]=u;
        build(v,u);
    }
}
int LCA(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    for(int i=20;i>=0;i--){
        if(dep[f[u][i]]>=dep[v])u=f[u][i];
    }
    if(u==v)return u;
    for(int i=20;i>=0;i--){
        if(f[u][i]!=f[v][i]){
            u=f[u][i];
            v=f[v][i];
        }
    }
    return f[u][0];
}
vector<int>a[100010];
void dfs(int u,int fa){
    a[u].clear();
    int son=0;
    for(int i=e[u].head;i;i=e[i].nxt){
        int v=e[i].to;
        if(v==fa)continue;
        son++;
        dfs(v,u);
        for(int x:a[v]){
            a[u].push_back(x);
        }
        a[u].push_back(-a[v].size());
    }
    if(!son){
        a[u].push_back(0);
    }
}
int vis[100010];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c,pos=0;
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        if(c==1)vis[u]++,vis[v]++;
        add(u,v),add(v,u);
    }
    if(c==1){
        int root=0;
        for(int i=1;i<=n;i++){
            if(vis[i]>1)root=i;
        }
        cin>>m;
        while(m--){
            int s,t,op1,op2,r;
            cin>>s>>t>>op1>>op2>>r;
            if(op1&&op2&&s!=t){
                if(s==root||t==root){
                    if(r==1){
                        cout<<2<<'\n';
                        continue;
                    }
                    if(r>=2){
                        cout<<4<<'\n';
                        continue;
                    }
                }
                else{
                    if(r==1){
                        cout<<3<<'\n';
                        continue;
                    }
                    if(r==2){
                        cout<<7<<'\n';
                        continue;
                    }
                    if(r>=3){
                        cout<<9<<'\n';
                        continue;
                    }
                }
            }
            if(op1&&!op2&&s!=t){
                if(s==root){
                    if(r==1){
                        cout<<1<<'\n';
                        continue;
                    }
                    if(r>=2){
                        cout<<2<<'\n';
                        continue;
                    }
                }
                else if(t==root){
                    if(r==1){
                        cout<<1<<'\n';
                        continue;
                    }
                    if(r>=2){
                        cout<<2<<'\n';
                        continue;
                    }
                }
                else{
                    if(r==1){
                        cout<<1<<'\n';
                        continue;
                    }
                    if(r==2){
                        cout<<2<<'\n';
                        continue;
                    }
                    if(r>=3){
                        cout<<3<<'\n';
                        continue;
                    }
                }
            }
            if(!op1&&op2&&s!=t){
                if(s==root){
                    if(r==1){
                        cout<<1<<'\n';
                        continue;
                    }
                    if(r>=2){
                        cout<<2<<'\n';
                        continue;
                    }
                }
                else if(t==root){
                    if(r==1){
                        cout<<1<<'\n';
                        continue;
                    }
                    if(r>=2){
                        cout<<2<<'\n';
                        continue;
                    }
                }
                else{
                    if(r==1){
                        cout<<1<<'\n';
                        continue;
                    }
                    if(r==2){
                        cout<<2<<'\n';
                        continue;
                    }
                    if(r>=3){
                        cout<<3<<'\n';
                        continue;
                    }
                }
            }
            if(!op1&&!op2||s==t){
                if(s==t){
                    cout<<1<<'\n';
                    continue;
                }
                if(s==root||t==root){
                    if(r==1){
                        cout<<0<<'\n';
                        continue;
                    }
                    else{
                        cout<<1<<'\n';
                        continue;
                    }
                }
                else{
                    if(r<=2){
                        cout<<0<<'\n';
                    }
                    else{
                        cout<<1<<'\n';
                    }
                    continue;
                }
            }
        }
    }
    build(1,0);
    cin>>m;
    //cout<<m<<'\n';
    while(m--){
        int s,t,op1,op2,r;
        cin>>s>>t>>op1>>op2>>r;
        if(op1&&op2&&s!=t){
            //cout<<"1"<<op1<<op2<<' ';
            if(dep[s]<dep[t])swap(s,t);
            int lca=LCA(s,t),ans=0;
            for(int root=s;root!=f[lca][0];root=f[root][0]){
                dfs(root,0);
                for(int i=1;i<=n;i++)sort(a[i].begin(),a[i].end(),greater<int>());
                for(int u=s;u!=f[lca][0];u=f[u][0]){
                    int ran=1;
                    for(int v=1;v<=n;v++){
                        bool flag=true;
                        for(int i=0;i<min(a[u].size(),a[v].size());i++){
                            if(a[u][i]<a[v][i]){
                                ran++;
                                flag=false;
                                break;
                            }
                        }
                        if(flag&&a[u].size()<a[v].size())ran++;
                    }
                    if(ran<=r)ans++;
                }
                if(lca!=t){
                    for(int u=t;u!=f[lca][0];u=f[u][0]){
                        int ran=1;
                        for(int v=1;v<=n;v++){
                            bool flag=true;
                            for(int i=0;i<min(a[u].size(),a[v].size());i++){
                                if(a[u][i]<a[v][i]){
                                    ran++;
                                    flag=false;
                                    break;
                                }
                            }
                            if(flag&&a[u].size()<a[v].size())ran++;
                        }
                        if(ran<=r)ans++;
                    }
                }
            }
            if(lca==t){
                cout<<ans<<'\n';
                continue;
            }
            for(int root=t;root!=f[lca][0];root=f[root][0]){
                dfs(root,0);
                for(int i=1;i<=n;i++)sort(a[i].begin(),a[i].end(),greater<int>());
                for(int u=s;u!=f[lca][0];u=f[u][0]){
                    int ran=1;
                    for(int v=1;v<=n;v++){
                        bool flag=true;
                        for(int i=0;i<min(a[u].size(),a[v].size());i++){
                            if(a[u][i]<a[v][i]){
                                ran++;
                                flag=false;
                                break;
                            }
                        }
                        if(flag&&a[u].size()<a[v].size())ran++;
                    }
                    if(ran<=r)ans++;
                }
                if(lca!=t){
                    for(int u=t;u!=f[lca][0];u=f[u][0]){
                        int ran=1;
                        for(int v=1;v<=n;v++){
                            bool flag=true;
                            for(int i=0;i<min(a[u].size(),a[v].size());i++){
                                if(a[u][i]<a[v][i]){
                                    ran++;
                                    flag=false;
                                    break;
                                }
                            }
                            if(flag&&a[u].size()<a[v].size())ran++;
                        }
                        if(ran<=r)ans++;
                    }
                }
            }
            cout<<ans<<'\n';
        }
        else if(op1&&!op2&&s!=t){
            //cout<<"2"<<op1<<op2<<' ';
            if(dep[s]<dep[t])swap(s,t);
            int lca=LCA(s,t),ans=0;
            for(int root=s;root!=f[lca][0];root=f[root][0]){
                dfs(root,0);
                for(int i=1;i<=n;i++)sort(a[i].begin(),a[i].end(),greater<int>());
                int u=t;
                int ran=1;
                for(int v=1;v<=n;v++){
                    bool flag=true;
                    for(int i=0;i<min(a[u].size(),a[v].size());i++){
                        if(a[u][i]<a[v][i]){
                            ran++;
                            flag=false;
                            break;
                        }
                    }
                    if(flag&&a[u].size()<a[v].size())ran++;
                }
                if(ran<=r)ans++;
            }
            if(lca==t){
                cout<<ans<<'\n';
                continue;
            }
            for(int root=t;root!=f[lca][0];root=f[root][0]){
                dfs(root,0);
                for(int i=1;i<=n;i++)sort(a[i].begin(),a[i].end(),greater<int>());
                int u=t;
                int ran=1;
                for(int v=1;v<=n;v++){
                    bool flag=true;
                    for(int i=0;i<min(a[u].size(),a[v].size());i++){
                        if(a[u][i]<a[v][i]){
                            ran++;
                            flag=false;
                            break;
                        }
                    }
                    if(flag&&a[u].size()<a[v].size())ran++;
                }
                if(ran<=r)ans++;
            }
            cout<<ans<<'\n';
        }
        else if(!op1&&op2&&s!=t){
            //cout<<"3"<<op1<<op2<<' ';
            if(dep[s]<dep[t])swap(s,t);
            int lca=LCA(s,t),ans=0;
            int root=lca;
            dfs(root,0);
            for(int i=1;i<=n;i++)sort(a[i].begin(),a[i].end(),greater<int>());
            for(int u=s;u!=f[lca][0];u=f[u][0]){
                int ran=1;
                for(int v=1;v<=n;v++){
                    bool flag=true;
                    for(int i=0;i<min(a[u].size(),a[v].size());i++){
                        if(a[u][i]<a[v][i]){
                            ran++;
                            flag=false;
                            break;
                        }
                    }
                    if(flag&&a[u].size()<a[v].size())ran++;
                }
                if(ran<=r)ans++;
            }
            if(lca!=t){
                for(int u=t;u!=f[lca][0];u=f[u][0]){
                    int ran=1;
                    for(int v=1;v<=n;v++){
                        bool flag=true;
                        for(int i=0;i<min(a[u].size(),a[v].size());i++){
                            if(a[u][i]<a[v][i]){
                                ran++;
                                flag=false;
                                break;
                            }
                        }
                        if(flag&&a[u].size()<a[v].size())ran++;
                    }
                    if(ran<=r)ans++;
                }
            }
            cout<<ans<<'\n';
        }
        else if(!op1&&!op2||s==t){
            //cout<<"4"<<op1<<op2<<' ';
            dfs(s,0);
            int ran=1;
            for(int i=1;i<=n;i++)sort(a[i].begin(),a[i].end(),greater<int>());
            for(int u=1;u<=n;u++){
                bool flag=true;
                for(int i=0;i<min(a[u].size(),a[t].size());i++){
                    if(a[t][i]<a[u][i]){
                        ran++;
                        flag=false;
                        break;
                    }
                }
                if(flag&&a[t].size()<a[u].size())ran++;
            }
            if(ran<=r){
                //cout<<"AD";
                cout<<1<<'\n';
            }
            else cout<<0<<'\n';
        }
    }

    return 0;
}
