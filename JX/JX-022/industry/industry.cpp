#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+5;
int dep[N],f[N],tim;
vector<int> e[N];
int siz[N],rev[N],cnt,id[N];
int n,m,dfn[N],mi[N][21],lg[N];
vector<int> getpath(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    vector<int> q;
    while(dep[x]!=dep[y])
    q.push_back(x),x=f[x];
    while(x!=y)
    q.push_back(x),q.push_back(y),x=f[x],y=f[y];
    q.push_back(x);return q;
}
int get(int x,int y){
    return dfn[x]<dfn[y]?x:y;
}
int LCA(int x,int y){
    if(x==y)return x;
    if((x=dfn[x])>(y=dfn[y]))swap(x,y);
    int d=lg[y-x++];
    return get(mi[x][d],mi[y-(1<<d)+1][d]);
}
void dfs(int u,int fa){
    mi[dfn[u]=++tim][0]=fa;
    rev[tim]=u;
    f[u]=fa;dep[u]=dep[fa]+1;
    for(int v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
}
vector<int> to[N];
map<vector<int>,int> rk;
vector<int> V[N];
bool cmp(int x,int y){
    if(x==y)return 0;
    vector<int> A=to[x],B=to[y];
    if(!B.size())return 1;
    if(!A.size())return 0;
    for(int i=0;i<min(A.size(),B.size());i++)
    if(A[i]!=B[i])return cmp(A[i],B[i]);
    return A.size()>B.size();
}
void dfs1(int u,int fa){
    siz[u]=1;V[u].clear();
    id[u]=++tim;rev[tim]=u;
    for(int v:e[u]){
        if(v==fa)continue;
        dfs1(v,u);
        siz[u]+=siz[v];
    }
    for(int i=id[u]+1;i<=id[u]+siz[u]-1;i++)
    V[u].push_back(rk[V[rev[i]]]);
    sort(V[u].begin(),V[u].end(),cmp);
    if(rk.find(V[u])==rk.end())rk[V[u]]=++cnt,to[cnt]=V[u];
}
int solve(int root,int x){
    //cout<<"solve:"<<root<<" "<<x<<endl;
    rk.clear();cnt=0;
    tim=0;dfs1(root,0);
    x=rk[V[x]];int ss=0;
    /*for(int i=1;i<=cnt;i++,puts(""))
    for(int x:to[i])cout<<x<<" ";
    cout<<endl;
    for(int i=1;i<=n;i++)cout<<i<<" "<<rk[V[i]]<<endl;*/
    for(int i=1;i<=n;i++)
    if(cmp(rk[V[i]],x))ss++;
    return ss+1;
}
int main(){
    //freopen("industry12.in","r",stdin);
    //freopen("input.in","r",stdin);
    //freopen("1.out","w",stdout);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    for(int i=2;i<N;i++)lg[i]=lg[i>>1]+1;
    int C;scanf("%d",&C);
    scanf("%d",&n);
    for(int i=1;i<n;i++){
        int x,y;scanf("%d%d",&x,&y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dfs(1,0);
    for(int i=1;i<=lg[n];i++)
    for(int j=1;j<=n-(1<<i)+1;j++)
    mi[j][i]=get(mi[j][i-1],mi[j+(1<<i-1)][i-1]);
    scanf("%d",&m);
    if(C==1){
        int root=1;
        for(int i=1;i<=n;i++)
        if(e[i].size()>=2){root=i;break;}
        while(m--){
            int x,y,oa,ob,R;
            scanf("%d%d%d%d%d",&x,&y,&oa,&ob,&R);
            //cout<<x<<" "<<y<<" "<<oa<<" "<<ob<<" "<<R<<endl;
            vector<int> q=getpath(x,y);
            vector<int> A,B;int ss=0;
            if(oa)A=q;else A.push_back(x);
            if(ob)B=q;else B.push_back(y);
            for(int x:A)for(int y:B){
                if(x==y)ss++;
                else if(x==root||y==root)ss+=R>=2;
                else ss+=R>=3;
            }
            printf("%d\n",ss);
        }
    }
    else if(C==2){
        while(m--){
            int x,y,oa,ob,R;
            scanf("%d%d%d%d%d",&x,&y,&oa,&ob,&R);
            if(x==y)puts("1");
            else if(!oa){
                if(!ob)puts("0");
                else puts("1");
            }
            else{
                if(!ob)puts("1");
                else printf("%d\n",dep[x]+dep[y]-2*dep[LCA(x,y)]+1);
            }
        }
    }
    else{
        while(m--){
            int x,y,oa,ob,R;
            scanf("%d%d%d%d%d",&x,&y,&oa,&ob,&R);
            vector<int> q=getpath(x,y);
            vector<int> A,B;int ss=0;
            if(oa)A=q;else A.push_back(x);
            if(ob)B=q;else B.push_back(y);
            for(int x:A)for(int y:B){
                if(x==y)ss++;
                else if(solve(x,y)<=R)ss++;
            }
            printf("%d\n",ss);
        }
    }
    return 0;
}