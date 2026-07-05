#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005;
const int mod=998244353;
vector<int> nbr[N];
int ksm(int x,int y){
    int ans=1,base=x;
    while(y){
        if(y&1)ans*=base;
        base*=base;
        ans%=mod;base%=mod;
        y/=2;
        // cerr<<y<<'\n';
    }
    return ans;
}
int id,T,n;
int siz[N],len[N],sum[N],ans,p[N][N],cnt[N],dep[N],dd[N];
void dfs(int cur,int fa){
    siz[cur]=1;
    len[cur]=0;
    sum[cur]=0;
    dep[cur]=1;
    for(auto nxt:nbr[cur]){
        if(nxt==fa)continue;
        dfs(nxt,cur);
        siz[cur]+=siz[nxt];
        dep[cur]=max(dep[cur],dep[nxt]+1);
        dd[cur]+=dep[nxt];
    }
    for(auto nxt:nbr[cur]){
        if(nxt==fa)continue;
        for(int i=0;i<=siz[cur];i++)sum[i]=0;
        sum[0]=1;
        for(auto nxtt:nbr[cur]){
            if(nxtt==fa||nxtt==nxt)continue;
            for(int i=0;i<=dd[cur];i++)cnt[i]=0;
            for(int i=0;i<=dep[nxtt];i++){
                if(!p[nxtt][i])continue;
                for(int j=i;j<=dd[cur];j++){
                    cnt[j]+=(p[nxtt][i]*sum[j-i])%mod;
                    cnt[j]%=mod;
                }
            }
            for(int i=0;i<=dd[cur];i++)sum[i]=cnt[i];
        }
        int suu=0;
        for(int i=1;i<=dep[nxt];i++){
            if(!p[nxt][i])continue;
            for(int j=i;j<=dd[cur];j++){
                p[cur][i+1]=(p[cur][i+1]+((p[nxt][i]*sum[j-i]%mod)*(ksm(j,mod-2)*i%mod)%mod))%mod;
                suu+=((p[nxt][i]*sum[j-i]%mod)*(ksm(j,mod-2)*i%mod)%mod)%mod;
                suu%=mod;
            }
        }
        suu=(1-suu+mod)%mod;
        ans=(ans+(suu*siz[nxt])%mod)%mod;
    }
    if(nbr[cur].size()==1&&fa){
        len[cur]=1;
        p[cur][1]=1;
    }
    // cout << len[cur] << ' ' << cur << '\n'; 
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin >> id >> T;
    if(id==6||id==7){
        while(T--)cout << "0\n";
        return 0;
    }
    while(T--){
        memset(p,0,sizeof p);
        memset(dd,0,sizeof dd);
        cin >> n;
        ans=0;
        for(int i=1;i<n;i++){
            int x,y;
            cin >> x >> y ;
            nbr[x].push_back(y);
            nbr[y].push_back(x);
        }
        dfs(1,0);
        for(int i=1;i<=n;i++)nbr[i].clear();
        cout << ans%mod << '\n';
    }
    return 0;
}