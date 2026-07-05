#include "perm.h"
#include<bits/stdc++.h>
#define for1(i,a,b) for(int i=(a);i<=(b);i++)
#define for2(i,a,b) for(int i=(a);i<(b);i++)
#define for3(i,a,b) for(int i=(a);i>=(b);i--)
#define for4(i,a) for(auto i:(a))
#define pii pair<int,int>
#define ll long long
#define puba push_back
#define mem(a,b) memset((a),(b),sizeof(a))
using namespace std;

int C,x;
map<pii,int>mp;
void init(int c, int t) {
    C=c;
    return;
}
int get(int l,int r){
    if(mp[{l,r}]) return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}
// vector<int> solve1(int n){
//     static int a[N];
//     mp.clear();
//     int l=0,r=n-1,mid;
//     while(l<=r){
//         mid=(l+r)>>1;
//         x=get(0,mid);
//         if(x){
//             a[0]=x;
//             r=mid-1;
//         }else l=mid+1;
//     }
//     int il=a[0],ir=a[0];
//     for1(i,1,n-1){
//         x=get(0,ir);
//         if(get(il,ir)>i){//middle

//         }
//         if(x>i){//left
//             l=0,r=il-1;
//             while(l<=r){
//                 mid=(l+r)>>1;
//                 x=get(mid,ir);
//                 if(x){
//                     a[i]=mid;
//                     r=mid-1;
//                 }else l=mid+1;
//             }
//         }else{

//         }
//     }

