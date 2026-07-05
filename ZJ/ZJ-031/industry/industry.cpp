#include<bits/stdc++.h>
#define eb emplace_back
using namespace std;
const int N=1e5+5;
int test_id,n,m;
vector<int> G[N]; 
struct Que{ int s,t,ox,oy,r; } que[N];
namespace sub1{
    int rt;
    vector<int> get(int s,int t,int o){
        if(o==0) return {s};
        else{
            if(s==t) return {s};
            else if(s==rt||t==rt) return {s,t};
            else return {s,t,rt};
        }
    }
    int f(int x,int y){
        if(x==rt){
            if(y==rt) return 1;
            return 2;
        }
        if(x==y) return 1;
        if(y==rt) return 2;
        return 3;
    }
    void work(){
        for(int i=1;i<=n;i++) if((int)G[i].size()==n-1) rt=i;
        for(int i=1;i<=m;i++){
            int s=que[i].s,t=que[i].t,ox=que[i].ox,oy=que[i].oy,r=que[i].r;
            vector<int> X=get(s,t,ox),Y=get(t,s,oy);
            int cnt=0;
            for(int x:X) for(int y:Y) cnt+=(f(x,y)<=r);
            printf("%d\n",cnt);
        }
    }
}
namespace sub2{
    int rt,flag[105][105];
    vector<int> S[105];
    int chk(int x,int y){
        if(flag[x][y]!=3) return flag[x][y];
        int sz1=S[x].size(),sz2=S[y].size();
        for(int i=0;i<min(sz1,sz2);i++){
            int op=chk(S[x][i],S[y][i]);
            if(op!=2) return op;
        }
        if(sz1==sz2) return 2;
        return sz1>sz2;
    }
    void dfs(int u,int fa){
        if(G[u].size()==1&&fa!=0) return;
        for(int v:G[u]){
            if(v==fa) continue;
            dfs(v,u);
            for(int x:S[v]) S[u].push_back(x); 
            S[u].push_back(v);
        }
        for(int x:S[u]) for(int y:S[u]) if(flag[x][y]==3) flag[x][y]=chk(x,y);
        sort(S[u].begin(),S[u].end(),[&](int x,int y){ return flag[x][y]==1; });
    }
    int solve(int s,int t){
        rt=s;
        for(int i=1;i<=n;i++){
            S[i].clear();
            for(int j=1;j<=n;j++) flag[i][j]=3;
            flag[i][i]=2;
        }
        dfs(rt,0);
        int rk=1;
        for(int i=1;i<=n;i++){
            if(i==t) continue;
            if(chk(i,t)==1) rk++;
        }
        return rk; 
    }
    void work(){
        for(int i=1;i<=m;i++) puts((solve(que[i].s,que[i].t)<=que[i].r)?"1":"0");
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0);
    cin>>test_id>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        G[u].eb(v),G[v].eb(u);
    }
    cin>>m;
    for(int i=1;i<=m;i++) cin>>que[i].s>>que[i].t>>que[i].ox>>que[i].oy>>que[i].r;
    if(test_id==1) sub1::work();
    else if(test_id==5||test_id==6) sub2::work();
    return 0;
}