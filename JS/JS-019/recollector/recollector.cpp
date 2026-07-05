#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;
vector<int>g[5003];
int dc[5003];
int siz[5003];
vector<int>drp[5003];
int inv[5003];
int prob[5003];
int ans=0;
vector<int>merge(vector<int>&a,vector<int>&b){
    vector<int>res(a.size()+b.size()-1);
    for(int i=0;i<a.size();i++){
        for(int j=0;j<b.size();j++){
            (res[i+j]+=a[i]*b[j])%=mod;;
        }
    }
    return res;
}
void dfs(int now,int fa){
    prob[now]=0;
    siz[now]=1;
    dc[now]=1;
    vector<int>chi;
    for(auto x:g[now])if(x!=fa){
        chi.push_back(x);
        dfs(x,now);
        dc[now]=max(dc[now],dc[x]);
        siz[now]+=siz[x];
    }
    sort(chi.begin(),chi.end(),[&](int a,int b){
        return drp[a].size()>drp[b].size();
    });
    dc[now]++;
    drp[now].clear();
    drp[now].resize(dc[now]+1);
    if(!chi.size()){
        drp[now][1]=1;
        return;
    }
    vector<vector<int>>dp;
    dp.push_back({1});
    function<void(int,int)>solve=[&](int l,int r){
        // cerr<<l<<'|'<<r<<'\n';
        // for(auto x:dp.back()){
        //     cerr<<x<<' ';
        // }
        // cerr<<'\n';
        if(l+1==r){
            for(int i=0;i<dp.back().size();i++){
                for(int j=0;j<drp[chi[l]].size();j++){
                    int pc=dp.back()[i]*drp[chi[l]][j]%mod*inv[i+j]%mod*j%mod;
                    // cerr<<dp.back()[i]<<' '<<drp[chi[l]][j]<<' '<<inv[i+j]<<' '<<j<<' '<<pc<<'\n';
                    (drp[now][j+1]+=pc)%=mod;
                    (prob[chi[l]]+=pc)%=mod;
                }
            }
            return;
        }
        int totsiz=0;
        for(int i=l;i<r;i++)totsiz+=drp[chi[i]].size();
        int mid=(l+r)>>1;;
        int fsiz=0;
        for(int i=l;i<r;i++){
            fsiz+=drp[chi[i]].size();
            if(2*fsiz>=totsiz){
                mid=i+1;
                break;
            }
        }
        auto c=dp.back();
        for(int i=l;i<mid;i++){
            c=merge(c,drp[chi[i]]);
        }
        dp.push_back(c);
        solve(mid,r);
        dp.pop_back();c=dp.back();
        for(int i=mid;i<r;i++){
            c=merge(c,drp[chi[i]]);
        }
        dp.push_back(c);
        solve(l,mid);
        dp.pop_back();
    };
    solve(0,chi.size());
    // cerr<<now<<'\n';
    // for(int i=1;i<=dc[now];i++){
    //     cerr<<now<<' '<<drp[now][i]<<'\n';
    // }

}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    inv[1]=1;
    for(int i=2;i<=5000;i++){
        inv[i]=(mod-mod/i)*inv[mod%i]%mod;
    }
    int c,t;
    cin>>c>>t;
    while(t--){
        int n;
        cin>>n;
        for(int i=1;i<=n;i++)g[i].clear();
        for(int i=1;i<n;i++){
            int a,b;
            cin>>a>>b;
            g[a].push_back(b);
            g[b].push_back(a);
        }
        dfs(1,0);
        int ans=0;
        for(int i=2;i<=n;i++){
            ans+=(mod+1-prob[i])*siz[i]%mod;
            ans%=mod;
        }
        // cerr<<ans<<'\n';
        cout<<ans<<'\n';
    }
    return 0;
}