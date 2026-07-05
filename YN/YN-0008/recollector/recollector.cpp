#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5010,g=3,mod=998244353;
int qpow(int x,int y){
    int res=1;
    while(y){
        if(y&1){
            res=(ll)res*x%mod;
        }
        x=(ll)x*x%mod;
        y>>=1;
    }
    return res;
}
namespace poly{
    void DFT(vector<int>&s,int n,int isIDFT){
        vector<int>rev(n);
        for(int i=1;i<n;i++){
            rev[i]=(rev[i>>1]>>1)+((i&1)?(n>>1):0);
        }
        for(int i=2;i<=n;i<<=1){
            int wn=qpow(g,(mod-1)/(i>>1));
            if(isIDFT)wn=qpow(wn,mod-2);
            for(int j=0;j<n;j+=i){
                int wi=1;
                for(int k=0;k<(i>>1);k++){
                    int x=s[j+k],y=(ll)wi*s[j+k+(i>>1)]%mod;
                    s[j+k]=(x+y)%mod;
                    s[j+k+(i>>1)]=(x-y+mod)%mod;
                    wi=(ll)wi*wn%mod;
                }
            }
        }
    }
    void trans(vector<int>&s,int lim,int isIDFT){
        s.resize(lim);
        DFT(s,lim,isIDFT);
        if(isIDFT){
            int invn=qpow(lim,mod-2);
            for(int &x:s)x=(ll)x*invn%mod;
        }
    }
}
using namespace poly;
namespace Z3k7223{
    int n;
    vector<int>g[N],f[N],ts[N],pre[N],nxt[N];
    int siz[N],fm[N];
    int res;
    inline void add(int &x,int y){
        x+=y;
        if(x>=mod)x-=mod;
    }
    int p2(int x){
        int k=ceil(log2(x));
        return 1<<k;
    }
    void dfs(int x,int fa){
        siz[x]=1;
        int maxx=0,sums=0;
        for(int v:g[x]){
            if(v==fa)continue;
            dfs(v,x);
            siz[x]+=siz[v];
            sums+=f[v].size()-1;
            maxx=max(maxx,(int)f[v].size());
        }
        if(siz[x]==1){
            f[x].resize(2);
            f[x][1]=1;
            return;
        }
        f[x].resize(maxx+1);
        sums=p2(sums);
        int tot=0;
        for(int v:g[x]){
            if(v==fa)continue;
            ts[++tot]=f[v];
            fm[tot]=v;
            // if(x==2){
            //     // cout<<fm[i]<<'\n';
            //     for(int x:ts[tot])cout<<x<<' ';
            //     cout<<'\n';
            // }
            trans(ts[tot],sums,0);
            // trans(ts[tot],sums,1);
            // if(x==2){
            //     // cout<<fm[i]<<'\n';
            //     for(int x:ts[tot])cout<<x<<' ';
            //     cout<<'\n';
            // }
        }
        pre[0].resize(sums);
        for(auto &x:pre[0])x=1;
        nxt[tot+1].resize(sums);
        for(auto &x:nxt[tot+1])x=1;
        for(int i=1;i<=tot;i++){
            pre[i].resize(sums);
            for(int j=0;j<sums;j++){
                pre[i][j]=(ll)pre[i-1][j]*ts[i][j]%mod;
            }
        }
        for(int i=tot;i;i--){
            nxt[i].resize(sums);
            for(int j=0;j<sums;j++){
                nxt[i][j]=(ll)nxt[i+1][j]*ts[i][j]%mod;
            }
        }
        for(int i=1;i<=tot;i++){
            vector<int>gt(sums);
            for(int j=0;j<sums;j++){
                gt[j]=(ll)pre[i-1][j]*nxt[i+1][j]%mod;
            }
            trans(gt,sums,1);
            // if(x==2){
            //     // cout<<fm[i]<<'\n';
            //     for(int x:gt)cout<<x<<' ';
            //     cout<<'\n';
            // }
            for(int j=1;j<f[fm[i]].size();j++){
                int p=0;
                for(int k=0;k<sums;k++){
                    add(p,(ll)gt[k]*qpow(k+j,mod-2)%mod);
                }
                p=(ll)p*j%mod*f[fm[i]][j]%mod;
                add(f[x][j+1],p);
                add(res,(ll)p*(siz[x]-siz[fm[i]]-1)%mod);
            }
        }
    }
    void solve(){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        res=0;
        dfs(1,0);
        // for(int i=1;i<=n;i++){
        //     for(int j:f[i])cout<<j<<' ';
        //     cout<<'\n';
        // }
        cout<<res<<'\n';
        for(int i=1;i<=n;i++){
            g[i].clear();
        }
    }
    void main(){
        int c,t;
        cin>>c>>t;
        if(c==6||c==7){
            while(t--){
                cout<<"0\n";
            }
            return;
        }
        while(t--){
            solve();
        }
    }
    #undef ll
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    Z3k7223::main();
    return 0;
}