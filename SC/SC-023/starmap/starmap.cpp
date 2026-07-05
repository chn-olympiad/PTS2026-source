#include "starmap.h"
#include <cstring>
namespace starmapcpp{
    int sub; bool hs[505][505];
    std::vector<int>ba,va; int bv,c,n;
    inline void dfs(int p,int m,int v){
        if(v+(c-p)*(c-p-1)/2+(c-p)*p<=bv) return;
        if(p==c) return ba=va,void(bv=v);
        for(int i=m;i+(c-p-1)<=n;++i){
            for(int j=0;j!=p;++j) v+=(hs[va[j]][i]?-1:1);
            va.emplace_back(i);
            dfs(p+1,i+1,v); va.pop_back();
            for(int j=0;j!=p;++j) v-=(hs[va[j]][i]?-1:1);
        }
    }
    std::vector<std::vector<int>>aop; int anv;
}
void init(int c, int t) {
    starmapcpp::sub=c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    /*
    完全没有思路，写一个伪的贪心就跑路了：
    对于测试点 1～4，枚举所有可能的选择方法
    选择变化量最大的那一个，然后执行，直到所有变化量非正。
    对于测试点 5~7，枚举每一条边，找到贡献最大的对顶点，执行。
    */
    using namespace starmapcpp;
    memset(hs,0,sizeof hs);
    for(int i=0;i!=m;++i)
        hs[u[i]][v[i]]=hs[v[i]][u[i]]=1;
    if(sub<=4){
        starmapcpp::n=n; c=k; anv=m;
        for(int i=1;i<=p;++i){
            ba.clear();
            va.clear();
            bv=0;
            dfs(0,1,0);
            if(bv){
                anv+=bv;
                aop.emplace_back(ba);
                for(int i=0;i!=ba.size();++i)
                    for(int j=i+1;j!=ba.size();++j)
                        if(hs[ba[i]][ba[j]])
                            hs[ba[i]][ba[j]]=hs[ba[j]][ba[i]]=0;
                        else hs[ba[i]][ba[j]]=hs[ba[j]][ba[i]]=1;
            }
            else break;
        }
        report(anv);
        for(const auto&v:aop)
            invert(v);
        aop.clear();
    }//似乎并没有正确性
    else{
        anv=m; aop.clear();
        for(int i=1;i<=n;++i)
            for(int j=i+1;j<=n;++j){
                int bp=0,bv=0,vt=0;
                for(int k=1;k<=n;++k)
                    if(k!=i&&k!=j){
                        vt=(hs[i][j]?-1:1);
                        vt+=(hs[j][k]?-1:1);
                        vt+=(hs[i][k]?-1:1);
                        if(vt>bv) bv=vt,bp=k;
                    }
                if(bp){
                    anv+=bv;
                    hs[i][bp]^=1;
                    hs[bp][i]^=1;
                    hs[j][bp]^=1;
                    hs[bp][j]^=1;
                    hs[i][j]^=1;
                    hs[j][i]^=1;
                    aop.emplace_back(std::vector<int>({i,j,bp}));
                }
            }
        report(anv);
        for(const auto&v:aop)
            invert(v);
        aop.clear();
    }//似乎也没有正确率，算了，放弃吧
}