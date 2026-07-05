#include<bits/stdc++.h>
#define int long long
#define N 300005
#define INF 1e18
using namespace std;
const int mx=20;
struct star{
    int next,to;
}e[N];
int c,n,m,tt[N],rt,s,t,q1,q2,r,head[N],cnt;
int d[N],dp[N][21];
void add(int u,int v){
    e[++cnt].next=head[u];
    head[u]=cnt;
    e[cnt].to=v;
}
void solve1(){
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        tt[u]++,tt[v]++;
    }
    for(int i=1;i<=n;i++)
        if(tt[i]!=1){ rt=i; break; }
    cin>>m;
    while(m--){
        cin>>s>>t>>q1>>q2>>r;
        if(q1+q2==0){
            if(s==rt){
                if(r==1){
                    if(t==rt){
                        cout<<1<<endl;
                        continue;
                    }
                    cout<<0<<endl;
                    continue;
                }
                cout<<1<<endl;
                continue;
            }
            if(t==rt){
                if(r==1){
                    cout<<0<<endl;
                    continue;
                }
                cout<<1<<endl;
                continue;
            }
            if(r<=2){
                cout<<0<<endl;
                continue;
            }
            cout<<1<<endl;
            continue;
        }
        if(q1+q2==1){
            if(s==rt&&t==rt){
                cout<<1<<endl;
                continue;
            }
            if(s==rt||t==rt){
                if(r==1){
                    cout<<1<<endl;
                    continue;
                }
                cout<<2<<endl;
                continue;
            }
            cout<<min(r,3ll)<<endl;
            continue;
        }
        if(s==rt&&t==rt){
            cout<<1<<endl;
            continue;
        }
        if(s==rt||t==rt){
            if(r==1){
                cout<<2<<endl;
                continue;
            }
            cout<<4<<endl;
            continue;
        }
        if(r==1){
            cout<<3<<endl;
            continue;
        }
        if(r==2){
            cout<<7<<endl;
            continue;
        }
        cout<<9<<endl;
        continue;
    }
}
void dfs(int x,int f){
    d[x]=d[f]+1,dp[x][0]=f;
    for(int i=1;i<=mx;i++) dp[x][i]=dp[dp[x][i-1]][i-1];
    for(int i=head[x];i;i=e[i].next){
        int y=e[i].to;
        if(y==f) continue;
        dfs(y,x);
    }
}
int lca(int x,int y){
    if(d[x]<d[y]) swap(x,y);
    for(int i=mx;~i;i--){
        if(d[dp[x][i]]>=d[y]) x=dp[x][i];
    }
    if(x==y) return x;
    for(int i=mx;~i;i--){
        if(dp[x][i]!=dp[y][i]) x=dp[x][i],y=dp[y][i];
    }
    return dp[x][0];
}
int dis(int x,int y){
    int k=lca(x,y);
    return d[x]+d[y]-2*d[k]+1;
}
void solve2(){
    for(int i=1,u,v;i<n;i++){
        cin>>u>>v;
        add(u,v),add(v,u);
    }
    cin>>m,dfs(1,0);
    while(m--){
        cin>>s>>t>>q1>>q2>>r;
        if(q1+q2==0){
            if(s==t){
                cout<<1<<endl;
                continue;
            }
            cout<<0<<endl;
            continue;
        }
        if(q1+q2==1){
            cout<<1<<endl;
            continue;
        }
        cout<<dis(s,t)<<endl;
    }
}
signed main(){
    ios::sync_with_stdio(false);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>c>>n;
    if(c==1) solve1();
    else solve2();
    return 0;
}