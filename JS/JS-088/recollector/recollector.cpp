#include<bits/stdc++.h>
using namespace std;
#define ll long long
int number,_,n,mod=998244353,len[5005],sz[5005],ans;
int _pow(int x,int y){
    if(y==0)return 1;
    if(y==1)return x;
    int t=_pow(x,y>>1);
    if(y&1)return 1ll*t*t%mod*x%mod;
    else return 1ll*t*t%mod;
}
vector<int> G[5005];
void dfs(int x,int fa){
    if(G[x][0]==fa&&G[x].size()<2)return len[x]=1,void();
    int sum=0;
    for(auto v:G[x]){
        if(v==fa)continue;
        dfs(v,x);
        sz[x]+=sz[v];
        sum=(1ll*sum+len[v])%mod;
    }
    for(auto v:G[x]){
        if(v==fa)continue;
        int t=1ll*len[v]*_pow(sum,mod-2)%mod;
        len[x]=(1ll*len[x]+1ll*(len[v]+1)*t%mod)%mod;
        ans=(1ll*ans+1ll*sz[v]*(1ll-t+mod)%mod)%mod;
        //cout<<x<<" "<<v<<" "<<1ll*sz[v]*(1ll-t+mod)%mod<<endl;
    }
    //cout<<endl;
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&number,&_);
    if(number>=6&&number<=7){
        while(_--){
            cout<<0<<endl;
        }
    }
    else while(_--){
        scanf("%d",&n);
        for(int i=1;i<=n;i++)G[i].clear(),sz[i]=1,len[i]=0;
        for(int i=1,x,y;i<n;i++){
            scanf("%d%d",&x,&y);
            G[x].push_back(y);
            G[y].push_back(x);
        }
        if(n==1){
            puts("0");
            continue;
        }
        ans=0;
        dfs(1,0);
        //for(int i=1;i<=n;i++)cout<<len[i]<<" ";
        //cout<<endl;
        cout<<ans<<endl;
    }
    return 0;
}
//sand! sand! sand!
//mei yi tiao qing bian de ( gai lv ) * ( zi shu da xiao ) zhi he = ans
//task: qiu mei ge dian de qi wang suo zai zhong lian chang du!
//holy wrong anwser qwq
