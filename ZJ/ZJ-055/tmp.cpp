#include<bits/stdc++.h>
using namespace std;
const int P=998244353;
int tp,T,n,ans,d[5005];vector<int>q[5005];
int f[5005][5005],g[5005][2],h[5005][2],pre[5005][5005],suf[5005][5005],siz[5005],inv[5005],s1[5005],s2[5005];
int ksm(int x,int y){
    int ans=1;for(;y;y>>=1,x=1ll*x*x%P)if(y&1)ans=1ll*ans*x%P;
    return ans;
}
void add(int &x,int y){x=(x+y>=P)?x+y-P:x+y;}
bool cmp(int x,int y){
    return d[x]<d[y];
}
void dfs(int x,int fa){
    d[x]=siz[x]=1;for(auto v:q[x])if(v!=fa)dfs(v,x),d[x]=max(d[x],d[v]+1),siz[x]+=siz[v];
    if(siz[x]==1)return void(f[x][1]=1);
    sort(q[x].begin(),q[x].end(),cmp);
    vector<int>tmp;tmp.resize(q[x].size());
    int l=0,r=(int)tmp.size()-1;
    for(int i=0;i<(int)q[x].size();i++){
        if(!(i&1))tmp[l++]=q[x][i];
        else tmp[r--]=q[x][i];
    }
    q[x]=tmp;tmp.clear();
    g[0][0]=1;int now=0;
    for(auto v:q[x])if(v!=fa){
        for(int i=0;i<=now;i++)for(int j=0;j<2;j++)h[i][j]=g[i][j],g[i][j]=0;
        for(int i=0;i<=now;i++){
            for(int j=1;j<=d[v];j++)if(f[v][j]){
                add(g[i+j][0],1ll*h[i][0]*f[v][j]%P);
                add(g[i+j][1],1ll*h[i][1]*f[v][j]%P);
                add(g[i+j][1],1ll*j*h[i][0]%P*(siz[x]-1-siz[v])%P*f[v][j]%P);
            }
        }
        now+=d[v];
    }
    now=0;pre[0][0]=1;
    for(int t=1;t<=q[x].size();t++){
        int v=q[x][t-1];
        if(v==fa){
            s1[t]=s1[t-1];
            for(int i=0;i<=now;i++)pre[t][i]=pre[t-1][i];
            continue;
        }
        s1[t]=s1[t-1]+d[v];
        for(int i=0;i<=s1[t];i++)pre[t][i]=0;
        for(int i=0;i<=now;i++)if(pre[t-1][i]){
            for(int j=1;j<=d[v];j++)if(f[v][j]){
                add(pre[t][i+j],1ll*pre[t-1][i]*f[v][j]%P);
            }
        }
        now+=d[v];
        //for(int i=0;i<=now;i++)cout<<"pre:"<<x<<" "<<t<<" "<<i<<" "<<pre[t][i]<<endl;
    }
    suf[q[x].size()+1][0]=1,s2[q[x].size()+1]=0;now=0;
    for(int t=q[x].size();t>=1;t--){
        int v=q[x][t-1];
        if(v==fa){
            s2[t]=s2[t+1];
            for(int i=0;i<=now;i++)suf[t][i]=suf[t+1][i];
            continue;
        }
        s2[t]=s2[t+1]+d[v];
        for(int i=0;i<=s2[t];i++)suf[t][i]=0;
        for(int i=0;i<=now;i++)if(suf[t+1][i]){
            for(int j=1;j<=d[v];j++)if(f[v][j]){
                add(suf[t][i+j],1ll*suf[t+1][i]*f[v][j]%P);
            }
        }
        now+=d[v];
        //for(int i=0;i<=now;i++)cout<<"suf:"<<x<<" "<<t<<" "<<i<<" "<<suf[t][i]<<endl;
    }
    for(int i=0;i<=now;i++){
        if(g[i][1])add(ans,1ll*g[i][1]*inv[i]%P),g[i][1]=0;
    }
    //cout<<"ans: "<<ans<<endl;
    //for(int i=0;i<=now;i++)cout<<"test: "<<x<<" "<<i<<" "<<g[i][0]<<endl;
    for(int t=1;t<=q[x].size();t++){
        int v=q[x][t-1];if(v==fa)continue;
        vector<pair<int,int> >tmp1,tmp2,tmp3;
        for(int i=0;i<=s1[t-1];i++)if(pre[t-1][i])tmp1.emplace_back(make_pair(i,pre[t-1][i]));
        for(int i=0;i<=s2[t+1];i++)if(suf[t+1][i])tmp2.emplace_back(make_pair(i,suf[t+1][i]));
        for(int i=0;i<=d[v];i++)if(f[v][i])tmp3.emplace_back(make_pair(i,f[v][i]));
        for(auto i:tmp1){
            for(auto j:tmp2){
                for(auto k:tmp3){
                    add(f[x][k.first+1],1ll*i.second*j.second%P*k.second%P*k.first%P*inv[i.first+j.first+k.first]%P);
                }
            }
        }
    }
    for(int i=0;i<=now;i++)g[i][0]=0;
    //for(int i=1;i<=d[x];i++)cout<<x<<" "<<i<<" "<<f[x][i]<<endl;
}
void Clear(){
    for(int i=1;i<=n;i++){
        q[i].clear();
        for(int j=0;j<=siz[i];j++)f[i][j]=0;
    }
}
bool check(){
    int mx=0;
    for(int i=1;i<=n;i++)mx=max(mx,(int)q[i].size());
    return mx==n-1;
}
void solve(){
    cin>>n;for(int i=1,u,v;i<n;i++)cin>>u>>v,q[u].emplace_back(v),q[v].emplace_back(u);
    if(check())return cout<<n-2<<'\n',void();
    for(int i=1;i<=n;i++)inv[i]=ksm(i,P-2);
    ans=0,dfs(1,0);cout<<ans<<endl;Clear();//exit(0);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>tp>>T;while(T--)solve();
}
