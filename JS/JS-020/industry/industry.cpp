#include<bits/stdc++.h>
#define ll long long
#define mxn 100003
#define md 1000000007
#define pb push_back
#define mkp make_pair
#define umap unordered_map
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define rept(i,a,b) for(int i=(a);i<(b);++i)
#define drep(i,a,b) for(int i=(a);i>=(b);--i)
#define pq priority_queue
using namespace std;
inline int read(){
    int x=0;bool fl=0;char c=getchar();
    while(!isdigit(c)){if(c=='-')fl=1;c=getchar();}
    while(isdigit(c))x=(x<<3)+(x<<1)+(c^48),c=getchar();
    return fl?-x:x;
}
int tp,n,m,rt,ans,c[mxn],d[mxn],d1[mxn],d2[mxn],ps[mxn],dp[mxn],ft[mxn][20];
vector<int>g[mxn];
vector<int>get(int x,int y){
    vector<int>s;
    if(x==y){
        s.pb(x);
        return s;
    }
    s.pb(x),s.pb(y);
    if(x!=rt&&y!=rt)s.pb(rt);
    return s;
}
int f(int x,int y){
    if(n==2)return y==x?1:2;
    if(x==rt)return y==rt?1:2;
    return y==x?1:y==rt?2:3;
}
void dfs(int x,int fa){
    ft[x][0]=fa;
    d[x]=d[fa]+1;
    rept(i,1,18)ft[x][i]=ft[ft[x][i-1]][i-1];
    d2[x]=1;
    for(int i:g[x])if(i!=fa){
        dfs(i,x);
        d2[x]=max(d2[x],d2[i]+1);
    }
}
inline int lca(int x,int y){
    if(d[x]<d[y])swap(x,y);
    drep(i,17,0)if(d[ft[x][i]]>=d[y])x=ft[x][i];
    if(x==y)return x;
    drep(i,17,0)if(ft[x][i]!=ft[y][i])x=ft[x][i],y=ft[y][i];
    return ft[x][0];
}
inline int getds(int x,int y){
    return d[x]+d[y]-d[lca(x,y)]*2+1;
}
void solve1(){
    m=read();
    int x,y,c1,c2,r;
    while(m--){
        x=read(),y=read(),c1=read(),c2=read(),r=read();
        ans=0;
        auto s1=c1?get(x,y):vector<int>{x},s2=c2?get(x,y):vector<int>{y};
        for(int i:s1)for(int j:s2)if(f(i,j)<=r)ans++;
        cout<<ans<<'\n';
    }
}
vector<int>s[mxn],s1[mxn],ss[mxn];
ll hs[mxn];
int t,sz[mxn],rk[mxn],cc[mxn],p[mxn],id[2002][2002];
void dfs1(int x,int fa){
    dp[x]=1,sz[x]=1;
    s1[x].clear();
    vector<ll>st;
    for(int i:g[x])if(i!=fa){
        s1[x].pb(i);
        dfs1(i,x);
        sz[x]+=sz[i];
        st.pb(hs[i]);
        dp[x]=max(dp[x],dp[i]+1);
    }
    sort(st.begin(),st.end());
    hs[x]=1;
    for(auto i:st)hs[x]=(hs[x]*998244353+i)%md;
    hs[x]=hs[x]*sz[x]%md;
}
vector<int>sss;
int tg;
bool dfs2(int x,int fa){
    if(x==tg){
        sss.pb(x);
        return 1;
    }
    for(int i:g[x])if(i!=fa){
        if(dfs2(i,x)){
            sss.pb(x);
            return 1;
        }
    }
    return 0;
}
vector<int>get1(int x,int y){
    sss.clear();
    if(x==y){
        sss.pb(x);
        return sss;
    }
    tg=y;
    dfs2(x,0);
    return sss;
}
void dfs3(int x,int fa){
    int m1=d1[x]+1,m2=0;
    for(int i:g[x])if(i!=fa){
        if(d2[i]+1>=m1)m2=m1,m1=d2[i]+1;
        else m2=max(m2,d2[i]+1);
    }
    for(int i:g[x])if(i!=fa){
        if(d2[i]+1==m1)d1[i]=m2;
        else d1[i]=m1;
        dfs3(i,x);
    }
}
map<int,int>mp[mxn];
signed main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    tp=read(),n=read();
    for(int i=1,x,y;i<n;++i){
        x=read(),y=read();
        c[x]++,c[y]++;
        g[x].pb(y),g[y].pb(x);
    }
    rep(i,1,n)if(c[i]==n-1)rt=i;
    if(rt){
        solve1();
        return 0;
    }
    if(n<=2000){
        rep(i,1,n){
            dfs1(i,0);
            rep(j,1,dp[i])s[j].clear();
            rep(j,1,n)s[dp[j]].pb(j);
            t=0;
            rep(j,1,dp[i]){
                for(int x:s[j]){
                    ss[x].clear();
                    for(int y:s1[x])ss[x].pb(rk[y]);
                    sort(ss[x].begin(),ss[x].end(),greater<int>());
                }
                sort(s[j].begin(),s[j].end(),[](int x,int y){
                    if(hs[x]==hs[y])return false;
                    rept(i,0,min(ss[x].size(),ss[y].size()))if(ss[x][i]!=ss[y][i])return ss[x][i]<ss[y][i];
                    return ss[x].size()<ss[y].size();
                });
                for(int x:s[j]){
                    if(hs[x]==hs[p[t]])rk[x]=rk[p[t]];
                    else rk[x]=rk[p[t]]+1;
                    p[++t]=x;
                }
            }
            rep(j,1,n)cc[j]=0;
            rep(j,1,n)cc[rk[j]]++;
            drep(j,n-1,1)cc[j]+=cc[j+1];
            rep(j,1,n)id[i][j]=cc[rk[j]+1]+1;
        }
    }
    dfs(1,0);dfs3(1,0);
    rep(i,1,n){
        vector<pair<int,int>>s3;
        for(int j:g[i]){
            if(j==ft[i][0])s3.pb({d1[i],j});
            else s3.pb({d2[j],j});
        }
        sort(s3.begin(),s3.end());
        ps[i]=s3.back().second;
        bool fl=0;
        rept(j,1,s3.size())if(s3[j].first==s3[j-1].first&&j==s3.size()-1)fl=1;
        if(fl){
            dfs1(i,0);
            rep(j,1,dp[i])s[j].clear();
            rep(j,1,n)s[dp[j]].pb(j);
            t=0;
            rep(j,1,dp[i]){
                for(int x:s[j]){
                    ss[x].clear();
                    for(int y:s1[x])ss[x].pb(rk[y]);
                    sort(ss[x].begin(),ss[x].end(),greater<int>());
                }
                sort(s[j].begin(),s[j].end(),[](int x,int y){
                    if(hs[x]==hs[y])return false;
                    rept(i,0,min(ss[x].size(),ss[y].size()))if(ss[x][i]!=ss[y][i])return ss[x][i]<ss[y][i];
                    return ss[x].size()<ss[y].size();
                });
                for(int x:s[j]){
                    if(hs[x]==hs[p[t]])rk[x]=rk[p[t]];
                    else rk[x]=rk[p[t]]+1;
                    p[++t]=x;
                }
            }
            rep(j,1,n)cc[j]=0;
            rep(j,1,n)cc[rk[j]]++;
            drep(j,n-1,1)cc[j]+=cc[j+1];
            rep(j,1,n)mp[i][j]=cc[rk[j]+1]+1;
        }
    }
    m=read();
    int x,y,c1,c2,r;
    while(m--){
        x=read(),y=read(),c1=read(),c2=read(),r=read();
        if(r==1){
            if(x==y)puts("1");
            else if(c1+c2==1)puts("1");
            else if(c1&&c2)cout<<getds(x,y)<<'\n';
            else puts("0");
            continue;
        }
        if(n<=2000){
            auto s1=c1?get1(x,y):vector<int>{x},s2=c2?get1(x,y):vector<int>{y};
            int ans=0;
            for(int i:s1)for(int j:s2)if(id[i][j]<=r)ans++;
            cout<<ans<<'\n';
            continue;
        }
        if(r==2&&!c1&&!c2){
            if(x!=y&&mp[x].size()){
                puts(mp[x][y]<=r?"1":"0");
                continue;
            }
            if(x==y||y==ps[x])puts("1");
            else puts("0");
            continue;
        }
        puts("-");
    }
    return 0;
}