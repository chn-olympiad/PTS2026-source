#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1000010;
ll read(){
    ll x=0,y=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-') y=-y;
        c=getchar();
    }
    while('0'<=c&&c<='9'){
        x=(x<<1)+(x<<3)+(c^48);
        c=getchar();
    }
    return x*y;
}
void write(ll x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar('0'+x%10);
}
ll C,n,m;
ll e[N<<1],ne[N<<1],h[N],tot;

void add(ll x,ll y){
    e[++tot]=y,ne[tot]=h[x],h[x]=tot;
}

namespace case1{

ll inc[N];
vector<ll> v1,v2;
ll rt;

bool check(ll x,ll y,ll r){
    if(x==rt){
        if(y==rt&&r>=1) return 1;
        if(y!=rt&&r>=2) return 1;
        return 0;
    }
    else{
        if(y==x&&r>=1) return 1;
        if(y==rt&&r>=2) return 1;
        if(y!=x&&y!=rt&&r>=3) return 1;
    }
    return 0;
}

void solve(){
    for(int i=1;i<=n;i++){
        for(int j=h[i];j!=0;j=ne[j]) inc[i]++;
    }
    ll Max=0;rt=0;
    for(int i=1;i<=n;i++){
        if(inc[i]>Max) Max=inc[i],rt=i;
    }
    while(m--){
        v1.clear(),v2.clear();
        ll s=read(),t=read(),op1=read(),op2=read(),r=read();
        if(!op1||s==t) v1.push_back(s);
        else{
            if(s!=rt&&t!=rt) v1.push_back(s),v1.push_back(t),v1.push_back(rt);
            else if(s!=rt) v1.push_back(s),v1.push_back(rt);
            else v1.push_back(t),v1.push_back(rt);
        }

        if(!op2||s==t) v2.push_back(t);
        else{
            if(s!=rt&&t!=rt) v2.push_back(s),v2.push_back(t),v2.push_back(rt);
            else if(s!=rt) v2.push_back(s),v2.push_back(rt);
            else v2.push_back(t),v2.push_back(rt);
        }

        ll ans=0;
        for(int i=0;i<v1.size();i++) for(int j=0;j<v2.size();j++) ans+=check(v1[i],v2[j],r);
        write(ans),putchar('\n');
    }
}

}

namespace case2{

const int M=22;
ll fa[N][M],dep[N];

void dfs(ll u,ll Fa,ll deep){
    fa[u][0]=Fa;dep[u]=deep;
    for(int i=1;i<=M-2;i++) fa[u][i]=fa[fa[u][i-1]][i-1];
    for(int i=h[u];i!=0;i=ne[i]){
        if(e[i]==Fa) continue;
        dfs(e[i],u,deep+1);
    }
}

ll get_lca(ll x,ll y){
    if(dep[x]<dep[y]) swap(x,y);
    for(int i=M-2;i>=0;i--){
        if(fa[x][i]&&dep[fa[x][i]]>=dep[y]) x=fa[x][i];
    }
    if(x==y) return x;
    for(int i=M-2;i>=0;i--){
        if(fa[x][i]&&fa[y][i]&&fa[x][i]!=fa[y][i]) x=fa[x][i],y=fa[y][i];
    }
    return fa[x][0];
}

void solve(){
    dfs(1,0,1);
    while(m--){
        ll x=read(),y=read(),op1=read(),op2=read(),r=read();
        if(!op1&&!op2){
            if(x==y) puts("1");
            else puts("0");
        }
        else if(!op1||!op2) puts("1");
        else{
            write(dep[x]+dep[y]-dep[get_lca(x,y)]*2+1),putchar('\n');
        }
    }
}

}

namespace case3{

ll Fa[N];
vector<ll> v[N];

ll check(ll x,ll y){
    if(!v[x].size()&&!v[y].size()) return 0;
    if(!v[x].size()) return -1;
    if(!v[y].size()) return 1;
    for(int i=0;i<min(v[x].size(),v[y].size());i++){
        ll tmp=check(v[x][i],v[y][i]);
        if(tmp) return tmp;
    }
    if(v[x].size()>v[y].size()) return 1;
    if(v[x].size()<v[y].size()) return -1;
    return 0;
}

void dfs(ll u,ll fa){
    for(int i=h[u];i!=0;i=ne[i]){
        if(e[i]==fa) continue;
        dfs(e[i],u);
        v[u].push_back(e[i]);
    }
}

void dfs2(ll u,ll fa){
    for(int i=h[u];i!=0;i=ne[i]){
        if(e[i]==fa) continue;
        dfs2(e[i],u);
    }
    sort(v[u].begin(),v[u].end(),[&](ll x,ll y)->bool{return check(x,y)>0;});
}

void solve(){
    while(m--){
        ll x=read(),y=read();read();read();ll z=read();
        for(int i=1;i<=n;i++) v[i].clear();
        dfs(x,0);
        dfs2(x,0);
        ll cnt=1;
        for(int i=1;i<=n;i++){
            if(check(i,y)>0) cnt++;
        }
        write(cnt<=z),putchar('\n');
    }
}

}

int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    C=read();
    n=read();
    for(int i=1;i<n;i++){
        ll x=read(),y=read();
        add(x,y),add(y,x);
    }
    m=read();
    if(C==1) case1::solve();
    else if(C==2) case2::solve();
    else case3::solve();
    return 0;
}