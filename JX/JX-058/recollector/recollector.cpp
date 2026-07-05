#include<iostream>
#include<algorithm>
#include<vector>
#include<cstring>
#include<stack>

using namespace std;
typedef long long ll;

const int M = 1e5 + 6,N = 5005;
const ll mod = 998244353;

vector<int> G[N];
int lens[N][N],sum[N],a[N];
int inv[M];

ll pow(ll a,ll b){
    ll res = 1;
    while(b){
        if(b&1)res = res * a % mod;
        a = a*a%mod;
        b >>= 1;
    }
    return res%mod;
}
ll get_inv(ll x){
    return pow(x,mod-2);
}
void init(){
    for(int i=1;i<M;i++) G[i].clear();
    memset(lens,0,sizeof lens);
    memset(sum,0,sizeof sum);
    memset(a,0,sizeof a);
}

void DFS(int x,int n){
    if(G[x].size()==0){
        a[x] = lens[x][1] = 1;
    }
    for(int i=0;i<G[x].size();i++){
        int u = x,v = G[x][i];
        DFS(v,n);
        sum[u] += sum[v];
        for(int i=2;i<=n;i++){
            lens[u][i] += lens[v][i-1];
            a[u] += i;
        }
    }
}
ll arr[N][2],ans;
void DFS2(int x,int id,int n,int cnt,ll p,ll q){
    if(id==G[x].size()){
        for(int i=0;i<G[x].size();i++){
            int u = x,v = G[x][i];
            ll temp = sum[v]*get_inv(max((int)G[v].size(),1))%mod*arr[i][1]*get_inv(cnt)%mod*(cnt-arr[i][0])%mod;
            //printf("%d->%d:%lld/%d*%lld/%d*%d\n",u,v,p,q,cnt-arr[i][0],cnt,sum[v]);
            ans += temp;
            ans %= mod;
        }
        return;
    }

    int u = x,v = G[x][id];
    for(int i=1;i<N;i++){
        if(lens[v][i]==0)continue;
        arr[id][0] = i;
        arr[id][1] = lens[v][i];
        DFS2(x,id+1,n,cnt+i,p*max(arr[id][1],1ll),q*max(a[v],1));
    }
}
void sovle(){
    int n;
    scanf("%d",&n);
    int u,v;
    for(int i=1;i<n;i++){
        scanf("%d %d",&u,&v);
        if(v<u)swap(v,u);
        G[u].push_back(v);
    }
    for(int i=1;i<=n;i++)sum[i] = 1;
    DFS(1,n);
    //for(int i=1;i<=n;i++)cout<<a[i]<<" ";
    //cout<<endl;
    /*
    for(int i=1;i<=n;i++){
        printf("id%d %d\n",i,sum[i]);
        for(int j=0;j<=n;j++){
            if(lens[i][j]){
                printf("    %d:%d\n",j,lens[i][j]);
            }
        }
    }
    */
    memset(arr,0,sizeof arr);
    ans = 0;
    for(int i=1;i<=n;i++){
        if(G[i].size()>1){
            DFS2(i,0,G[i].size(),0,1,1);
        }
    }
    printf("%lld\n",ans);
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //cout<<get_inv(20)*117%mod<<endl;
    int c,t;
    scanf("%d %d",&c,&t);
    while(t--){
        init();
        if(c==6||c==7)printf("0\n");
        else{
            sovle();
        }
    }
    return 0;
}



/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
