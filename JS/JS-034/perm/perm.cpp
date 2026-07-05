#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
#define test(x) cerr << "Test: " << (x) << '\n'
void init(int c, int t) {
    return ;
}
const int N=3e4+19;
int pre[N], suf[N];
int Q(int x,int y) {
    return query(x-1,y-1);
}
struct DSU {
    int f[N];
    void init(int n) {
        for (int i=1;i<=n;++i) f[i]=i;
    }
    int find(int x) {
        return f[x]==x?x:f[x]=find(f[x]);
    }
    void merge(int x) {
        f[find(x)]=find(x+1);
    }
} dsu;
int a[N], A[N], B[N];
void solve(int l,int r,int x) {
    // test(r-l+1);
    for (int i=l;i<=r;++i) {
        int o=dsu.find(x); a[o]=i;
        dsu.merge(o);
    }
}
std::vector<int> perm(int n) {
    suf[1]=pre[n]=n;
    int o1=0,o2=0;
    dsu.init(n+1);
    for (int i=0;i<=n+1;++i) a[i]=-1;
    vector<int> ans(n);
    int p=0;
    for (int i=2;i<=n;++i) {
        suf[i]=Q(i,n);
        if (suf[i]!=suf[i-1]) a[i-1]=suf[i],A[++o1]=i-1;
        if (a[i-1]==0) {
            p=i-1; break;
        }
    }
    for (int i=n-1;i>=p;--i) {
        pre[i]=Q(1,i);
        if (pre[i]!=pre[i+1]) a[i+1]=pre[i],B[++o2]=i+1;
    } B[++o2]=p; // test(o1); test(o2);
    // test(A[1]);
    int L=p,R=p; dsu.merge(p);
    while (L!=1 || R!=n) {
        if (o1==1 || (o2!=1 && a[A[o1-1]]>a[B[o2-1]])) {
            solve(max(a[L],a[R])+1,a[B[o2-1]]-1,L); R=B[--o2];
            dsu.merge(R);
        } else {
            solve(max(a[L],a[R])+1,a[A[o1-1]]-1,L); L=A[--o1];
            dsu.merge(L);
        }
    }
    solve(max(a[L],a[R])+1,n-1,1); // test(R);
    for (int i=0;i<n;++i) ans[i]=a[i+1];
    return ans;
}
/*
g++ grader.cpp A.cpp -o perm -std=gnu++14 -O2 -static &&./perm
*/

/*
蝉时雨 化成淡墨渲染暮色
渗透着 勾勒出足迹与车辙
欢笑声 与漂浮的水汽饱和
隔着窗 同城市一并模糊了

拨弄着 旧吉他 哼着四拍子的歌
回音中 一个人 仿佛颇悠然自得
等凉雨 的温度 将不安燥热中和
寻觅着 风的波折
*/