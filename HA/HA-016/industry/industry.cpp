#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;
inline ll read(){
    ll n=0; int f=1;
    char c=getchar();
    while(c<'0'||c>'9') {if(c=='-') f=-1; c=getchar();}
    while(c>='0'&&c<='9') n=(n<<1)+(n<<3)+c-'0',c=getchar();
    return n*f;
}
int n,q;
const int N=1e5+5;
vector<int> g[N];
namespace Sub_A{
    int rt=0;
    inline int f(int x,int y){
        if(y==x) return 1;
        return x==rt ? 2 : (y==rt ? 2 : 3);
    }
    void solve(){
        for(int i=1;i<=n;i++) if(g[i].size()==n-1) rt=i;
        assert(rt);
        q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            vector<int> X,Y;
            if(ox==0) X.push_back(s);
            else{
                if(s==t) X.push_back(s);
                else X.push_back(s),X.push_back(t),X.push_back(rt);
            }
            if(oy==0) Y.push_back(t);
            else{
                if(s==t) Y.push_back(t);
                else Y.push_back(s),Y.push_back(t),Y.push_back(rt);
            }
            sort(X.begin(),X.end()),X.erase(unique(X.begin(),X.end()),X.end());
            sort(Y.begin(),Y.end()),Y.erase(unique(Y.begin(),Y.end()),Y.end());
            int ans=0;
            for(auto x:X) for(auto y:Y) ans+=(f(x,y)<=r);
            printf("%d\n",ans);
        }
    }
}
namespace Sub_B{
    int dep[N],st[20][N],dfn[N],dfn_cnt=0,f[N];
    void dfs1(int u,int fa){
        f[u]=fa;
        dep[u]=dep[fa]+1;
        dfn[u]=++dfn_cnt,st[0][dfn_cnt]=u;
        for(auto v:g[u]){
            if(v==fa) continue;
            dfs1(v,u);
        }
    }
    inline int Min(int x,int y) {return dep[x]<dep[y] ? x : y;}
    inline void init_st(int n){
        for(int i=1;i<=19;i++){
            for(int j=1;j+(1<<i)-1<=n;j++){
                st[i][j]=Min(st[i-1][j],st[i-1][j+(1<<i-1)]);
            }
        }
    }
    inline int LCA(int x,int y){
        if(x==y) return x;
        x=dfn[x],y=dfn[y];
        if(x>y) swap(x,y);
        int k=__lg(y-x);
        return f[Min(st[k][x+1],st[k][y-(1<<k)+1])];
    }
    void solve(){
        dfs1(1,0);
        init_st(n);
        int q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            if(s==t){
                printf("1\n");
                continue;
            }
            if(ox==0&&oy==0){
                printf("0\n");
                continue;
            }
            if(ox==1&&oy==1){
                printf("%d\n",dep[s]+dep[t]-2*dep[LCA(s,t)]+1);
                continue;
            }
            printf("1\n");
        }
    }
}
namespace Sub_C{
    inline int cmp(string s,string t){
        if(s.empty()&&t.empty()) return 1;
        if(s.empty()) return 0;
        if(t.empty()) return 2;
        int i=0,ci=1;
        while(ci!=0) {i++; ci+=(s[i]=='1'?1:-1);}
        int j=0,cj=1;
        while(cj!=0) {j++; cj+=(t[j]=='1'?1:-1);}
        int res=cmp(s.substr(1,i-1),t.substr(1,j-1));
        if(res!=1) return res;
        res=cmp(s.substr(i+1,s.size()-1-i),t.substr(j+1,t.size()-1-j));
        return res;
    }
    string a[12];
    vector<int> ord[12];
    void dfs1(int u,int fa){
        a[u]="";
        ord[u].clear();
        for(auto v:g[u]){
            if(v==fa) continue;
            dfs1(v,u);
        }
        if(!g[u].size()){
            ord[u].push_back(u),a[u]="10";
            return;
        }
        for(auto v:g[u]){
            if(v==fa) continue;
            vector<int> tmp;
            int i=0,j=0;
            while(i<ord[u].size() || j<ord[v].size()){
                if(j==ord[v].size() || (i<ord[u].size() && cmp(a[ord[u][i]],a[ord[v][j]])==2)){
                    tmp.push_back(ord[u][i]),i++;
                }
                else{
                    tmp.push_back(ord[v][j]),j++;
                }
            }
            ord[u]=tmp;
        }
        a[u]+='1';
        for(auto x:ord[u]) a[u]+=a[x];
        a[u]+='0';
        ord[u].insert(ord[u].begin(),u);
    }
    int f[12][12];
    void sv(int rt){
        dfs1(rt,0);
        assert(ord[rt].size()==n);
        for(int i=0;i<n;i++){
            int y=ord[rt][i];
            f[rt][y]=i+1;
        }
        for(int i=1;i<n;i++){
            int y=ord[rt][i],z=ord[rt][i-1];
            if(a[y]==a[z]) f[rt][y]=f[rt][z];
        }
    }
    void solve(){
        for(int x=1;x<=n;x++){
            sv(x);
            // cout<<x<<": \n";
            // for(int j=1;j<=n;j++) cout<<f[x][j]<<' '; cout<<endl;
        }
        int q=read();
        while(q--){
            int s=read(),t=read(),ox=read(),oy=read(),r=read();
            printf("%d\n",int(f[s][t]<=r));
        }
    }
}
int main(){
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int tc=read();
    n=read();
    for(int i=1;i<n;i++){
        int u=read(),v=read();
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(tc==1){
        Sub_A::solve();
        return 0;
    }
    if(tc==2){
        Sub_B::solve();
        return 0;
    }
    if(n<=10){
        Sub_C::solve();
        return 0;
    }

    return 0;
}