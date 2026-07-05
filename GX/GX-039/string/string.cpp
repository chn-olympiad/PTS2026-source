#include<bits/stdc++.h>
#define For(i,s,t) for(int i=(s);i<=(t);++i)
#define Down(i,s,t) for(int i=(s);i>=(t);--i)
#define inf 0x3f3f3f3f
#define Inf (1ll<<60)
#define lowbit(x) ((x)&(-(x)))
#define ls (i<<1)
#define rs (i<<1|1)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define gc() getchar()
#define read() ({\
    int x=0,f=1;\
    char c=gc();\
    while(c<'0' || '9'<c) f=(c=='-' ? -1 :1),c=gc();\
    while('0'<=c && c<='9') x=(x<<3)+(x<<1)+(c&15),c=gc();\
    x*f;\
})
inline int max(int x,int y){return x>y ? x : y;}
inline int min(int x,int y){return x<y ? x : y;}
inline ll max(ll x,ll y){return x>y ? x : y;}
inline ll min(ll x,ll y){return x<y ? x : y;}
const int N=405,p=998244353;
inline int bmod(int x){return x>=p ? x-p : x;}
inline void add(int &x,int y){x=bmod(x+y);}
inline int qpow(int x,int y){
    int res=1;
    for(;y;y>>=1,x=1ull*x*x%p)
        if(y&1)
            res=1ull*res*x%p;
    return res;
}
int tid,T,n,m,k;
char s[N],t[N],Ans[N];
int calc(int l,int r){
    For(i,1,min(n,r-l+1))
        if(s[i]<t[l+i-1])
            return 0;
        else if(s[i]>t[l+i-1])
            return 1;
    return r-l+1<n;
}
bool check(int len){
    int ans=0;
    For(i,1,len)
        For(j,i,len)
            ans+=calc(i,j);
    bool flag=0;
    For(i,1,len-n+1){
        flag=1;
        For(j,1,n)
            if(s[j]!=t[i+j-1]){
                flag=0;
                break;
            }
        if(flag) break;
    }
    return ans==k && flag;
}
int mnlen;
char st[N];
void dfs0(int u){
    if(u>=mnlen)
        return;
    ++u;
    t[u]='0';
    if(check(u)){
        mnlen=u;
        For(i,1,u) Ans[i]=t[i];
        return;
    }
    dfs0(u);
    t[u]='1';
    if(check(u)){
        mnlen=u;
        For(i,1,u) Ans[i]=t[i];
        return;
    }
    dfs0(u);
}
int f[N][N],pre[N][N];
void upd(int x,int y,int i,int j,int nw){
    if(f[x][y]<f[i][j]+nw){
        f[x][y]=f[i][j]+nw;
        pre[x][y]=j;
    }
}
void solve1(){
    For(i,1,n) t[i]=s[i];
    int ans=0;
    For(i,1,n)
        For(j,i,n)
            ans+=calc(i,j);
    if(ans>k){
        printf("Impossible\n");
        return;
    }
    For(i,1,400)
        For(j,0,n) 
            f[i][j]=-inf;
    f[0][n-1]=0;
    int x=-1,y;
    For(i,0,400){
        For(j,0,n)
            if(f[i][j]==k-ans){
                x=i,y=j;
                break;
            }
        if(x!=-1) break;
        For(j,0,n-1)
            if(f[i][j]!=-inf){
                upd(i+1,0,i,j,0);
                int nxt=min(j+1,n-1);
                if(f[i][j]+nxt<=k-ans)
                    upd(i+1,nxt,i,j,nxt);
            }
    }
    if(x==-1){
        printf("Impossible\n");
        return;
    }
    int len=x+n;
    while(x){
        if(y)
            t[n+x]='0';
        else
            t[n+x]='1';
        y=pre[x][y],--x;
    }
    For(i,1,len) putchar(t[i]);
    putchar('\n');
}
const int M=105;
int dp[M][M][M];
struct Node{int x,y,z;}pre1[M][M][M];
void upd1(int x,int y,int z,int i,int j,int l,int nw){
    if(dp[x][y][z]<dp[i][j][l]+nw){
        dp[x][y][z]=dp[i][j][l]+nw;
        pre1[x][y][z]=Node{i,j,l};
    }
}
void solve2(){
    int lim=__builtin_sqrt(k)+1,mnlen=inf;
    For(cnt0,0,lim){
        For(i,1,cnt0) t[i]='0';
        For(i,1,n) t[i+cnt0]=s[i];
        int ans=0;
        For(i,1,n+cnt0)
            For(j,i,n+cnt0)
                ans+=calc(i,j);
        if(ans>k)
            break;
        For(i,cnt0+n,100)
            For(j,0,100)
                For(k,0,n-1)
                    dp[i][j][k]=-inf;
        dp[cnt0+n][cnt0][n-1]=0;
        Node nw=Node{-1,-1,-1};
        For(i,cnt0+n,100){
            For(j,0,100)
                For(l,0,n-1)
                    if(dp[i][j][l]==k-ans){
                        nw=Node{i,j,l};
                        break;
                    }
            if(nw.x!=-1) break;
            For(j,0,100)
                For(l,0,n-1)
                    if(dp[i][j][l]!=-inf){
                        if(dp[i][j][l]+j+l+1<=k-ans)
                            upd1(i+1,j+l+1,0,i,j,l,j+l+1);
                        int nxt=min(l+1,n-1);
                        if(dp[i][j][l]+j+nxt<=k-ans)
                            upd1(i+1,j,nxt,i,j,l,j+nxt);
                    }
        }
        if(nw.x==-1 || nw.x>=mnlen) continue;
        mnlen=nw.x;
        while(nw.x>cnt0+n){
            if(nw.z)
                t[nw.x]='1';
            else
                t[nw.x]='0';
            nw=pre1[nw.x][nw.y][nw.z];
        }
        For(i,1,mnlen) Ans[i]=t[i];
    }
    if(mnlen==inf){
        printf("Impossible\n");
        return;
    }
    // For(i,1,mnlen) t[i]=Ans[i];
    // assert(check(mnlen));
    For(i,1,mnlen) putchar(Ans[i]);
    putchar('\n');
}
void solve3(){
    int sz0=0;
    while(sz0<n && s[sz0+1]=='0') ++sz0;
    int lim=__builtin_sqrt(k)+1,mnlen=inf;
    For(cnt0,0,lim){
        For(i,1,cnt0) t[i]='0';
        For(i,1,n) t[i+cnt0]=s[i];
        int ans=0;
        For(i,1,n+cnt0)
            For(j,i,n+cnt0)
                ans+=calc(i,j);
        if(ans>k)
            break;
        For(i,cnt0+n,100)
            For(j,0,100)
                For(k,0,80)
                    dp[i][j][k]=-inf;
        dp[cnt0+n][cnt0][0]=0;
        Node nw=Node{-1,-1,-1};
        For(i,cnt0+n,100){
            For(j,0,100)
                For(l,0,80)
                    if(dp[i][j][l]==k-ans){
                        nw=Node{i,j,l};
                        break;
                    }
            if(nw.x!=-1) break;
            For(j,0,100)
                For(l,0,80)
                    if(dp[i][j][l]!=-inf){
                        if(dp[i][j][l]+j+l+1<=k-ans)
                            upd1(i+1,j,l+1,i,j,l,j+l+1);
                        if(l<=sz0 && dp[i][j][l]+j<=k-ans)
                            upd1(i+1,j,0,i,j,l,j);
                        if(l>sz0 && dp[i][j][l]+j+l-sz0<=k-ans)
                            upd1(i+1,j+l-sz0,0,i,j,l,j+l-sz0);
                    }
        }
        if(nw.x==-1 || nw.x>=mnlen) continue;
        mnlen=nw.x;
        while(nw.x>cnt0+n){
            if(nw.z)
                t[nw.x]='0';
            else
                t[nw.x]='1';
            nw=pre1[nw.x][nw.y][nw.z];
        }
        For(i,1,mnlen) Ans[i]=t[i];
    }
    if(mnlen==inf){
        printf("Impossible\n");
        return;
    }
    // For(i,1,mnlen) t[i]=Ans[i];
    // assert(check(mnlen));
    For(i,1,mnlen) putchar(Ans[i]);
    putchar('\n');
}
void solve(){
    n=read(),k=read();
    scanf("%s",s+1);
    if(tid<=3){
        mnlen=16;
        dfs0(0);
        if(mnlen==16){
            printf("Impossible\n");
            return;
        }
        // For(i,1,mnlen) t[i]=Ans[i];
        // assert(check(mnlen));
        For(i,1,mnlen) putchar(Ans[i]);
        putchar('\n');
        return;
    }
    if(4<=tid && tid<=6){
        solve1();
        return;
    }
    if(7<=tid && tid<=9){
        solve2();
        return;
    }
    if(10<=tid && tid<=12){
        if(s[n]=='0') solve1();
        else solve3();
        return;
    }
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    tid=read(),T=read();
    while(T--) solve();
    return 0;
}