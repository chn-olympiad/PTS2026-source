#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int mod=998244353;
long long f[5003][5003];
int fa[5003];
int siz[5003];
long long lc[5003][5003];
long long gl[5003];
long long inv[10004],pre[10004],ny[10004],tmp[5003][5003];
vector<int>e[5003];
long long poww(long long a,long long x){
    long long b=1;
    while(x){
        if(x&1)b=(b*a)%mod;
        a=a*a%mod;
        x=x>>1;
    }return b;
}
void read(int &x){
    x=0;
    static char c;
    c=getchar();
    while(c<'0'||c>'9')c=getchar();
    while(c>='0'&&c<='9'){
        x=x*10+(c^48);
        c=getchar();
    }return ;
}
int n;
long long ans[5003];
void dfs1(int x){
    ans[x]=((1ll-gl[x]+ans[fa[x]])%mod+mod)%mod;
    for(auto y:e[x]){
        if(y==fa[x])continue;
        dfs1(y);
    }return ;
}
int son[5003];
void dfs(int x,int fat){
    fa[x]=fat;
    siz[x]=1;
    son[x]=0;
    bool b=0;
    for(auto y:e[x]){
        if(y==fat)continue;
        son[x]++;
        dfs(y,x);
        siz[x]+=siz[y];
        if(b==0){
            b=1;
            lc[x][0]=f[y][0];
            for(int i=1;i<=lc[x][0];i++)lc[x][i]=f[y][i];
        }else{
            for(int i=lc[x][0]+f[y][0];i>lc[x][0];i--)lc[x][i]=0;
            for(int i=lc[x][0];i>=1;i--){
                long long dq=lc[x][i];
                if(dq==0)continue;
                lc[x][i]=0;
                for(int j=1;j<=f[y][0];j++){
                    lc[x][i+j]+=dq*f[y][j]%mod;
                }
            }lc[x][0]+=f[y][0];
        }
    }
    if(son[x]==1){
        for(auto y:e[x]){
            if(y==fat)continue;
            gl[y]=1;
            f[x][0]=f[y][0]+1;
            for(int i=1;i<=f[y][0];i++){
                f[x][i+1]=f[y][i];
            }
        }
    }else
    for(auto y:e[x]){
        if(y==fat)continue;
        lc[y][0]=lc[x][0]-f[y][0];
        for(int i=1;i<=lc[x][0];i++){
            tmp[x][i]=lc[x][i];
        }
        long long nyy=poww(f[y][f[y][0]],mod-2);
        for(int i=lc[y][0];i>=1;i--){
            lc[y][i]=tmp[x][i+f[y][0]]*nyy%mod;
            for(int j=f[y][0]-1;j>=1;j--){
                tmp[x][i+j]=(tmp[x][i+j]-lc[y][i]*f[y][j]%mod+mod)%mod;
            }
        }for(int i=lc[y][0];i>=1;i--){
            for(int j=f[y][0];j>=1;j--){
                long long gll=lc[y][i]*f[y][j]%mod*(ny[i+j]*j%mod)%mod;
                gl[y]=(gl[y]+gll)%mod;
                f[x][j+1]=(gll+f[x][j+1])%mod;
            }
        }
    }
    if(siz[x]==1){
        f[x][1]=1;
        f[x][0]=1;
    }else{
        for(int i=siz[x];i>=1;i--){
            if(f[x][i]){f[x][0]=i;break;}
        }
    }
    // cout<<x<<"\n";
    // for(int i=1;i<=n;i++){
    //     cout<<f[x][i]<<" ";
    // }cout<<endl;
    return ;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;
    read(c);
    read(t);
    pre[0]=1;
    for(int i=1;i<=10000;i++){
        pre[i]=pre[i-1]*i%mod;
    }inv[10000]=poww(pre[10000],mod-2);
    for(int i=9999;i>=0;i--){
        inv[i]=inv[i+1]*(i+1ll)%mod;
    }for(int i=1;i<=10000;i++){
        ny[i]=inv[i]*pre[i-1]%mod;
    }
    while(t--){
        read(n);
        for(int i=1;i<n;i++){
            int u,v;
            read(u);
            read(v);
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs(1,0);
        ans[0]=0;
        gl[1]=1;
        dfs1(1);
        long long anss=0;
        for(int i=1;i<=n;i++){
            // cout<<i<<" "<<gl[i]<<" "<<ans[i]+mod<<"\n";
            anss+=ans[i];
        }anss=(anss%mod+mod)%mod;
        printf("%lld\n",anss);
        for(int i=n+1;i>=0;--i){
            e[i].clear();
        }memset(f,0,sizeof(f));
        memset(fa,0,sizeof(fa));
        memset(siz,0,sizeof(siz));
        memset(lc,0,sizeof(lc));
        memset(gl,0,sizeof(gl));
        memset(tmp,0,sizeof(tmp));
        /*
        
long long f[5003][5003];
int fa[5003];
int siz[5003];
long long lc[5003][5003];
long long gl[5003];
long long inv[10004],pre[10004],ny[10004],tmp[5003][5003];
        */
    }
    return 0;
}
//Win@2026SX_Day1#AK!
/*

0 1
6
1 2
1 3
2 4
2 5
4 6

0 1
5
1 2
1 3
2 4
2 5

0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/