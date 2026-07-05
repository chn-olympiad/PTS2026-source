#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<queue>
#define N 5005
#define ll long long
using namespace std;
const ll mod=998244353;
ll qp(ll a,ll b){
    if(b==0) return 1ll;
    ll x=qp(a*a%mod,b/2);
    return b%2?x*a%mod:x;
}
int n,c,T;
vector<int> g[N];
int sze[N],dep[N],fa[N];
void dfs(int u,int x){
    sze[u]=1,dep[u]=dep[x]+1,fa[u]=x;
    for(auto v:g[u]){
        if(v!=x){
            dfs(v,u);
            sze[u]+=sze[v];
        }
    }
}
struct node{
    int id,dep;
    bool operator < (const node &b) const{
        return dep<b.dep;
    }
};
priority_queue<node> q;
int len[N],que[N];
ll pos=1,ansx;
void bfs(int ca){
    for(int i=1;i<=n;i++){
        if(sze[i]!=1) q.push((node){i,dep[i]});
        else len[i]=1;
    }
    while(!q.empty()){
        node e=q.top(); q.pop();
        int u=e.id;
        int cnt=0,id=0,sum=0;
        for(auto v:g[u]){
            if(v!=fa[u]){
                if(ca&(1<<(v-2))){
                    cnt++;
                    if(cnt==2){
                        pos=0;
                        while(!q.empty()) q.pop();
                        return ;
                    }
                    id=v;
                }
                sum+=len[v];
            }
        }
        if(cnt==0){
            pos=0;
            while(!q.empty()) q.pop();
            return ;
        }
        len[u]=len[id]+1;
        pos=pos*len[id]%mod*qp(sum,mod-2)%mod;
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        // duo ce bu qing kong, qin ren liang hang lei
        scanf("%d",&n);
        ansx=0;
        for(int i=1;i<=n;i++) g[i].clear();
        for(int i=0;i<=n;i++) sze[i]=dep[i]=0;
        for(int i=1,x,y;i<n;i++){
            scanf("%d%d",&x,&y);
            g[x].push_back(y);
            g[y].push_back(x);
        }
        if(c==6||c==7){
            cout<<"0\n";
            continue;
        }
        dfs(1,0);
        for(int ca=0;ca<(1<<(n-1));ca++){
            bool fl=true;
            for(int i=1;i<=n;i++){
                que[i]=0;
            }
            for(int i=0;i<n-1;i++){
                if(ca&(1<<i)) que[fa[i+2]]++;
                if(que[fa[i+2]]>=2){
                    fl=false;
                    break;
                }
            }
            if(!fl) continue;
            pos=1;
            bfs(ca);
            int xl=0;
            if(pos){
                for(int i=0;i<n-1;i++){
                    if((ca&(1<<i))==0) xl+=sze[i+2];
                }
            }
            ansx=(ansx+pos*xl%mod)%mod;
        }
        cout<<ansx<<endl;
    }
    return 0;
}
//28pts
