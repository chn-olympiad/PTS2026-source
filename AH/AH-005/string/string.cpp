#include<bits/stdc++.h>
using namespace std;
namespace sub1{
    const int Maxn=55,Maxk=505,INF=1e9;
    int dp[2][Maxk][Maxk][Maxn],pre[2][Maxk][Maxk][Maxn],n,k,nxt[Maxn],cnt[Maxn];
    int nh[2][Maxn],nct[2][Maxn];
    char st[Maxn];
    void dfs(int w,int i,int j,int c){
        if (w==0&&i==0&&j==0&&c==0) return ;
        int npre=pre[w][i][j][c];int nw=npre&1,id=(npre&2)>>1;npre>>=2;
        dfs(nw,i-cnt[c]-j,j-nct[id][npre],npre);
        putchar(id^48);
    }
    void work(){
        scanf("%d%d%s",&n,&k,st+1);
        for(int i=2,h=0;i<=n;++i){
            while(h&&st[h+1]!=st[i]) h=nxt[h];
            if (st[h+1]==st[i]) ++h;
            nxt[i]=h;
        }
        for(int i=1;i<=n;++i) cnt[i]=cnt[nxt[i]]+1;
        for(int c=0;c<=n;++c){
            int h=c,ct=(st[1]=='1');while(h&&st[h+1]!='0') h=nxt[h];
            for(int tmp=c;tmp;tmp=nxt[tmp]) if (st[tmp+1]!='0') ++ct;
            if (st[h+1]=='0') ++h;
            if (h==n){nh[0][c]=h;nct[0][c]=ct;}
            else{nh[0][c]=h;nct[0][c]=ct;}

            h=c;while(h&&st[h+1]!='1') h=nxt[h];
            if (st[h+1]=='1') ++h;
            if (h==n){nh[1][c]=h;nct[1][c]=0;}
            else{nh[1][c]=h;nct[1][c]=0;}
        }
        for(int w=0;w<2;++w) for(int i=0;i<=k;++i) for(int j=0;j<=k;++j) for(int c=0;c<=n;++c) dp[w][i][j][c]=INF;
        dp[0][0][0][0]=0;
        for(int w=0;w<2;++w) for(int i=0;i<=k;++i) for(int j=0;j+i<=k;++j) for(int c=n;~c;--c){
            int val=dp[w][i][j][c]+1;if (val>=INF) continue;
            int h=nh[0][c],ct=nct[0][c];
            if (h==n){
                h=nxt[h];
                if (i+j+cnt[h]+ct<=k){
                    if (dp[1][i+j+cnt[h]+ct][j+ct][h]>val){
                        dp[1][i+j+cnt[h]+ct][j+ct][h]=val;
                        pre[1][i+j+cnt[h]+ct][j+ct][h]=c<<2|w;
                    }
                }
            }
            else{
                if (i+j+cnt[h]+ct<=k){
                    if (dp[w][i+j+cnt[h]+ct][j+ct][h]>val){
                        dp[w][i+j+cnt[h]+ct][j+ct][h]=val;
                        pre[w][i+j+cnt[h]+ct][j+ct][h]=c<<2|w;
                    }
                }
            }

            h=nh[1][c],ct=nct[1][c];
            if (h==n){
                h=nxt[h];
                if (i+j+cnt[h]<=k){
                    if (dp[1][i+j+cnt[h]][j][h]>val){
                        dp[1][i+j+cnt[h]][j][h]=val;
                        pre[1][i+j+cnt[h]][j][h]=c<<2|w|2;
                    }
                }
            }
            else{
                if (i+j+cnt[h]<=k){
                    if (dp[w][i+j+cnt[h]][j][h]>val){
                        dp[w][i+j+cnt[h]][j][h]=val;
                        pre[w][i+j+cnt[h]][j][h]=c<<2|w|2;
                    }
                }
            }
        }
        int ans=INF;
        for(int j=0;j<=k;++j) for(int c=0;c<=n;++c) ans=min(ans,dp[1][k][j][c]);
        if (ans==INF) printf("Impossible\n");
        else{
            for(int j=0;j<=k;++j) for(int c=0;c<=n;++c) if (ans==dp[1][k][j][c]){
                dfs(1,k,j,c);putchar(10);return ;
            }
        }
    }
}
namespace sub2{
    const int Maxn=205,Maxk=3005,INF=1e9;
    int dp[2][Maxk][105][Maxn],pre[2][Maxk][105][Maxn],n,k,nxt[Maxn],cnt[Maxn];
    int nh[2][Maxn],nct[2][Maxn];
    char st[Maxn];
    void dfs(int w,int i,int j,int c){
        if (w==0&&i==0&&j==0&&c==0) return ;
        int npre=pre[w][i][j][c];int nw=npre&1,id=(npre&2)>>1;npre>>=2;
        dfs(nw,i-cnt[c]-j,j-nct[id][npre],npre);
        putchar(id^48);
    }
    void work(){
        scanf("%d%d%s",&n,&k,st+1);
        for(int i=2,h=0;i<=n;++i){
            while(h&&st[h+1]!=st[i]) h=nxt[h];
            if (st[h+1]==st[i]) ++h;
            nxt[i]=h;
        }
        for(int i=1;i<=n;++i) cnt[i]=cnt[nxt[i]]+1;
        for(int c=0;c<=n;++c){
            int h=c,ct=(st[1]=='1');while(h&&st[h+1]!='0') h=nxt[h];
            for(int tmp=c;tmp;tmp=nxt[tmp]) if (st[tmp+1]!='0') ++ct;
            if (st[h+1]=='0') ++h;
            if (h==n){nh[0][c]=h;nct[0][c]=ct;}
            else{nh[0][c]=h;nct[0][c]=ct;}

            h=c;while(h&&st[h+1]!='1') h=nxt[h];
            if (st[h+1]=='1') ++h;
            if (h==n){nh[1][c]=h;nct[1][c]=0;}
            else{nh[1][c]=h;nct[1][c]=0;}
        }
        for(int w=0;w<2;++w) for(int i=0;i<=k;++i) for(int j=0;j<=100;++j) for(int c=0;c<=n;++c) dp[w][i][j][c]=INF;
        dp[0][0][0][0]=0;
        for(int w=0;w<2;++w) for(int i=0;i<=k;++i) for(int j=0;j+i<=k&&j<=100;++j) for(int c=n;~c;--c){
            int val=dp[w][i][j][c]+1;if (val>=INF) continue;
            int h=nh[0][c],ct=nct[0][c];
            if (h==n){
                h=nxt[h];
                if (i+j+cnt[h]+ct<=k&&j+ct<=100){
                    if (dp[1][i+j+cnt[h]+ct][j+ct][h]>val){
                        dp[1][i+j+cnt[h]+ct][j+ct][h]=val;
                        pre[1][i+j+cnt[h]+ct][j+ct][h]=c<<2|w;
                    }
                }
            }
            else{
                if (i+j+cnt[h]+ct<=k&&j+ct<=100){
                    if (dp[w][i+j+cnt[h]+ct][j+ct][h]>val){
                        dp[w][i+j+cnt[h]+ct][j+ct][h]=val;
                        pre[w][i+j+cnt[h]+ct][j+ct][h]=c<<2|w;
                    }
                }
            }

            h=nh[1][c],ct=nct[1][c];
            if (h==n){
                h=nxt[h];
                if (i+j+cnt[h]<=k){
                    if (dp[1][i+j+cnt[h]][j][h]>val){
                        dp[1][i+j+cnt[h]][j][h]=val;
                        pre[1][i+j+cnt[h]][j][h]=c<<2|w|2;
                    }
                }
            }
            else{
                if (i+j+cnt[h]<=k){
                    if (dp[w][i+j+cnt[h]][j][h]>val){
                        dp[w][i+j+cnt[h]][j][h]=val;
                        pre[w][i+j+cnt[h]][j][h]=c<<2|w|2;
                    }
                }
            }
        }
        int ans=INF;
        for(int j=0;j<=100;++j) for(int c=0;c<=n;++c) ans=min(ans,dp[1][k][j][c]);
        if (ans==INF) printf("Impossible\n");
        else{
            for(int j=0;j<=100;++j) for(int c=0;c<=n;++c) if (ans==dp[1][k][j][c]){
                dfs(1,k,j,c);putchar(10);return ;
            }
        }
    }
}
namespace sub3{
    const int Maxn=205;
    char st[Maxn];int n,k,now;
    int calc(int k){
        if (k<0) return 1e9;
        int now=0,ans=0;
        while(now!=k){
            int i=1;
            while(now+(i+1)*(i+2)/2<=k) ++i;
            i=min(i,n-1);
            ans+=i+1;now+=i*(i+1)/2;
        }
        return ans;
    }
    void work(){
        scanf("%d%d%s",&n,&k,st+1);now=0;
        for(int i=1;i<n;++i) now+=i;
        now+=n-1;if (now>k){printf("Impossible\n");return ;}
        if (n==1){
            if (now==k){printf("0\n");return ;}
            else{printf("Impossible\n");return ;}
        }
        for(int i=1;i<=n;++i) putchar('0');
        while(now+2*(n-1)<=k){putchar('0');now+=n-1;}
        int res1=calc(k-now),res2=calc(k-now-(n-1))+1;
        if (res2<res1){putchar('0');now+=n-1;}
        while(now!=k){
            int i=1;
            while(now+(i+1)*(i+2)/2<=k) ++i;
            putchar('1');now+=i*(i+1)/2;
            while(i--) putchar('0');
        }
        putchar(10);
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int cid,t;scanf("%d%d",&cid,&t);
    while(t--){
        if (cid<=3||(13<=cid&&cid<=15)) sub1::work();
        else if (cid<=6) sub3::work();
        else sub2::work();
    }
    return 0;
}