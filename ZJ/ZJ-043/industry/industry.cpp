#include <bits/stdc++.h>
using namespace std;
constexpr int N=1e5+5;
int n,m,dep[N],size[N],dfn[N],rk[N],fa[N],s[N],h[N],s0[N],so[N],top[N],cnt;
vector<int>edge[N];
void dfs(int p,int f){
    fa[p]=f;
    size[p]=1;
    for(int x:edge[p]){
        if(x==f)continue;
        dep[x]=dep[p]+1,dfs(x,p);
        size[p]+=size[x];
        if(size[x]>size[so[p]])so[p]=x;
        if(h[x]>h[s[p]])s0[p]=s[p],s[p]=x;
        else if(h[x]>h[s0[p]])s0[p]=x;
    }
    h[p]=h[s[p]]+1;
}
void dfs1(int p,int t){
    top[p]=t,dfn[rk[p]=++cnt]=p;
    if(so[p])dfs1(so[p],t);
    for(int x:edge[p])if(x!=so[p]&&x!=fa[p])dfs1(x,x);
}
void subtask1(){
    int rt;
    for(int i=1;i<=n;i++)if(edge[i].size()==n-1){rt=i;break;}
    cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,x,y,r;cin>>s>>t>>x>>y>>r;
        int ans=0;
        vector<int>tx,ty;
        if(x){
            tx.push_back(s);
            if(s!=t){
                tx.push_back(t);
                if(fa[s]!=t&&fa[t]!=s)tx.push_back(rt);
            }
        }else tx.push_back(s);
        if(y){
            ty.push_back(t);
            if(s!=t){
                ty.push_back(s);
                if(fa[s]!=t&&fa[t]!=s)ty.push_back(rt);
            }
        }else ty.push_back(t);
        for(int x:tx)for(int y:ty){
            if(x==y)ans+=(r>=1);
            else if(edge[x].size()==1){
                if(y==rt)ans+=(r>=2);
                else ans+=(r>=3);
            }else ans+=(r>=2);
        }
        cout<<ans<<'\n';
    }
}
int lca(int x,int y){
    for(;top[x]!=top[y];x=fa[top[x]])if(dep[top[x]]<dep[top[y]])swap(x,y);
    return dep[x]<dep[y]?x:y;
}
void subtask2(){
    cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,x,y,r;cin>>s>>t>>x>>y>>r;
        if(x)cout<<(y?dep[s]+dep[t]-dep[lca(s,t)]*2+1:1)<<'\n';
        else cout<<(y?1:(s==t))<<'\n';
    }
}
int len[N];
void dfs2(int p,int len){
    ::len[p]=len;
    for(int x:edge[p])if(x!=fa[p])dfs2(x,max(len+1,x==s[p]?h[s0[p]]+1:h[s[p]]+1));
}
void subtask3(){
    dfs2(1,0);
    cin>>m;
    for(int i=1;i<=m;i++){
        int s,t,x,y,r;cin>>s>>t>>x>>y>>r;
        if(fa[t]!=s&&fa[s]!=t){cout<<"0\n";continue;}
        int maxs=::s[s];
        // cout<<maxs<<' '<<fa[s]<<' '<<h[maxs]<<' '<<len[s]<<'\n';
        if(h[maxs]==len[s]){
            if(size[s]*2==n)cout<<(t==maxs||t==fa[s])<<'\n';
            else{
                if(size[s]*2<n)maxs=fa[s];
                cout<<(t==maxs)<<'\n';
            }
        }else{
            if(len[s]>h[maxs])maxs=fa[s];
            cout<<(t==maxs)<<'\n';
        }
    }
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int c;cin>>c;
    cin>>n;
    for(int i=1,x,y;i<n;i++)cin>>x>>y,edge[x].push_back(y),edge[y].push_back(x);
    dfs(1,0),dfs1(1,1);
    if(c==1)subtask1();
    if(c==2)subtask2();
    if(c==3||c==4)subtask3();
    return 0;
}