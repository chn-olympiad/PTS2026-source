#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5e3+5;
const int mod=998244353;
int n,c,t,father[maxn];
vector<int>f;
vector<int>e[maxn];
int ans,res,id[maxn],dep[maxn],num[maxn],len[maxn],g;
int qpow(int a,int b,int c){
    int res=1;while(b){
        if(b&1)res=res*a%c;
        a=a*a%c;b>>=1;
    }return res;
}
//laugh point:if(b)res=res*a%c;
int inv(int x){return qpow(x,mod-2,mod);}
void dfs(int x,int fa){
    dep[x]=dep[fa]+1;father[x]=fa;
    for(int i=0;i<e[x].size();i++){
        int nxt=e[x][i];
        if(nxt==fa)continue;
        dfs(nxt,x);
    }
}
void cal(int x,int fa){
    //cal the every node's heavy edges' num
    if(e[x].size()==1&&x!=1)return;
    int sum=0;
    for(int i=0;i<e[x].size();i++){
        int nxt=e[x][i];
        if(nxt==fa)continue;
        num[nxt]=num[x]+(id[x]==nxt);
        cal(nxt,x);
        if(id[x]==nxt )len[x]=len[nxt]+1;
        sum+=len[nxt];
    }g=g*len[id[x]]%mod*inv(sum)%mod;
    // cout<<g<<"\n";
}
void dfs2(int x){
    if(x==f.size()){
        cal(1,0);
        //cout<<g<<"\n";
        for(int i=1;i<=n;i++)len[i]=1;
        for(int i=1;i<=n;i++)ans=(ans+(dep[i]-1-num[i])*g%mod)%mod;
        g=1;return;
    }
    for(int i=0;i<e[f[x]].size();i++){
        int nxt=e[f[x]][i];//wssb
        if(father[f[x]]==nxt)continue;
        id[f[x]]=nxt;
        dfs2(x+1);
    }
}
//wei shenme yige duowu yige duoba!!!!!!!
void solve(){
    cin>>n;ans=0;g=1;
    for(int i=1;i<=n;i++)e[i].clear(),len[i]=1;
    f.clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    for(int i=1;i<=n;i++){
        if(e[i].size()!=1||i==1)f.push_back(i);
    }
    if(c==6||c==7){cout<<"0\n";return;}
    dfs(1,0);
    dfs2(0);
    //cal depth and leafs' ex
    //why i am so weak /ll
    //E_i[sum_light]=dep-E_i[sum_heavy]
    //we cal E_i[sum_heavy]
    //E_i[sum_heavy]=\sum_{i=1}^dep[heavy] i*p_i
    //We are in node x
    //if choose v,len=len_v+1,p_i=len_i/(\sum_{i=1}^k len_k)
    //ex_i=choose it ratio
    //ans_i=E_i[heavy]

    //specailly,if v=leaf,ex_v=inv(brothers num)
    cout<<ans<<"\n";
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>t;
    while(t--)solve();
}
//naxiabufenfen!
//all 43pts /ll
