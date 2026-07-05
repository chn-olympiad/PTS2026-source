#include<bits/stdc++.h>
using namespace std;
int edge[2005][2005];
int f[2005][2005];
int fa[2005],son[2005],num[2005],cnt[2005];
    int c,n,u,v,x,m;
inline void addedge(int u,int v){
    edge[u][++edge[u][0]]=v;
    edge[v][++edge[v][0]]=u;
}
void dfs(int f,int x,int y){
    fa[x]=f;
    if(x==y) return;
    son[x]=0;
    num[x]=0;
    cnt[x]=0;
    for(int i=1;i<=edge[x][0];i++){
        if(edge[x][i]!=f) dfs(x,edge[x][i],y),son[x]++;
    }
}
void topo(int X){
    queue<int>q;
    for(int i=1;i<=n;i++) if(son[i]==0) q.push(i);
    priority_queue<int> pq;
    int lst=1,now=0,Cnt=0;
    while(!q.empty()){
        q.push(-1);
        while(q.front()!=-1&&(!q.empty())){
            x=q.front();q.pop();
            num[x]=Cnt;
            son[fa[x]]--;
            num[fa[x]]+=lst;
            now=max(now,num[fa[x]]);
            if(son[fa[x]]==0&&fa[x]!=0) pq.push(n*num[fa[x]]+fa[x]-1);
        }
        q.pop();
        x=0;
        while(!pq.empty()){
            if(x/n!=pq.top()/n) q.push(-1);
            x=pq.top();pq.pop();
            q.push(x%n+1);
        }
        while((!q.empty())&&q.front()==-1) q.pop();
        lst=now+1;
        Cnt++;
    }
    for(int i=1;i<=n+1;i++) cnt[i]=0;
    for(int i=1;i<=n;i++) cnt[num[i]]++;
    for(int i=Cnt;i>=1;i--) cnt[i]+=cnt[i+1];
    for(int i=1;i<=n;i++) f[X][i]=cnt[num[i]+1]+1;
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    scanf("%d%d",&c,&n);
    for(int i=1;i<n;i++){
        scanf("%d%d",&u,&v);
        addedge(u,v);
    }
    for(int i=1;i<=n;i++){
        dfs(0,i,0);
        topo(i);
    }
    scanf("%d",&m);
    int i,j,k,ans,s,t,ox,oy,r;
    while(m--){
        scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
        dfs(0,s,t);
        ans=0;
        if(ox) i=t;
        else i=s;
        if(oy) j=s;
        else j=t;
        for(;i!=0;i=fa[i]){
            for(k=t;k!=fa[j];k=fa[k]) if(f[i][k]<=r) ans++;
        }
        printf("%d\n",ans);
    }
}
