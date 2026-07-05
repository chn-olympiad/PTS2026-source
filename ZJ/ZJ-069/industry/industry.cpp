#include<bits/stdc++.h>
using namespace std;
#define F(i,l,r) for(int i=(l);i<=(r);i++)
#define int long long
#define pii pair<int,int>
#define piii pair<pii,int>
#define fi first
#define se second
#define pb push_back
#define int long long
const int num=110000;
int n,f[2005][2005],ff[num];
vector<int>v[num];
vector<int>d[num];
vector<pii>p[num];
piii res[num];
int rk[num],dep[num];
void dfs(int x,int fa){
    ff[x]=fa;
    dep[x]=1;
    for(int g:v[x])if(g!=fa){
        dfs(g,x);
        dep[x]=max(dep[x],dep[g]+1);
    }
}
bool cmp(int x,int y){
    int m=min(p[x].size(),p[y].size());
    F(i,0,m-1){
        if(p[x][i]<p[y][i])return 1;
        else if(p[x][i]>p[y][i])return 0;
    }
    return p[x].size()<p[y].size();
}
void dds(int o,int x,int fa){
    for(int g:v[x])if(g!=fa){
        dds(o,g,x);
        p[o].pb({dep[g],rk[g]});
    }
}
void init(int x){
    dfs(x,0);
    int mx=0;
    F(i,1,n){
        mx=max(mx,dep[i]);
        d[i].clear();
        p[i].clear();
    }
    F(i,1,n)d[dep[i]].pb(i);
    F(i,1,mx){
        for(int g:d[i]){
            if(n<2000)dds(g,g,ff[g]);
            else{
                for(int y:v[g])if(y!=ff[g])
            p[g].pb(pii(dep[y],rk[y]));
            }
            
            sort(p[g].begin(),p[g].end(),greater<pii>());
        }
        sort(d[i].begin(),d[i].end(),cmp);
        int tot=0,ls=0;
        for(int g:d[i]){
            if(!tot||cmp(ls,g))tot++;
            rk[g]=tot;
            ls=g;
        }
    }
    F(i,1,n)res[i]=piii(pii(dep[i],rk[i]),i);
    sort(res+1,res+n+1);
    int cnt=0;
    for(int i=n;i>=1;i--){
        if(i==n||res[i].fi<res[i+1].fi)cnt++;
        f[x][res[i].se]=cnt;
    }
}
void solveA(){
    F(i,1,n){
        init(i);
        // F(j,1,n)cout<<f[i][j]<<' ';
        // cout<<endl;
    }
    int T;cin>>T;
    F(i,1,T){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        // init(s);

        cout<<(f[s][t]<=r)<<'\n';
        
    }
}
int pr[num][20],lg[num];
void idfs(int x,int fa){
    dep[x]=dep[fa]+1;
    pr[x][0]=fa;
    F(i,1,lg[dep[x]])pr[x][i]=pr[pr[x][i-1]][i-1];
    for(int g:v[x])if(g!=fa){
        idfs(g,x);
    }
}
int cal(int x,int y){
    int ans=0;
    if(dep[x]<dep[y])swap(x,y);
    // cerr<<x<<' '<<y<<' '<<dep[x]<<' '<<dep[y]<<endl;
    while(dep[x]>dep[y]){
        // cout<<dep[x]-dep[y]<<endl;
        int k=lg[dep[x]-dep[y]];
        // cout<<k<<endl;
        ans+=(1<<k);
        x=pr[x][k];
    }
    if(x==y)return ans+1;
    for(int i=lg[dep[x]];i>=0;i--){
        // cout<<'*'<<i<<endl;
        if(pr[x][i]!=pr[y][i]){
            ans+=2*(1<<i);
            x=pr[x][i];
            y=pr[y][i];
        }
    }
    return ans+3;
}
void solveB(){
    int T;cin>>T;
    dep[0]=-1;
    idfs(1,0);
    F(i,1,T){
        int s,t,ox,oy,r;
        cin>>s>>t>>ox>>oy>>r;
        // cout<<i<<' '<<ox<<' '<<oy<<endl; 
        int ans=0;
        if(ox==0){
            if(oy==0)ans=(s==t); 
            else ans=1; 
        }
        else{
            if(oy==0)ans=1;
            else ans=cal(s,t);
        }
        // cerr<<i<<endl;
        cout<<ans<<'\n';
    }
}
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    lg[1]=0;
    F(i,2,num-1)lg[i]=lg[i-1]+(i==(1<<(lg[i-1]+1)));
    int C;cin>>C;
    cin>>n;
    F(i,2,n){
        int x,y;
        cin>>x>>y;
        v[x].pb(y);
        v[y].pb(x);
    }
    if(C>3)solveA();
    else 
    solveB();
}