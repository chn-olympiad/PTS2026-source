#include "perm.h"
#include <stdio.h>
#include <set>
namespace permcpp{
    int lg[30005], sub;
}
void init(int c, int t) {
    permcpp::sub=c;
    for(int i=2;i<=3e4;++i)
        permcpp::lg[i]=permcpp::lg[i>>1]+1;
    return;
}
std::vector<int> perm(int n) {
    /*
    首先可以通过 n 次询问确定 0 的位置
    接下来尝试确定 1 的位置。
    我们注意到如果从 0 向左一直走，
    在某一个位置第一次得到了 >=2 的结果，
    那么这个位置就是 1 所在的位置。
    如果向左是没有的，那就应该向右，同理。
    
    于是我们注意到一件事情：
    对于两侧执行倍增，可以 O(log) 找到下一个元素的位置。
    这样的查找过程至多进行 n 轮。
    查询次数远远达不到 2 * n * (log_2n-1)
    这个界都只有 8.4e5，说明应该是可以稳过的。

    倍增真的是必要的吗？
    假设通过 log 次找到了 0 的位置。
    然后用 1 次检查下一个值出现在哪一边。
    然后直接逐个扩展边界。次数是 1.5n 的。
    已经很优了？可以获得大约 15+21+35=71pts
    优化了一下，应该 n~1.5n + C
    */
    std::vector<int>a(n,-1); 
    int l=0,r=-1,c=0; std::set<int> us,ps;
    for(int i=0;i!=n;++i) us.emplace(i),ps.emplace(i);
    if(permcpp::sub!=9 && permcpp::sub!=10)
        for(int i=permcpp::lg[n];i>=0;i--)
            if(r+(1ll<<i)<n&&query(0,r+(1ll<<i))==0)r+=(1ll<<i);
    l=r=r+1; a[r]=0; c=1; ps.erase(l);
    //fprintf(stderr,"%d %d %d\n",c,l,r);
    while(c<n){
        //[l,r] 有 [1,c) 的所有值
        int lp=l,rp=r,nc=0,tc;
        if(lp!=0 && (tc=query(0,rp))>c){
            if(permcpp::sub!=13 && permcpp::sub!=14){
                while(c!=tc){
                    while((nc=query(lp-1,rp))==c) lp--;
                    lp--; a[lp]=c; ps.erase(lp);
                    for(int i=c+1;i!=nc;++i){
                        int p=*ps.lower_bound(lp);
                        a[p]=i; ps.erase(p);
                    }
                    c=nc; l=lp;
                }
                if(rp!=n-1){
                    while((nc=query(lp,rp+1))==c) rp++;
                    rp++; a[rp]=c; ps.erase(rp);
                    for(int i=c+1;i!=nc;++i){
                        int p=*ps.lower_bound(lp);
                        a[p]=i; ps.erase(p);
                    }
                    c=nc; r=rp;
                }
            }
            else{
                for(int i=permcpp::lg[l];i>=0;i--)
                    if(lp-(1ll<<i)>=0&&query(lp-(1ll<<i),rp)==c)lp-=(1ll<<i);
                lp--; a[lp]=c; ps.erase(lp);
                for(int i=c+1;i!=nc;++i){
                    int p=*ps.lower_bound(lp);
                    a[p]=i; ps.erase(p);
                }
                c=nc; l=lp;
            }
        }
        else{
            if(permcpp::sub!=13 && permcpp::sub!=14){
                while((nc=query(lp,rp+1))==c) rp++;
                rp++; a[rp]=c; ps.erase(rp);
                for(int i=c+1;i!=nc;++i){
                    int p=*ps.lower_bound(lp);
                    a[p]=i; ps.erase(p);
                }
                c=nc; r=rp;
            }
            else{
                for(int i=permcpp::lg[n-1-r];i>=0;i--)
                    if(rp+(1ll<<i)<n&&query(lp,rp+(1ll<<i))==c)rp+=(1ll<<i);
                rp++; a[rp]=c; ps.erase(rp);
                for(int i=c+1;i!=nc;++i){
                    int p=*ps.lower_bound(lp);
                    a[p]=i; ps.erase(p);
                }
                c=nc; r=rp;
            }
        }
        //fprintf(stderr,"%d %d %d\n",c,l,r);
    }
    for(int i=0;i!=n;++i) if(a[i]>=0) us.erase(a[i]);
    for(int i=0;i!=n;++i)
        if(a[i]<0) a[i]=*us.begin(),us.erase(us.begin());
    //for(int i=0;i!=n;++i) fprintf(stderr,"%d ",a[i]);
    //fprintf(stderr,"\n");
    return a;
}
/*
0 1
7
4 6 1 3 0 2 5 

*/