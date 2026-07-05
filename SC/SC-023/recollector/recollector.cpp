#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr bool online=1;
constexpr int mod=998244353;
bool ebegin;
int c,t,n,ny[5005],ans; vector<int>son[5005];
int ps[5005][5005],pe[5005],pv[2][5005][5005],l[5005],r[5005],sl[5005],sr[5005],pt[5005],sz[5005];
inline void dfs(int p,int f){
    l[p]=1e9; r[p]=1; sz[p]=1;
    for(auto v=son[p].begin();v!=son[p].end();++v)
        if(*v==f){son[p].erase(v); break;}
    for(int sp:son[p])
        dfs(sp,p), sz[p]+=sz[sp],
        l[p]=min(l[p],l[sp]+1),
        r[p]=max(r[p],r[sp]+1);
    if(l[p]>n){
        l[p]=1; ps[p][1]=1;
        return;
    }
    son[p].emplace(son[p].begin(),0); //占位
    sl[0]=0,sr[0]=0; pv[0][0][0]=1;
    for(int i=1;i<=son[p].size()-1;++i){
        for(int s=sl[i-1];s<=sr[i-1];++s)
            for(int j=l[son[p][i]];j<=r[son[p][i]];++j)
                pv[0][i][s+j]=(pv[0][i][s+j]+pv[0][i-1][s]*ps[son[p][i]][j])%mod;
        sl[i]=sl[i-1]+l[son[p][i]]; sr[i]=sr[i-1]+r[son[p][i]];
    }
    int tsl=0,tsr=0; pv[1][son[p].size()][0]=1;
    for(int i=son[p].size()-1;i>=1;i--){
        for(int s1=sl[i-1];s1<=sr[i-1];++s1)
            for(int s2=tsl;s2<=tsr;++s2)
                pt[s1+s2]=(pt[s1+s2]+pv[0][i-1][s1]*pv[1][i+1][s2])%mod;
        for(int j=l[son[p][i]];j<=r[son[p][i]];++j)
            for(int k=sl[i-1]+tsl;k<=sr[i-1]+tsr;++k)
                ps[p][j+1]=(ps[p][j+1]+pt[k]*ps[son[p][i]][j]%mod*ny[k+j]%mod*j)%mod,
                pe[son[p][i]]=(pe[son[p][i]]+pt[k]*ps[son[p][i]][j]%mod*ny[k+j]%mod*j)%mod;
        for(int k=sl[i-1]+tsl;k<=sr[i-1]+tsr;++k) pt[k]=0;
        for(int s=tsl;s<=tsr;++s)
            for(int j=l[son[p][i]];j<=r[son[p][i]];++j)
                pv[1][i][s+j]=(pv[1][i][s+j]+pv[1][i+1][s]*ps[son[p][i]][j])%mod;
        tsl+=l[son[p][i]]; tsr+=r[son[p][i]];
    }
    for(int i=1;i<=son[p].size()-1;++i)
        for(int s=sl[i];s<=sr[i];++s) pv[0][i][s]=0;
    tsl=tsr=pv[1][son[p].size()][0]=0;
    for(int i=son[p].size()-1;i>=1;i--){
        tsl+=l[son[p][i]]; tsr+=r[son[p][i]];
        for(int s=tsl;s<=tsr;++s) pv[1][i][s]=0;
    }
}
inline int qpow(int a,int b){
    int ret=1;
    for(;b;b>>=1,a=a*a%mod)
        (b&1)&&(ret=ret*a%mod);
    return ret;
}
bool eend;
signed main(){
    if(online)
        freopen("recollector.in","r",stdin),
        freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0); ny[0]=1;
    //cerr<<abs((int)(&ebegin)-(int)(&eend))<<endl;
    /*
    正解时间复杂度应该是 O(n^2) 的。
    先考虑有没有合理的部分分？
    注意到树和树之间是独立的，除非出现子树关系。
    于是一个可能合理的想法是树形 DP？
    考虑使用 dp_{i,j} 表示贡献，p_{i,j} 表示概率。
    然后进行转移。

    套路的，我们考虑每一个节点按照顺序合并子结点。
    这似乎不太合理：我们是依赖子树的实链长度的。
    但是实链长度本来就不是固定的，肯定还是要合并。
    我们在转移的时候临时数组为 dp_{s,j}，
    表示实链长度和为 s，当前实链长度为 j 的贡献/概率。
    s 和 j 都是 O(n) 的。
    猜测总时间复杂度是 O(n^3) 的了。
    这是一个不困难的 40pts。

    每一个位置的 s 都有严格的上下界。
    上界就是各个子树的重链长度之和，下界就是轻链长度之和。
    j 的话就是把上述的各种长度的最大值。

    为了方便实现，我们可以再加一维，表示是否选择了值。
    那就可以拆成两部分数组转移了：
    dp_s： 和为 s 时的贡献/概率。
    对于前缀和后缀都做一遍这个东西。
    然后枚举被选择的点。
    此时前后缀对于特定的和的贡献是固定的。
    然后再枚举这个点和两边的和到底各是多少，进行转移。
    似乎有 n^2 的上界，但是我不会分析。
    不过能保证亚于 n^3。

    转换一下思路：对于每一条边，统计他作为重边的概率。
    确实每一条边之间并不独立，但是贡献统计上是独立的，可以分别算。
    我们只需要每一个点的重链长度及其概率就行了，不需要即时统计贡献。

    big sample7:
    real    0m0.286s
    user    0m0.228s
    sys     0m0.037s
    Time *5+ pass
    stderr: 601641312 (about 600MiB pass)
    dynamic son = O(n) ignore Mem pass

    EXP: 80~100pts
    log at 10:05
    */
    for(int i=1;i<=5000;++i) ny[i]=qpow(i,mod-2);
    for(cin>>c>>t;t;t--){
        for(int i=1;i<=n;++i) son[i].clear();
        for(int i=1;i<=n;++i) pe[i]=0;
        for(int i=1;i<=n;++i)
            for(int j=l[i];j<=r[i];++j)
                ps[i][j]=0;
        cin>>n; ans=0;
        for(int i=1,l,r;i!=n;++i)
            cin>>l>>r,
            son[l].emplace_back(r),
            son[r].emplace_back(l);
        dfs(1,0);
        for(int i=2;i<=n;++i)
            ans=(ans+(1-pe[i])*sz[i])%mod;
        cout<<(ans+mod)%mod<<endl;
    }
}