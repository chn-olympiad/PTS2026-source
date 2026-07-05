/*
打表题，BreakPlus 你一定能翻盘的！！！加油！！！
请让最终电车的三个人在 7 月的城阳一中相会吧！！！

k 为奇数的情况可以从 n-1 k-1 的状态转移过来，强制选定 n 即可。

接下来需要考虑 k 为偶数如何构造

已知 k mod 4 = 2 时是满秩的，k mod 4 = 4 时缺一项

增量的话是先蠕动最前面的 0，再蠕动最后面的 1

n^4/4/w，其实有点惊险

对不起，我一点也不会 k mod 4 = 1 时如何最小化。
*/
#include"starmap.h"
void init(int c,int t){
    return;
}
#include<bits/stdc++.h>
using namespace std;
void starmap(int n,int m,int k,int p,vector<int>U,vector<int>V){
    if(k==3){
        vector<uint8_t>e(n*(n-1)/2,1);
        for(int i=0;i<m;++i){
            int u=U[i]-1,v=V[i]-1;
            if(u>v)swap(u,v);
            e[v*(v-1)/2+u]^=1;
        }
        vector<uint8_t>a(n,0),res(n*(n-1)/2,0);
        for(int v=0,i=0;v<n;++v)
            for(int u=0;u<v;++u,++i){
                if(!e[i])continue;
                if(u){
                    res[v*(v-1)/2+u]^=1;
                    a[u]^=1,a[v]^=1;
                }else a[v]^=1;
            }
        int cnt=0;
        for(const auto&x:a)if(x)++cnt;
        report(n*(n-1)/2-(cnt+1)/2);
        for(int i=1;i<n;++i){
            if(!a[i])continue;
            int j=i+1;
            for(;j<n&&!a[j];++j);
            if(j<n)res[j*(j-1)/2+i]^=1;
            i=j;
        }
        for(int u=0,i=0;u<n;++u)
            for(int v=0;v<u;++v,++i)
                if(v&&res[i])
                    invert(vector<int>{1,v+1,u+1});
    }
}