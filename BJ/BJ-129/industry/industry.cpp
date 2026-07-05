#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int c,n,A,m,s,t,o1,o2,r;
vector<int>g[N];
int f(int rt){
    if(rt==A){
        if(o2){
            if(s==t&&s==A)return 1;
            else if(s==t&&s!=A)return r>=2;
            else if(s!=t&&s!=A&&t!=A){
                if(r>=2)return 3;
                return 1;
            } 
            else {
                if(r>=2)return 2;
                return 1;
            }
        }
        else if(t==A)return 1;
        else return r>=2;
    }
    else {
        if(o2&&t==s){
            if(s==rt)return 1;
            return r>=3;
        }
        else if(o2&&t==A){
            if(s==rt)return min(r,2);
            return min(r,3)-1;
        }
        else if(o2&&s==A){
            if(t==rt)return min(r,2);
            return min(r,3)-1;
        }
        else if(o2){
            if(s==rt||t==rt)return min(r,3);
            if(r>=3)return 3;
            if(r>=2)return 1;
            return 0;
        }
        else if(!o2&&t==rt)return r>=1;
        else if(!o2&&t==A)return r>=2;
        else return r>=3;
    }
}
void solveA(){
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>o1>>o2>>r;
        if(o1==0||s==t){
            cout<<f(s)<<endl;
        }
        else{
            if(s==A||t==A){
                //if(i==18)cout<<"ERR "<<f(s)<<" "<<f(t)<<endl;
                cout<<f(s)+f(t)<<endl;
            }
            else {
                cout<<f(s)+f(A)+f(t)<<endl;
            }
        }
    }
}
int dep[N],hs[N],sz[N],tp[N],fa[N],mx[N];
void dfs(int u,int last){
    dep[u]=dep[last]+1;fa[u]=last;
    sz[u]=1;
    for(auto i:g[u]){
        if(i==last)continue;
        dfs(i,u);sz[u]+=sz[i];
        if(sz[i]>sz[hs[u]])hs[u]=i;
    }
}
void dfs2(int u){
    for(auto i:g[u]){
        if(i==fa[u]||i==hs[u])continue;
        tp[i]=i;dfs2(i);
    }
    if(hs[u]){
        tp[hs[u]]=tp[u];
        dfs2(hs[u]);
    }
}
int lca(int x,int y){
    while(tp[x]!=tp[y]){
        if(dep[tp[x]]<dep[tp[y]])swap(x,y);
        x=fa[tp[x]];
    }
    if(dep[x]>dep[y])return y;
    return x;
}
int up[N],rk[N];
vector<int>a[N];
vector<int> id[N],exi[N];
int tot;map<int,int>ch[N];
void ins(int x){
    sort(id[x].begin(),id[x].end());
    int u=0;
    for(auto i:id[x]){
        if(!ch[u].count(-i))ch[u][-i]=++tot;
        u=ch[u][-i];
    }
    exi[u].push_back(x);
}
int cnt=n+1,bigger=0;
void collect(int u){
    if(!exi[u].empty())cnt--;
    for(auto i:exi[u])rk[i]=cnt;
    for(auto i:ch[u]){
        collect(i.second);
    }
}
void dfs3(int u,int last){
    mx[u]=0;up[u]=last;
    for(auto i:g[u]){
        if(i==last)continue;
        dfs3(i,u);
        mx[u]=max(mx[u],mx[i]+1);
    }
    a[mx[u]].push_back(u);
}
void solveB(){
    tp[1]=1;
    dfs(1,0);dfs2(1);
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>o1>>o2>>r;
        if(r==1){
            if(o1&&o2){
                int l=lca(s,t);
                cout<<dep[s]+dep[t]-2*dep[l]+1<<endl;
            }
            else if(o1||o2)cout<<1<<endl;
            else cout<<(s==t)<<endl;
        }
        else if(!o1&&!o2){
            //cout<<"START\n";
            for(int j=0;j<=n;j++)rk[j]=0,a[j].clear(),id[j].clear();
            dfs3(s,0);cnt=n+1;
            for(auto j:a[0])id[j].push_back(1);
            for(int j=0;j<=n;j++){
                tot=0;
                for(auto k:a[j])ins(k);
                collect(0);
                //cout<<"PRT "<<j<<endl;
                //for(auto k:a[j])cout<<k<<" "<<rk[k]<<endl;
                for(auto k:a[j]){
                    id[up[k]].push_back(rk[k]);
                }
                for(int k=0;k<=tot;k++)ch[k].clear(),exi[k].clear();
            }
            int RK=1;
            for(int j=1;j<=n;j++)if(rk[j]<rk[t])RK++;
            //cout<<"RES "<<t<<" "<<RK<<endl;
            if(RK<=r)cout<<1<<endl;
            else cout<<0<<endl;
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin>>c>>n;
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        if(g[i].size()==n-1)A=i;
    }
    if(A){
        solveA();
        return 0;
    }
    solveB();
    return 0;
}