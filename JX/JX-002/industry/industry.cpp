#include<bits/stdc++.h>
using namespace std;
const int N=1e5+7;
int n,u,v,s,t,ox,oy,r,m;
int head[N],Next[N<<1],ver[N<<1],tot;
bool flg1=1;
void add(int u,int v){
    ver[++tot]=v;
    Next[tot]=head[u]; head[u]=tot;
}
int dep[N],st[N][20],crt1,crt2,crt;
int x[5];
void dfs(int u,int f){
    dep[u]=dep[f]+1;
    st[u][0]=f;
    for(int i=1;i<20;i++)st[u][i]=st[st[u][i-1]][i-1];
    for(int i=head[u];i;i=Next[i]){
        int y=ver[i];
        if(y==f)continue;
        dfs(y,u);
    }
}
int get(int a,int d){
    for(int i=19;i>=0;i--){
        if(dep[st[a][i]]>=d)a=st[a][i];
    }
    return a;
}
int lca(int a,int b){
    if(dep[a]<dep[b])swap(a,b);
    a=get(a,dep[b]);
    if(a==b)return a;
    for(int i=19;i>=0;i--){
        if(st[a][i]!=st[b][i]){
            a=st[a][i];
            b=st[b][i];
        }
    }
    return st[a][0];
}
int chk(int s,int t,int r){
    return (bool)(dep[s]+dep[t]-2*dep[lca(s,t)]+1<=r);
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>n;
    for(int i=1;i<n;i++){
        cin>>u>>v;
        if(i==1)crt1=u,crt2=v;
        else{
            if(u!=crt1&&v!=crt1)crt1=0;
            if(u!=crt2&&v!=crt2)crt2=0;
        }
        add(u,v),add(v,u);
    }
    dfs(1,0);
    crt=crt1+crt2;
    cin>>m;
    for(int i=1;i<=m;i++){
        cin>>s>>t>>ox>>oy>>r;
        if(crt){
            if(ox==0&&oy==0)cout<<chk(s,t,r)<<"\n";
            else if(ox==1&&oy==1){
                int LCA=lca(s,t),tot=0,res=0;
                x[++tot]=s;
                if(s!=t)x[++tot]=t;
                if(LCA!=s&&LCA!=t)x[++tot]=LCA;
                for(int j=1;j<=tot;j++){
                    for(int k=1;k<=tot;k++)res+=chk(x[j],x[k],r);
                }
                cout<<res<<"\n";
            }
            else if(ox==0&&oy==1){
                int LCA=lca(s,t);
                cout<<chk(s,s,r)+chk(s,t,r)*(bool)(s!=t)+chk(s,LCA,r)*(bool)(LCA!=s&&LCA!=t)<<"\n";
            }
            else{
                int LCA=lca(s,t);
                cout<<chk(s,t,r)*(bool)(s!=t)+chk(t,t,r)+chk(LCA,t,r)*(bool)(LCA!=s&&LCA!=t)<<"\n";
            }
        }
        else if(r==1){
            if(ox==0&&oy==0)cout<<(bool)(s==t)<<"\n";
            else if(ox==1&&oy==1)cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
            else cout<<"1\n";
        }
        else if(ox==0&&oy==0&&r==2){
            if(dep[s]+dep[t]-2*dep[lca(s,t)]+1>1)cout<<"0\n";
            else cout<<"1\n";
        }
        else cout<<"0\n";
    }
    return 0;
}