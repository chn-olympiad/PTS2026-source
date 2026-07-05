#include<bits/stdc++.h>
using namespace std;
constexpr int N=205,K=3005;

int n,k,s[N],kmp[N],go[N][2],cnt[N][2],ans[K],vs[N];

inline bool judge(int m){
    static bitset<K> f[N+K][N][2];
    static bool vis[N+K][N][2];
    for(int i=0;i<=m;i++)for(int j=0;j<=n;j++)for(int t:{0,1})f[i][j][t].reset(),vis[i][j][t]=0;
    f[0][0][0].set(0);
    vis[0][0][0]=1;
    for(int i=1;i<=m;i++){
        for(int x=0;x<=n;x++){
            for(int t=0;t<2;t++)if(vis[i-1][x][t]){
                for(int o=0;o<2;o++){
                    int nx=go[x][o];
                    int val=cnt[x][o]*(m-i+1)+vs[nx];
                    if(val>k)continue;
                    int nt=t||nx==n;
                    f[i][nx][nt]|=f[i-1][x][t]<<val;
                    vis[i][nx][nt]=1;
                }
            }
        }
    }
    for(int x=0;x<=n;x++){
        if(f[m][x][1][k]){
            int p=x,q=k,ct=1;
            for(int i=m;i;i--){
                bool found=0;
                for(int x=0;x<=n&&!found;x++){
                    for(int t=0;t<2&&!found;t++)
                    for(int o=0;o<2&&!found;o++){
                        int nx=go[x][o];
                        int nt=t||nx==n;
                        if(nx!=p||nt!=ct)continue;
                        int val=cnt[x][o]*(m-i+1)+vs[nx];
                        if(q<val)continue;
                        if(f[i-1][x][t][q-val]){
                            p=x;
                            q-=val;
                            ct=t;
                            ans[i]=o;
                            found=1;
                        }
                    }
                }
                assert(found);
            }
            for(int i=1;i<=m;i++)printf("%d",ans[i]);
            puts("");
            return true;
        }
    }
    return false;
}

void solve(){
    scanf("%d%d",&n,&k);
    for(int i=1;i<=n;i++)scanf("%1d",s+i);
    s[n+1]=-1,vs[1]=1<n;
    for(int i=2;i<=n;i++){
        kmp[i]=kmp[i-1];
        while(kmp[i]&&s[i]!=s[kmp[i]+1])kmp[i]=kmp[kmp[i]];
        if(s[i]==s[kmp[i]+1])kmp[i]++;
        vs[i]=vs[kmp[i]]+(i<n);
    }
    for(int i=0;i<=n;i++){
        for(int x=0;x<2;x++){
            int&res=go[i][x]=i;
            while(res&&x!=s[res+1])res=kmp[res];
            if(x==s[res+1])res++;
            int&cnt=::cnt[i][x]=0;
            int p=i;
            while(p){
                if(x<s[p+1])cnt++;
                p=kmp[p];
            }
            if(x<s[1])cnt++;
        }
    }
    int sss=0,x=0;
    for(int i=1;i<=n;i++){
        sss+=cnt[x][s[i]]*(n-i+1);
        x=go[x][s[i]];
        sss+=vs[x];
    }
    if(sss>k){
        puts("Impossible");
        return;
    }
    if(sss==k){
        for(int i=1;i<=n;i++)printf("%d",s[i]);
        puts("");
        return;
    }
    int lim=n+k;
    // int lim=min(3200,(n+k)*10);
    for(int i=n;i<=lim;i++){
        if(judge(i)){
            assert(i<=n+k);
            return;
        }
    }
    puts("Impossible");
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int T; scanf("%*d%d",&T);
    while(T--)solve();
    return 0;
}