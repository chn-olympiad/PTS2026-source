#include<bits/stdc++.h>
#define ll long long
#define getchar getchar_unlocked
#define putchar putchar_unlocked
#define vctr basic_string
using namespace std;
namespace IO{
    inline int read(){
        int res=0;
        char c=getchar();
        while(c<'0'||'9'<c) c=getchar();
        while('0'<=c&&c<='9'){
            res=(res<<3)+(res<<1)+(c&15);
            c=getchar();
        }return res;
    }
    inline void print(ll num){
        if(num>9) print(num/10);
        putchar('0'+num%10);
        return;
    }
    inline void write(ll num){
        print(num);
        putchar('\n');
        return;
    }
}
using namespace IO;
const int kMaxN=1e5+5;
int id,n;
int st,ed,ox,oy,rnk;
ll ans;
namespace Tree{
    struct E{
        int to,qx;
    }e[kMaxN<<1];
    int hd[kMaxN],elen=0;
    inline void addeg(int x,int y){
        ++elen;
        e[elen]=(E){y,hd[x]};
        hd[x]=elen;
        return;
    }
    vctr<int> d[kMaxN];
    inline void Addeg(int x,int y){
        d[x].push_back(y);
        return;
    }
}
using namespace Tree;
namespace BaoLi{
    const int kBaoLi=2e3+5;
    int ck[kBaoLi][kBaoLi];
    inline int check(int x,int y){
        if(ck[x][y]) return ck[x][y];
        int i,sz=min((int)d[x].size(),(int)d[y].size()),tmp;
        for(i=0;i<sz;++i){
            tmp=check(d[x][i],d[y][i]);
            if(tmp==1) return ck[x][y]=1;
            else if(tmp==-1) return ck[x][y]=-1;
        }
        if((int)d[x].size()>(int)d[y].size()) return ck[x][y]=1;
        else if((int)d[x].size()<(int)d[y].size()) return ck[x][y]=-1;
        return ck[x][y]=2;
    }
    inline bool cmp(int x,int y){
        return check(x,y)==1;
    }
    inline void dfs(int u,int p){
        int i,v;
        for(i=hd[u];i;i=e[i].qx){
            v=e[i].to;
            if(v==p) continue;
            dfs(v,u);
            Addeg(u,v);
        }
        sort(d[u].begin(),d[u].end(),cmp);
        return;
    }
    inline int clc(){
        int i,res=0;
        for(i=1;i<=n;++i){
            if(check(i,ed)==1) ++res;
        }return res+1;
    }
    inline void Solve(){
        int i,j;
        for(i=1;i<=n;++i) d[i].clear();
        for(i=1;i<=n;++i)
            for(j=1;j<=n;++j)
                ck[i][j]=0;
        dfs(st,0);
        if(clc()<=rnk) ans=1;
        else ans=0;
        return;
    }
}
inline void Solve(){
//    if(id==0||id==5||id==6){
        BaoLi::Solve();
        return;
//    }
}
int main(){
    //  freopen("industry12.in","r",stdin);
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    int T,i,x,y;
    id=read();
    n=read();
    for(i=1;i<n;++i){
        x=read(),y=read();
        addeg(x,y);
        addeg(y,x);
    }
    T=read();
    for(;T;--T){
        st=read(),ed=read(),ox=read(),oy=read(),rnk=read();
        Solve();
        write(ans);
    }
    return 0;
}