// }
vector<int> solve0(int n){
    static int a[105],b[105][105],c[105];
    mem(a,0);
    mem(b,0);
    mem(c,0);
    int l=0,r=n-1,mid,id0;
    while(l<=r){
        mid=(l+r)>>1;
        x=query(0,mid);
        if(x){
            id0=mid;
            r=mid-1;
        }else l=mid+1;
    }
    for1(i,0,id0){
        for1(j,id0,n-1){
            b[i][j]=query(i,j);
        }
    }
    for2(i,0,n) a[i]=i;
    do{
        if(a[id0]) continue;
        bool flag=1;
        // for2(i,0,n) cout<<a[i]<<" ";
        // cout<<"\n";
        for1(i,0,id0){
            for2(j,0,n) c[j]=0;
            int mex=0;
            for2(j,i,n){
                c[a[j]]=1;
                while(c[mex]) mex++;
                if(j>=id0){
                    // cout<<i<<" "<<j<<" "<<mex<<"\n";
                    if(b[i][j]!=mex){
                        flag=0;
                        break;
                    }
                }
            }
            if(!flag) break;
        }
        if(flag) break;
    }while(next_permutation(a,a+n));
    vector<int>ans;
    ans.resize(n);
    for2(i,0,n) ans[i]=a[i];
    // for2(i,0,n) cout<<ans[i]<<" ";
    // cout<<"\n";
    return ans;
}
vector<int> solve2(int n){
    const int N=3e4+5;
    static int a[N];
    static bool b[N];
    for1(i,0,n) a[i]=b[i]=0;
    vector<int>ans;
    ans.resize(n);
    ans[0]=0;
    a[0]=1;
    for2(i,1,n){
        a[i]=query(0,i);
        if(a[i]!=a[i-1]){
            ans[i]=a[i-1];
            b[ans[i]]=1;
            // cout<<i<<" "<<ans[i]<<"\n";
        }
    }
    int pos=1;
    for2(i,1,n){
        if(ans[i]) continue;
        while(b[pos]) pos++;
        ans[i]=pos;
        b[pos]=1;
    }
    // for2(i,0,n) cout<<ans[i]<<" ";
    // cout<<"\n";
    return ans;
}
vector<int> solve3(int n){
    const int N=3e4+5;
    static int a[N];
    for1(i,0,n) a[i]=0;
    vector<int>ans;
    ans.resize(n);
    int l=0,r=n-1,mid,id0;
    while(l<=r){
        mid=(l+r)>>1;
        x=get(0,mid);
        if(x){
            id0=mid;
            r=mid-1;
        }else l=mid+1;
    }
    int il=id0,ir=id0,res=0;
    while(il>0&&ir<n-1){
        x=get(il-1,ir);
        if(x==res+2){
            ans[il-1]=res+1;
            il--;
        }else{
            ans[ir+1]=res+1;
            ir++;
        }
        res++;
    }
    if(il==0){
        for2(i,ir+1,n){
            ans[i]=res+1;
            res++;
        }
    }else{
        for3(i,il-1,1){
            ans[i]=res+1;
            res++;
        }
    }
    return ans;
}
vector<int> perm(int n) {
    
    if(C==9||C==10) return solve2(n);
    else if(C==11||C==12) return solve3(n);
    else return solve0(n);
    // return solve3(n);
}
/*
0 1
6
0 1 3 4 2 5

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -Wall

9 4
10
0 7 6 4 3 1 2 5 8 9
10
0 7 6 4 3 1 2 5 8 9
10
0 7 6 4 3 1 2 5 8 9
6
0 1 3 4 2 5

唉，真的太难了，打得比去年还要低，完全不会做啊，还剩1h，放弃挣扎，T1差不多50分，T2写了个乱搞，估计没有分

Day 1给我OI信心，Day 2告诉我还是蒟蒻，不过我已经是文化课选手了，很难继续学习OI了

好颓废，今天早上的比赛让我想起了我初三那年参加省选，那次的Day1T1还是季风，到现在都没有做掉
也许得很久很久以后再碰OI了，这段时光真的无忧无虑啊，真难得

把昨天Day 1T1的题解补了


一看到题目，发现是期望题，这时候有点慌，第二眼，发现是一道树上的题目，此时直接告诉我们要用树形dp来求
一些东西。期望题，一个很重要的trick就是期望的线性性，所以我们只要计算每条边成为轻边的概率，然后用
一个dfs统计以下即可。轻边比较难刻画，考虑正难则反，求每条边成为重边的概率。对于边(u,to)，它的概率就是
$$\sum_{l_1=1}^{len_1}\dots\sum_{l_siz=1}^{len_siz} \sum_{l_j=1}^{len_j} \frac{l_j}{\sum_l+l_j}*\prod p_i$$
其中 $l_j$ 为我们钦定的重边，$l_1\dots l_siz$ 为我们其他的轻边，然后我们还要算其他边成为轻边的
概率，也就是后面的 $\prod p_i$。还有这条边成为重边的概率，就是那个分数，这里需要预处理逆元，是trival的

容易想到，我们只要把 $\sum l_i$ 固定，那么后面那一大坨连乘的求和就可以知道了。所以我们设dp[i]为
$\sum l_i=i$ 的概率乘积之和。这东西是一个背包

然后我们枚举边，发现我们需要合并前面儿子的 $l$ 的背包和后面儿子的 $l$ 的背包，然后再枚举重边的长度
来进行转移，这样的复杂度是 $O(n^3)$ 的，通过构造链可以卡满。考场上我写到这里，被第六个大样例卡满了。

发现中间合并背包的东西是一个卷积形式，很容易想到 $\text{fft,ntt}$ 这种东西，但是我早就忘记掉怎么写了，这种东西
我全部都是贺板子的。所以我们考虑分治 $\text{dp}$。具体而言，$solve(l,r)$ 算出来的背包表示 $[l,r]$ 中的节点
（也就是儿子）没有加入背包的背包，这样我们通过复制，加入一半，下传，再恢复到原本，加入另一半，下传，
就可以优化掉一个 $n$。

其实我一直觉得这题是 $O(n^2)$ 的，但是我到这里已经感觉没有优化空间了，稍微卡了一下常，然后测大样例，
跑得飞快啊，我感觉不错，应该可以过，总时间复杂度 $O(n^2\log n)$，得益于树形背包还有树的结构，常数比较小

开始检查吧！

然后就似了，13:20的时候突然通知考试延时15min，我靠，天助我也，真是紧张又刺激啊
*/