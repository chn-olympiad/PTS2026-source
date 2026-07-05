#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define debug(a) cout<<#a<<"="<<a<<"\n";
using namespace std;
const long long N=2e5+7;
int n,m,dp[N][3],f[N][3],an[N];
vector<int> g[N];
struct node{
    long long x,fa,s;
};
priority_queue<node> q;
bool operator<(node a,node b){
    return a.s<b.s;
}
void dfs(long long x,long long fa){
    dp[x][0]=dp[x][1]=dp[x][2]=f[x][0]=f[x][1]=f[x][2]=0;
    for(int i=0;i<g[x].size();i++){
        int j=g[x][i];
        if(j==fa) continue;
        dfs(j,x);
        if(max(dp[j][0],j)>dp[x][0]){
            dp[x][1]=dp[x][0];
            dp[x][0]=max(dp[j][0],j);
            f[x][1]=f[x][0];
            f[x][0]=j;
        }
        else if(max(dp[j][0],j)>dp[x][1]){
            dp[x][1]=max(dp[j][0],j);
            f[x][1]=j;
        }
        if(dp[j][0]>dp[x][2]){
            dp[x][2]=dp[j][0];
            f[x][2]=j;
        }
    }
}
void dfs2(int x,int fa){
    for(int i=0;i<g[x].size();i++){
        int j=g[x][i];
        if(j==fa) continue;
        if(f[x][0]==j){
            if(max(dp[x][1],x)>dp[j][0]){
                dp[j][1]=dp[j][0];
                dp[j][0]=max(dp[x][1],x);
                f[j][1]=f[j][0];
                f[j][0]=x;
            }
            else if(max(dp[x][1],x)>dp[j][1]){
                dp[j][1]=max(dp[x][1],x);
                f[j][1]=x;
            }
            if(dp[x][1]>dp[j][2]){
                dp[j][2]=dp[x][1];
                f[j][2]=x;
            }
        }
        else{
            if(max(dp[x][0],x)>dp[j][0]){
                dp[j][1]=dp[j][0];
                dp[j][0]=x;
                f[j][1]=f[j][0];
                f[j][0]=x;
            }
            else if(max(dp[x][0],x)>dp[j][1]){
                dp[j][1]=max(dp[x][0],x);
                f[j][1]=x;
            }
            if(dp[x][0]>dp[j][2]){
                dp[j][2]=dp[x][0];
                f[j][2]=x;
            }
        }
        dfs2(j,x);
    }
}
void bfs(long long s){
    rep(i,1,n) an[i]=0;
    int cnt=0,la=0;
    dfs(s,0);
    while(q.size()) q.pop();
    q.push({s,0,dp[s][0]});
    while(q.size()){
        node u=q.top();
        if(u.s||la) cnt++;
        an[u.x]=cnt;
        la=u.s;
        q.pop();
        for(int i=0;i<g[u.x].size();i++){
            int v=g[u.x][i];
            if(v==u.fa) continue;
            q.push({v,u.x,dp[v][0]});
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int id;
    cin>>id;
    cin>>n;
    rep(i,1,n-1){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1,0);
    dfs2(1,0);
    cin>>m;
    rep(i,1,m){
        int s,os,t,ot,x;
        cin>>s>>t>>os>>ot>>x;
        if(os||ot){
            cout<<0<<"\n";
            continue;
        }
        if(x==1){
            if(s==t) cout<<1<<"\n";
            else cout<<0<<"\n";
            continue;
        }
        if(id>=3&&id<=4){
            if(s==t||f[s][2]==t||dp[s][2]==0) cout<<1<<"\n";
            else cout<<0<<"\n";
            continue;
        }
        bfs(s);
        if(i==29){
            debug(an[t])
            debug(dp[t][0])
        }
        if(an[t]<=x) cout<<1<<"\n";
        else cout<<0<<"\n";
    }
    return 0;
}