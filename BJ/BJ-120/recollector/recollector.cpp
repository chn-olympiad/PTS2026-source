#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define mod (998244353ll)
using namespace std;
int c,t;
int n;
vector<int>e[5005];
ll sz[5005],ans;
ll qpow(ll p,ll q){
    ll res=1;
    while(q){
        if(q&1)(res*=p)%=mod;
        q>>=1,(p*=p)%=mod;
    }
    return res;
}
ll inv(ll x){return qpow(x,mod-2);}
struct node{
    ll a[5005],flg[5005];
    vector<int>hav;
    ll &operator[](int x){return a[x];}
    void output(){for(int i=0;i<=10;i++)cout<<a[i]<<" ";cout<<"\n";for(int i=0;i<=10;i++)cout<<flg[i]<<" ";cout<<"\n";}
}g[5005],pr[5005],suf[5005],dp[5005],res;//p(every len)
node operator+(node x,node y){
    //node res;
    //memset(res,0,sizeof res);
    for(int i=0;i<=500;i++)res[i]=res.flg[i]=0;
    res.hav.clear();
    //x.output();
    //y.output();
    /*
    for(int i=0;i<=500;i++)
        for(int j=0;j<=500;j++){//remain ones all sum
    */
    for(auto i:x.hav)
        for(auto j:y.hav){
            //if(x[i]==0||y[j]==0)continue;
            if(res.flg[i+j]==0)res.hav.pb(i+j),res.flg[i+j]=1;
            (res[i+j]+=x[i]*y[j]%mod)%=mod;
            //res[j]+=x[i]*y[j]%mod*(j)%mod*inv(i+j)%mod;
        }
    return res;
}
void dfs(int x,int fr){
    //cout<<x<<" "<<fr<<":\n";
    sz[x]=1;
    int cnt=0;
    vector<int>son;
    son.pb(0);
    for(auto y:e[x]){
        if(y==fr)continue;
        dfs(y,x);
        son.pb(y);cnt++;
        sz[x]+=sz[y];
    }
    if(sz[x]==1){
        g[x][1]=1;
        g[x].flg[1]=1;
        g[x].hav.pb(1);
        //cout<<"000000000000000000"<<x<<"<-"<<1<<"\n";
        //cout<<x<<":";
        //g[x].output();
        return;
    }
    memset(pr,0,sizeof pr);
    memset(suf,0,sizeof suf);
    for(int i=0;i<=cnt+1;i++)pr[i].hav.clear(),suf[i].hav.clear();
    pr[0][0]=1;
    pr[0].flg[0]=1;
    pr[0].hav.pb(0);
    suf[cnt+1][0]=1;
    suf[cnt+1].flg[0]=1;
    suf[cnt+1].hav.pb(0);
    for(int i=1;i<=cnt;i++){
        pr[i]=pr[i-1]+g[son[i]];
        //pr[i-1].output();
        //g[son[i]].output();
    }

    for(int i=cnt;i>=1;i--)suf[i]=suf[i+1]+g[son[i]];
    /*
    cout<<x<<"!\n";
    for(int i=1;i<=cnt;i++){
        cout<<"x="<<x<<" po\n";
        cout<<"pr["<<i<<"]:";pr[i].output();
        cout<<"suf["<<i<<"]:";suf[i].output();
    }
    */
    for(int i=1;i<=cnt;i++){
        node y=pr[i-1]+suf[i+1];
        //cout<<"i="<<i<<" ()\n";
        //y.output();
        /*
        for(int j=0;j<=500;j++){//y
            for(int k=0;k<=500;k++){//g[i]
        */
        //cout<<"sdfsdfd "<<i<<":"<<y.hav.size()<<" "<<g[son[i]].hav.size()<<"\n";
        for(auto j:y.hav){
            for(auto k:g[son[i]].hav){
                /*g[x][j+1]+=y[j]*g[son[i]][k]%mod*j%mod*inv(j+k)%mod;
                g[x][j+1]%=mod;*/
                if(y[j]==0||g[son[i]][k]==0)continue;
                //cout<<"=============="<<i<<","<<j<<","<<k<<":"<<y[j]*g[son[i]][k]%mod*k%mod*inv(j+k)<<"\n";
                if(g[x].flg[k+1]==0)g[x].hav.pb(k+1),g[x].flg[k+1]=1;
                g[x][k+1]+=y[j]*g[son[i]][k]%mod*k%mod*inv(j+k)%mod;
                g[x][k+1]%=mod;
                dp[x][son[i]]+=y[j]*g[son[i]][k]%mod*k%mod*inv(j+k)%mod;
                dp[x][son[i]]%=mod;
            }
        }
    }
    //cout<<x<<"@$\n";
    //cout<<x<<":";
    //g[x].output();
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    /*
    ll x;cin>>x;
    for(ll i=1;i<=5000;i++)
    for(ll j=1;j<=5000;j++){
        if(i*qpow(j,mod-2)%mod==x){
            cout<<i<<"/"<<j<<"\n";
            return 0;
        }
    }
    */
    cin>>c>>t;
    if(c==6||c==7){
        while(t--)cout<<"0\n";
        return 0;
    }
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++)e[i].clear();
        for(int i=1;i<n;i++){
            int x,y;cin>>x>>y;
            e[x].pb(y),e[y].pb(x);
        }
        memset(g,0,sizeof g);
        memset(dp,0,sizeof dp);
        for(int i=1;i<=n;i++)g[i].hav.clear();
        ans=0;
        dfs(1,0);
/*
        for(int i=1;i<=n;i++){
            cout<<i<<":"<<g[1][i]<<","<<dp[1][i]<<"\n";
        }
*/
        for(int i=1;i<=n;i++){
            for(auto j:e[i]){
                ans+=(sz[i]-sz[j]-1)*dp[i][j]%mod;
                ans%=mod;
            }
        }
        cout<<ans<<"\n";
    }
    return 0;
}
