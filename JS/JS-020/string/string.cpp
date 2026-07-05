#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define mkp make_pair
#define mxn 40203
#define md 1000000007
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
struct node{
    int x,c,cc,b;
};
int tp,T,n,k,ps,tot,t[mxn][2],ct[mxn],fl[mxn],fail[mxn],f[2552][501][32][2],ls[2552][501][32][2];
char s[203];
queue<node>q;
void build(){
    queue<int>q;
    rept(i,0,2)if(t[0][i])q.push(t[0][i]);
    while(q.size()){
        int x=q.front();q.pop();
        rept(i,0,2){
            if(t[x][i])fail[t[x][i]]=t[fail[x]][i],q.push(t[x][i]);
            else t[x][i]=t[fail[x]][i];
        }
    }
}
void solve(int x,int c,int cc,int b){
    if(!x&&!c)return;
    int v=ls[x][c][cc][b],p=v>>17,c1=(v>>7)&1023,cc1=(v>>2)&31,b1=(v>>1)&1,ch=v&1;
    cout<<ch;
    solve(p,c1,cc1,b1);
}
int dp[2001][2001],d1[2001][2001];
int f1[101][2001][64][2],ls1[101][2001][64][2];
int mp[2552][2001][2],lst[2552][2001][2];
void dfs(int x,int y){
    if(!x&&!y)return;
    int v=d1[x][y],x1=v>>15,y1=(v>>1)&4095,ch=v&1;
    cout<<ch;
    dfs(x1,y1);
}
void solve1(){
    rep(i,0,k)rep(j,0,k)dp[i][j]=-1;
    dp[0][0]=0;
    queue<pair<int,int>>q;
    q.push({0,0});
    while(q.size()){
        int x=q.front().first,y=q.front().second;q.pop();
        if(x+min(y+1,n-1)<=k){
            if(dp[x+min(y+1,n-1)][y+1]==-1){
                dp[x+min(y+1,n-1)][y+1]=dp[x][y]+1;
                d1[x+min(y+1,n-1)][y+1]=(x<<15)|(y<<1)|0;
                q.push({x+min(y+1,n-1),y+1});
            }
        }
        if(dp[x][0]==-1){
            dp[x][0]=dp[x][y]+1;
            d1[x][0]=(x<<15)|(y<<1)|1;
            q.push({x,0});
        }
    }
    int ans=1e9;
    rep(i,n,k)if(dp[k][i]!=-1)ans=min(ans,dp[k][i]);
    if(ans==1e9){
        puts("Impossible");
        return;
    }
    rep(i,n,k)if(dp[k][i]==ans){
        dfs(k,i);
        cout<<'\n';
        return;
    }
}
void solve2(int x,int c,int cc,int b){
    if(!x&&!c)return;
    int v=ls1[x][c][cc][b],p=v>>20,c1=(v>>8)&2047,cc1=(v>>2)&63,b1=(v>>1)&1,ch=v&1;
    cout<<ch;
    solve2(p,c1,cc1,b1);
}
void solve2(){
    int r=1;
    while((r+1)*(r+2)/2<=k)r++;
    rep(i,0,tot)rep(j,0,k)rep(cc,0,r)rept(c,0,2){
        f1[i][j][cc][c]=-1;
    }
    rep(cc,0,r)f1[0][0][cc][0]=0,q.push({0,0,cc,0});
    while(q.size()){
        int x=q.front().x,c=q.front().c,cc=q.front().cc,b=q.front().b;q.pop();
        rept(i,0,2){
            int p=t[x][i],c1=c+cc+(ct[p]==-1?0:ct[p]),cc1=cc-(ct[p]==-1),b1=b||(p==ps);
            // cout<<x<<' '<<c<<' '<<b<<":"<<p<<' '<<c1<<' '<<b1<<'\n';             
            if(c1>k||cc1<0)continue;
            if(f1[p][c1][cc1][b1]==-1){
                f1[p][c1][cc1][b1]=f1[x][c][cc][b]+1;
                ls1[p][c1][cc1][b1]=(x<<20)|(c<<8)|(cc<<2)|(b<<1)|i;
                q.push({p,c1,cc1,b1});
            }
        }
    }
    int ans=1e9;
    rep(i,0,tot)if(f1[i][k][0][1]!=-1)ans=min(ans,f1[i][k][0][1]);
    if(ans==1e9){
        puts("Impossible");
        return;
    }
    rep(i,0,tot)if(f1[i][k][0][1]==ans){
        solve2(i,k,0,1);
        cout<<'\n';
        break;
    }
}
void solve3(int x,int c,int b){
    if(!x&&!c)return;
    int v=lst[x][c][b],p=v>>15,c1=(v>>2)&2047,b1=(v>>1)&1,ch=v&1;
    cout<<ch;
    solve3(p,c1,b1);
}
void solve3(){
    rep(i,0,tot)rep(j,0,k)rept(c,0,2)mp[i][j][c]=-1;
    mp[0][0][0]=0,q.push({0,0,0,0});
    while(q.size()){
        int x=q.front().x,c=q.front().c,b=q.front().b;q.pop();
        rept(i,0,2){
            int p=t[x][i],c1=c+(ct[p]==-1?mp[x][c][b]+1:ct[p]),b1=b||(p==ps);
            // cout<<x<<' '<<c<<' '<<b<<":"<<p<<' '<<c1<<' '<<b1<<'\n';             
            if(c1>k)continue;
            if(mp[p][c1][b1]==-1){
                mp[p][c1][b1]=mp[x][c][b]+1;
                lst[p][c1][b1]=(x<<15)|(c<<2)|(b<<1)|i;
                q.push({p,c1,0,b1});
            }
        }
    }
    int ans=1e9;
    rep(i,0,tot)if(mp[i][k][1]!=-1)ans=min(ans,mp[i][k][1]);
    if(ans==1e9){
        puts("Impossible");
        return;
    }
    rep(i,0,tot)if(mp[i][k][1]==ans){
        solve3(i,k,1);
        cout<<'\n';
        break;
    }
}
void solve(){
    rep(i,0,tot)t[i][0]=t[i][1]=fail[i]=ct[i]=fl[i]=0;
    tot=0;
    n=read(),k=read(),scanf("%s",s+1);
    bool flg=1;
    rep(i,1,n)if(s[i]=='1')flg=0;
    if(flg){
        solve1();
        return;
    }
    rep(i,1,n){
        int p=0;
        drep(j,i,1){
            int c=s[j]-'0';
            if(!t[p][c])t[p][c]=++tot;
            p=t[p][c];
        }
        if(i==n)ps=p;
        ct[p]=min(i,n-1);
        fl[p]=1;
    }
    rep(i,1,n){
        int p=0;
        drep(j,i,1){
            int c=(s[j]-'0')^(j==i);
            if(!t[p][c])t[p][c]=++tot;
            p=t[p][c];
        }
        if(s[i]=='1')ct[p]=-1;
        else ct[p]=i-1;
        fl[p]=1;
    }
    build();
    rep(i,1,tot)if(!fl[i]){
        for(int j=fail[i];j;j=fail[j]){
            if(fl[j]){
                ct[i]=ct[j];
                break;
            }
        }
    }
    if(tot<=100){
        solve2();
        return;
    }
    if(n<=50&&k>500){
        solve3();
        return;
    }
    int r=1;
    while((r+1)*(r+2)/2<=k)r++;
    rep(i,0,tot)rep(j,0,k)rep(cc,0,r)rept(c,0,2){
        f[i][j][cc][c]=-1;
    }
    rep(cc,0,r)f[0][0][cc][0]=0,q.push({0,0,cc,0});
    while(q.size()){
        int x=q.front().x,c=q.front().c,cc=q.front().cc,b=q.front().b;q.pop();
        rept(i,0,2){
            int p=t[x][i],c1=c+cc+(ct[p]==-1?0:ct[p]),cc1=cc-(ct[p]==-1),b1=b||(p==ps);
            // cout<<x<<' '<<c<<' '<<b<<":"<<p<<' '<<c1<<' '<<b1<<'\n';             
            if(cc1<0||c1+cc1*(cc1+1)/2>k)continue;
            if(f[p][c1][cc1][b1]==-1){
                f[p][c1][cc1][b1]=f[x][c][cc][b]+1;
                ls[p][c1][cc1][b1]=(x<<17)|(c<<7)|(cc<<2)|(b<<1)|i;
                q.push({p,c1,cc1,b1});
            }
        }
    }
    int ans=1e9;
    rep(i,0,tot)if(f[i][k][0][1]!=-1)ans=min(ans,f[i][k][0][1]);
    if(ans==1e9){
        puts("Impossible");
        return;
    }
    rep(i,0,tot)if(f[i][k][0][1]==ans){
        solve(i,k,0,1);
        cout<<'\n';
        break;
    }
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    tp=read(),T=read();
    while(T--)solve();
    return 0;
}