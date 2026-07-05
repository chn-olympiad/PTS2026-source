#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,T,n,tot;
int f[5010][5010],ans,fn[5010],maxx[5010];
int f2[5010][5010];
vector<int>g[5010];
int a1,a2;
int siz[5010];
int inv[5010];
int pp(int x,int y){
    int res=1;
    while(y){
        if(y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
void dfs(int x,int fa){
    siz[x]=1;
    if(x!=1&&g[x].size()==1){
        f[x][1]=1;
        maxx[x]=1;
        f2[x][1]=1;
        return;
    }
    f[x][0]=1;
    int sum=0;
    for(int y:g[x]){
        if(y==fa) continue;
        dfs(y,x);
        maxx[x]=max(maxx[x],maxx[y]);
        sum+=maxx[y];
        siz[x]+=siz[y];
        for(int i=siz[x]-1;i>=1;i--){
            f[x][i]=0;
            for(int j=min(i,maxx[y]);j>=max(1ll,i-(sum-maxx[y]));j--){
                f[x][i]+=f2[y][j]*f[x][i-j]%mod;
                tot++;
                //cerr<<x<<" "<<y<<" "<<i<<" "<<j<<" "<<f[x][i]<<" "<<f2[y][j]<<"zzzzz\n";
            }
            f[x][i]%=mod;
        }
        f[x][0]=0;
    }
    maxx[x]++;
    for(int y:g[x]){
        if(y==fa) continue;
        int num=pp(f2[y][maxx[y]],mod-2);
        for(int i=sum;i>=maxx[y];i--){
            int p=f[x][i];
            //cerr<<x<<" "<<i<<" "<<p<<"ffff\n";
            for(int j=min(i,maxx[y]);j>=max(1ll,i-(sum-maxx[y]));j--){
                p+=mod-fn[i-j]*f2[y][j]%mod;
                tot++;
            }
            p%=mod;
            fn[i-maxx[y]]=p*num%mod;
            //cerr<<x<<" "<<y<<" "<<i<<" "<<f[x][i]<<"bbbbb\n";
            if(i>sum-maxx[y]) continue;
            for(int j=1;j<=maxx[y];j++){
                ans+=i*inv[i+j]%mod*fn[i]%mod*f2[y][j]%mod*siz[y]%mod;
                //cerr<<ans<<" "<<i<<" "<<fn[i]<<" "<<y<<" "<<siz[y]<<"ccccc1\n";
                f2[x][j]+=j*inv[i+j]%mod*fn[i]%mod*f2[y][j]%mod;
                tot++;
                // if(x==2){
                //     cerr<<x<<" "<<i<<" "<<j<<" "<<f2[x][2]<<'\n';
                // }
            }
            ans%=mod;
        }
        for(int i=0;i<min(maxx[y],sum-maxx[y]+1);i++){
            for(int j=1;j<=maxx[y];j++){
                //cerr<<ans<<"ssss\n";
                ans+=i*inv[i+j]%mod*fn[i]%mod*f2[y][j]%mod*siz[y]%mod;
                //cerr<<ans<<" "<<i*inv[i+j]%mod*fn[i]%mod*f2[y][j]%mod*siz[y]%mod<<" "<<i<<" "<<fn[i]<<" "<<y<<" "<<siz[y]<<" "<<f2[y][j]<<" "<<j<<"ccccc2\n";
                f2[x][j]+=j*inv[i+j]%mod*fn[i]%mod*f2[y][j]%mod;
                tot++;
                // if(x==2){
                //     cerr<<x<<" "<<i<<" "<<j<<" "<<f2[x][2]<<'\n';
                // }
            }
            ans%=mod;
        }
        // for(int i=0;i<=3;i++){
        //     cerr<<x<<" "<<y<<" "<<i<<" "<<fn[i]<<" "<<f[x][i]<<"nnnn\n";
        // }
        for(int i=sum-maxx[y];i>=0;i--){
            fn[i]=0;
        }
    }
    //cerr<<x<<" "<<f2[x][2]<<"dadfs\n";
    for(int i=siz[x]-1;i>0;i--){
        f2[x][i]%=mod;
        f2[x][i+1]=f2[x][i];
        //cerr<<x<<" "<<i<<" "<<f2[x][i]<<"tttt\n";
    }
    f2[x][1]=0;
    //cerr<<x<<" "<<f2[x][3]<<"dadfs\n";
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>T;
    for(int i=1;i<=5005;i++) inv[i]=pp(i,mod-2);
    while(T--){
        //cerr<<pp(3,mod-2)<<" "<<2*pp(3,mod-2)<<"aaaa\n";
        tot=0;
        for(int i=0;i<=n;i++){
            maxx[i]=0;
            for(int j=0;j<=n;j++){
                f2[i][j]=f[i][j]=0;
            }
            g[i].clear();
            siz[i]=0;
            fn[i]=0;
        }
        cin>>n;
        int cnt=0;
        ans=0;
        bool fl=1;
        for(int i=1;i<n;i++){
            cin>>a1>>a2;
            fl&=(a1==1||a2==1);
            g[a1].push_back(a2);
            g[a2].push_back(a1);
        }
        if(fl){
            cout<<n-2<<'\n';
            continue;
        }
        dfs(1,0);
        ans%=mod;
        cout<<ans<<'\n';
        //cerr<<tot<<'\n';
    }
}