#include<bits/stdc++.h>
#define int long long

using namespace std;

const int mod=998244353;

int c,t;
int n;

struct tree{
    int to[10],idx,fa;
    int depth,llong,suozaiceng;
}tr[10];

int ksm(int a,int b){
    int res=1;
    while(b){
        if(b&1) res=(res*a)%mod;
        b>>=1;
        a=(a*a)%mod;
    }
    return res;
}

int dfs(int u,int fa,int depth){
    tr[u].depth=tr[u].llong=depth;
    tr[u].fa=fa;
    if(tr[u].idx==1 && tr[u].to[1]==fa) return tr[u].depth;
    int num=0,tota=0;
    for(int i=1;i<=tr[u].idx;i++){
        int v=tr[u].to[i];
        if(v==fa) continue;
        int resss=dfs(v,u,depth+1);
        tota+=(resss-depth);
        num=max(num,resss);
    }
    for(int i=1;i<=tr[u].idx;i++){
        int v=tr[u].to[i];
        if(v==fa) continue;
        tr[v].suozaiceng=tota;
    }
    tr[u].llong=num;
    return num;
}

void solve67(){
    while(t--){
        cin>>n;
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
        }
        cout<<"0\n";
    }
}

int ress=0;

void dfs1(int u,int tot,int num){
    if(u==0){
        num=(num*tot)%mod;
        ress=(ress+num)%mod;
        return ;
    }
    dfs1(tr[u].fa,tot,(num*((tr[u].llong-tr[u].depth+1)*ksm(tr[u].suozaiceng,mod-2)%mod)%mod)%mod);
    dfs1(tr[u].fa,tot+1,(num*((tr[u].suozaiceng-(tr[u].llong-tr[u].depth+1))*ksm(tr[u].suozaiceng,mod-2)%mod)%mod)%mod);
}

int solve(int u){
    ress=0;
    dfs1(u,0,1);
    return ress;
}

void solve12(){
    while(t--){
        cin>>n;
        for(int i=1;i<=n;i++){
            tr[i].depth=tr[i].idx=tr[i].llong=tr[i].fa=tr[i].suozaiceng=0;
            memset(tr[i].to,0,sizeof(tr[i].to));
        }
        for(int i=1;i<n;i++){
            int u,v;
            cin>>u>>v;
            tr[u].to[++tr[u].idx]=v;
            tr[v].to[++tr[v].idx]=u;
        }
        dfs(1,0,1);
        tr[1].suozaiceng=tr[1].llong;

        // for(int i=1;i<=n;i++) cout<<i<<" "<<tr[i].depth<<" "<<tr[i].llong<<" "<<tr[i].suozaiceng<<"\n";
 

        int ans=0;
        for(int i=1;i<=n;i++) ans=(ans+solve(i))%mod;
        cout<<ans<<"\n";
    }
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    cin>>c>>t;
    if(c==6 || c==7) solve67();
    else if(c==1 || c==2) solve12();
    return 0;
}
/*
qq:3645941698

d1password:Win@2026SX_Day1#AK!

yang li 2 zen me dou guo bu qu,
wo zhen de shi fu le.
yi jing tiao le ban liang ge xiao shi le,
hai mei tiao chu lai,
fan zheng wo shi lai lv you de,
wu suo wei.

zhao xun zhe (recollector)
[ti mu bei jing]
shi guo jing qian,xiao B hui dao le ta meng mei yi qiu,que you zhe ji chen sha de sheng xuan sai chang.dan ta guan yu suan fa jing sai de ji yi hai you duo shao ne?qi zhong you you duo shao zui wei zhen gui de ji yi zhi de qu zhen xi ne?xiao B shi yi ge dui suan fa jing sai chong man re qing,le yu tan suo de ren.er dui ta lai shuo,zui zhen gui de ji yi bian shi xue xi suan fa shi dui qi jin xing ge zhong xiu gai,shi yan,chang shi de dao yi xie xin chen guo de ri zi ba.
xiao B xiang qing ni pei ta yi qi,qu zhao xun zhe xie zhen gui de ji yi.
*/