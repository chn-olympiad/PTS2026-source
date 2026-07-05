#include<bits/stdc++.h>
using std::pair;
using std::make_pair;
typedef long long ll;
const int maxn=1e9+7;
ll cs,x,y,n,ox,oy,z,Q;
std::vector<ll> v[111111];
ll calc1(ll xx,ll yy,ll rt){
    ll len=0;
    if(xx==yy){
        len=1;
    }else if(xx==rt){
        len=2;
    }else if(yy==rt){
        len=2;
    }else{
        len=3;
    }
    if(len<=z)return 1;
    else return 0;
}
void solve1(){
    ll rt=1;
    for(int i=1;i<=n;i++){
        if((int)v[i].size()==n-1){
            rt=i;
            break;
        }
    }
    std::cin>>Q;
    while(Q--){
        std::cin>>x>>y>>ox>>oy>>z;
        if(x==y)ox=0,oy=0;
        ll ans=0;
        if(ox==0&&oy==0){
            ans+=calc1(x,y,rt);
        }else if(ox==0&&oy==1){
            ans+=calc1(x,x,rt);
            ans+=calc1(x,y,rt);
            if(x!=rt&&y!=rt)ans+=calc1(x,rt,rt);
        }else if(ox==1&&oy==0){
            ans+=calc1(x,y,rt);
            ans+=calc1(y,y,rt);
            if(x!=rt&&y!=rt)ans+=calc1(rt,y,rt);
        }else{
            ans+=calc1(x,x,rt);
            ans+=calc1(x,y,rt);
            if(rt!=x&&rt!=y)ans+=calc1(x,rt,rt);
            ans+=calc1(y,x,rt);
            ans+=calc1(y,y,rt);
            if(rt!=x&&rt!=y)ans+=calc1(y,rt,rt);
            if(rt!=x&&rt!=y){
                ans+=calc1(rt,x,rt);
                ans+=calc1(rt,y,rt);
                ans+=calc1(rt,rt,rt);
            }
        }
        std::cout<<ans<<"\n";
    }
}
ll dep[111111],sz[111111];
int run[22][111111];
void dfs2(ll k,ll last){
    sz[k]=1;
    for(int i=0;i<(int)v[k].size();i++){
        ll to=v[k][i];
        if(to==last)continue;
        dep[to]=dep[k]+1;
        dfs2(to,k);
        sz[k]+=sz[to];
        run[0][to]=(int)k;
    }
}
ll lca(ll xx,ll yy){
    if(dep[xx]<dep[yy])std::swap(xx,yy);
    for(int i=20;i>=0;i--){
        if((dep[xx]-dep[yy])>>i&1){
            xx=run[i][xx];
        }
    }
    if(xx==yy)return xx;
    for(int i=20;i>=0;i--){
        if(run[i][xx]!=run[i][yy]){
            xx=run[i][xx];
            yy=run[i][yy];
        }
    }
    return run[0][xx];
}
void solve2(){
    dfs2(1,0);
    for(int i=1;i<=20;i++){
        for(int j=1;j<=n;j++){
            run[i][j]=run[i-1][run[i-1][j]];
        }
    }
    std::cin>>Q;
    while(Q--){
        std::cin>>x>>y>>ox>>oy>>z;
        if(ox==1&&oy==1){
            std::cout<<dep[x]+dep[y]-dep[lca(x,y)]*2+1<<"\n";
        }else if(ox==1||oy==1||x==y){
            std::cout<<1<<"\n";
        }else{
            std::cout<<0<<"\n";
        }
    }
}
void solve34(){
    dfs2(1,0);
    std::cin>>Q;
    while(Q--){
        std::cin>>x>>y>>ox>>oy>>z;
        ll ans=0,mx=0;
        for(int i=0;i<(int)v[x].size();i++){
            ll to=v[x][i];
            ll tmp=sz[to];
            if(to==run[0][x])tmp=n-sz[x];
            mx=std::max(mx,tmp);
        }
        for(int i=0;i<(int)v[x].size();i++){
            ll to=v[x][i];
            ll tmp=sz[to];
            if(to==run[0][x])tmp=n-sz[x];
            if(mx==tmp&&to==y)ans=1;
        }
        std::cout<<ans<<"\n";
    }
}
int main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
    std::cin>>cs;
    std::cin>>n;
    for(int i=1;i<n;i++){
        std::cin>>x>>y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if(cs==1)solve1();
    else if(cs==2)solve2();
    else if(cs==3||cs==4)solve34();
    return 0;
}
