/*

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

    \Zenith/ \Zenith/ \Zenith/

*/
#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define fi first
#define se second
using namespace std;
typedef pair<int,int>P;
const int MAXN=100005,MAXN2=2005;
int C,cnt,n,m,in[MAXN],S,mx[MAXN2],aa[MAXN2],ss[MAXN2];
int dep[MAXN],fa[MAXN][25];
int f[MAXN2][MAXN2];
vector<int>g[MAXN],fs[MAXN2];
void dp(int x,int fa){
    mx[x]=1;::fa[x][0]=fa;
    for(int i:g[x]){
        if(i==fa)continue;
        dp(i,x);mx[x]=max(mx[x],mx[i]+1);
    }
    fs[mx[x]].pb(x);
}
int cal1(int x,int y){
    if(x==S)return (y==S?1:2);
    if(x==y)return 1;
    return (y==S?2:3);
}
void pre_dfs(int x,int fa){
    for(int i:g[x]){
        if(i==fa)continue;
        dep[i]=dep[x]+1;::fa[i][0]=x;
        for(int j=1;j<=20;j++)::fa[i][j]=::fa[::fa[i][j-1]][j-1];
        pre_dfs(i,x);
    }
}
int lca(int x,int y){
    if(dep[x]<dep[y])swap(x,y);
    for(int i=20;i>=0;i--)if(dep[fa[x][i]]>=dep[y])x=fa[x][i];
    if(x==y)return x;
    for(int i=20;i>=0;i--)if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
    return fa[x][0];
}
bool cmp(pair<vector<int>,int> x,pair<vector<int>,int> y){
    vector<int>xx,yy;xx=x.fi,yy=y.fi;
    for(int i=0;i<min(xx.size(),yy.size());i++){
        if(xx[i]<yy[i])return 1;
        if(xx[i]>yy[i])return 0;
    }
    return xx.size()<yy.size();
}
bool sam(vector<int>x,vector<int>y){
    if(x.size()!=y.size())return 0;
    for(int i=0;i<x.size();i++)if(x[i]!=y[i])return 0;
    return 1;
}
signed main(){
    ios::sync_with_stdio(0);cin.tie(0);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    cin>>C;
    cin>>n;
    for(int i=1,x,y;i<n;i++)cin>>x>>y,g[x].pb(y),g[y].pb(x),in[x]++,in[y]++;
    if(C==1){
        for(int i=1;i<=n;i++)if(in[i]==n-1)S=i;
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            vector<int>a,b;int ans=0;
            if(ox==0||s==t)a.pb(s);
            else{
                if(t==S)swap(s,t);
                if(s==S)a.pb(S),a.pb(t);
                else a.pb(s),a.pb(S),a.pb(t);
            }
            if(oy==0||s==t)b.pb(t);
            else{
                if(t==S)swap(s,t);
                if(s==S)b.pb(S),b.pb(t);
                else b.pb(s),b.pb(S),b.pb(t);
            }
            for(int i:a)for(int j:b)if(cal1(i,j)<=r)ans++;
            cout<<ans<<"\n";
        }
        return 0;
    }
    if(C==2){
        dep[1]=1;pre_dfs(1,0);
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            if(ox==0&&oy==0)cout<<(s==t)<<"\n";
            else if(ox==0||oy==0)cout<<"1\n";
            else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
        }
        return 0;
    }
    if(C==5||C==6||C==7||C==8){
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++)fs[j].clear();
            memset(mx,0,sizeof(mx));cnt=0;
            dp(i,0);
            for(int j=1;j<=n;j++){
                vector<pair<vector<int>,int> >t;
                for(int k:fs[j]){
                    vector<int>mrt;
                    for(int kk:g[k]){
                        if(kk==fa[k][0])continue;
                        mrt.pb(aa[kk]);
                    }
                    sort(mrt.begin(),mrt.end());reverse(mrt.begin(),mrt.end());
                    t.pb({mrt,k});
                }
                if(j==1){
                    cnt=1;
                    for(int k:fs[j])aa[k]=1;
                }
                else{
                    sort(t.begin(),t.end(),cmp);
                    for(int k=0;k<t.size();k++){
                        if(k==0||!sam(t[k].fi,t[k-1].fi))cnt++;
                        aa[t[k].se]=cnt;
                    }
                }
            }
            memset(ss,0,sizeof(ss));
            for(int j=1;j<=n;j++)ss[aa[j]]++;
            for(int j=n;j>=1;j--)ss[j]=ss[j+1]+ss[j];
            for(int j=1;j<=n;j++)f[i][j]=1+ss[aa[j]+1];
        }
        cin>>m;
        while(m--){
            int s,t,ox,oy,r;cin>>s>>t>>ox>>oy>>r;
            cout<<(f[s][t]<=r)<<"\n";
        }
        return 0;
    }
    return 0;
}
