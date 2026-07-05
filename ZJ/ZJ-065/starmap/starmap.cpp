#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define getchar getchar_unlocked
#define putchar putchar_unlocked
using namespace std;
namespace IO{
    inline ll read(){
        ll res=0;
        bool flg=true;
        char c=getchar();
        while(c<'0'||'9'<c){
            if(c=='-') flg=false;
            c=getchar();
        }
        while('0'<=c&&c<='9'){
            res=(res<<3)+(res<<1)+(c&15);
            c=getchar();
        }return flg?res:-res;
    }
    inline void print(ll num){
        if(num>9) print(num/10);
        putchar('0'+num%10);
        return;
    }
    inline void write(ll num){
        if(num<0) putchar('-'),num=-num;
        print(num);
        putchar('\n');
        return;
    }
}
using namespace IO;
const int kMaxN=505;
const int kMaxM=3e5+5;
int n,m,lim,ans;
int mem;
vector<vector<int> >op;
mt19937 rnd(time(0));
namespace Graph{
    // struct E{
    //     int to,qx;
    // }e[kMaxM<<1];
    // int hd[kMaxN],elen=1;
    bitset<kMaxN> c[kMaxN];
    // inline void addeg(int x,int y){
    //     ++elen;
    //     e[elen]=(E){y,hd[x]};
    //     hd[x]=elen;
    //     return;
    // }
}
using namespace Graph;
inline void clr(){
    int i;
    // for(i=1;i<=n;++i) hd[i]=0;
    for(i=1;i<=n;++i)
        c[i].reset();
    return;
}
int a[kMaxN];
inline void Solve(){
    int i,j,k,czs;
    ans=0;
    for(i=1;i<=n;++i) ans+=c[i].count();
    ans>>=1;
    op.clear();
    vector<int> tmp;
    for(i=1;i<=n;++i) a[i]=i;
    for(i=0;i<lim;++i){
        shuffle(a+1,a+n+1,rnd);
        tmp.clear();
        for(j=1;j<=m;++j) tmp.emplace_back(a[j]);
        // cerr<<a[j]<<' ';
        // cerr<<'\n';
        for(j=0;j<m;++j){
            for(k=0;k<m;++k){
                if(k==j) continue;
                c[tmp[j]][tmp[k]]=c[tmp[j]][tmp[k]]^1;
            }
        }
        czs=0;
        for(j=1;j<=n;++j) czs+=c[j].count();
        czs>>=1;
        if(czs>ans){//ac
            ans=czs,mem=i;
        }
            op.emplace_back(tmp);
        // else{
        //     if((int)rnd()<=pow(2.71,(double)i/(czs-ans))*INT_MAX){//ac
        //         mem=i;
        //         op.emplace_back(tmp);
        //     }
        //     else{
        //         for(j=0;j<m;++j){
        //             for(k=0;k<m;++k){
        //                 if(k==j) continue;
        //                 c[tmp[j]][tmp[k]]=c[tmp[j]][tmp[k]]^1;
        //             }
        //         }
        //         --i;
        //     }
        // }
    }return;
}
void init(int c, int t) {
   return;
}
void starmap(int abcn,int abcm,int abck,int abcp,std::vector<int> u,std::vector<int> v){
    n=abcn,m=abck,lim=abcp;
    clr();
    int i,x,y;
    for(i=0;i<abcm;++i){
        x=u[i],y=v[i];
        // addeg(x,y);
        // addeg(y,x);
        c[x][y]=c[y][x]=1;
    }
    mem=0;
    Solve();
    // cerr<<"ANS : "<<ans<<'\n';
    report(ans);
    for(i=0;i<=mem;++i){
        invert(op[i]);
    }
    return;
}
// int main(){
//     return 0;
// }
