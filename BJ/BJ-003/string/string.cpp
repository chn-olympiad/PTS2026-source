/*
设 f_{i,j,0/1} 表示填一个串使得与 s border 长度为 i，字典序比 s 小的子串数为 j，是否已经出现过 s 了的最短长度。
转移边边权均为 1，直接 bfs 即可，时间复杂度 $O(n^2k)$。

t3 看起来不太会，t1 好像写麻烦了（重新想了下只用在背包时把 j 乘进去就好，但是无所谓了），先稳住心态，加油！

其实不是很清楚这个复杂度能不能过，算了下是 1.2e8，时限 3s，感觉值得冲一下/fendou，一个比较好的写法是按照 j 分层转移，队列中只需要存层内的，感觉应该常数会小一点

emmm 其实不太对，因为转移还需要记录前面已经确定小于的个数。

但好消息是转移边只有两条其实……以及 t1 简单做法是不存在的嘻嘻嘻）

这么直接做是 $O(nk^2)$ 的，但是如果我可以证明有解则长度不超过 $O(n+k)$ 的话就可以延迟钦定再转置做到 $O((n+k)nk/w)$ 了，从空间范围上来看我认为这个题期待我使用 bitset。

事实上有解则长度不超过 2k，因为不能有连续两个 1 使得任意以它们结尾的后缀都大于等于原串。

然后具体考虑下如何实现，状态是 (i,j,0/1,k) 表示后面还需要填 i 位，目前已经填的前缀与 s 的 border 是 j，是否已经出现过 s，已经确定字典序比 s 小的有 k 个。

只关心是否能从 (l,0,0,0) 走到 (0,i,1,k)，用 bitset 压掉最后一维。

要输出方案，所以所有状态都得存下来。

6000*200*2*3000/8/1024/1024<900

爽，开的下！！！

2026.3.7 上午 11:07 拿下！！！

本来打算写个 checker 的，但是样例输出似乎也是输出的字典序最小答案，比对了一下完全一样/xk/xk/xk
*/
#include<bits/stdc++.h>
using namespace std;
namespace Mortis{
int n,k;
char s[202];
int fail[201],tot[201];array<int,2>trans[201],cnt[201];
bitset<3001>f[6001][201][2];
void print(int l,int i,bool op,int k){
    // assert(f[l][i][op].test(k));
    if(l==0){
        // assert(op==1);
        // assert(k==Mortis::k);
        return;
    }
    if(op){
        int delta=cnt[i][1]*l+tot[trans[i][0]];
        if(k+delta<=3000&&f[l-1][trans[i][0]][1].test(k+delta)){putchar('0'),print(l-1,trans[i][0],1,k+delta);return;}
        delta=tot[trans[i][1]];
        if(k+delta<=3000&&f[l-1][trans[i][1]][1].test(k+delta)){putchar('1'),print(l-1,trans[i][1],1,k+delta);return;}
    }else{
        int delta=cnt[i][1]*l+tot[trans[i][0]];bool o=(trans[i][0]==n);
        if(k+delta<=3000&&f[l-1][trans[i][0]][o].test(k+delta)){putchar('0'),print(l-1,trans[i][0],o,k+delta);return;}
        delta=tot[trans[i][1]];o=(trans[i][1]==n);
        if(k+delta<=3000&&f[l-1][trans[i][1]][o].test(k+delta)){putchar('1'),print(l-1,trans[i][1],o,k+delta);return;}
    }
    // assert(0);
}
void main(){
    scanf("%d%d %s",&n,&k,s+1);
    for(int i=1;i<=n;++i)s[i]^='0';
    fail[0]=-1,trans[0]={0,0},cnt[0]={0,0},tot[0]=0;
    for(int i=1,j=0;i<=n;++i){
        fail[i]=trans[i-1][s[i]];
        ++cnt[i-1][s[i]],trans[i-1][s[i]]=i;
        tot[i]=tot[fail[i]]+(i<n),cnt[i]=cnt[fail[i]],trans[i]=trans[fail[i]];
    }
    // for(int i=0;i<=n;++i)assert(trans[i][0]<=n),assert(trans[i][1]<=n);
    for(int i=0;i<=n;++i){
        f[0][i][0].reset(),f[0][i][1].reset();
        f[0][i][1].set(k);
    }
    for(int l=1;l<=2*k;++l){
        for(int i=0;i<=n;++i){
            f[l][i][0].reset(),f[l][i][1].reset();
            int delta=cnt[i][1]*l+tot[trans[i][0]];
            f[l][i][0]|=(f[l-1][trans[i][0]][trans[i][0]==n]>>delta),f[l][i][1]|=(f[l-1][trans[i][0]][1]>>delta);
            delta=tot[trans[i][1]];
            f[l][i][0]|=(f[l-1][trans[i][1]][trans[i][1]==n]>>delta),f[l][i][1]|=(f[l-1][trans[i][1]][1]>>delta);
            if(i==0&&f[l][i][0].test(0)){
                print(l,0,0,0);
                puts("");return;
            }
        }
    }puts("Impossible");
}
}
int main(){
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    int t;
    for(scanf("%*d%d",&t);t--;Mortis::main());
    return 0;
}