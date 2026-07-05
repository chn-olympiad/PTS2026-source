#include<bits/stdc++.h>
#include"perm.h"
#define inf 0x3f3f3f3f
#define infll 0x3f3f3f3f3f3f3f3f
using namespace std;

namespace IO{
    template<typename Tp> void read(Tp &x){
        x=0;int f=1;char c=getchar();
        while(c<'0'||c>'9') f=(c=='-'?-f:f),c=getchar();
        while(c>='0'&&c<='9') x=x*10+(c^48),c=getchar();
        x*=f;
    }

    template<typename Tp> void printsingle(Tp x){(x<10)?(putchar(x^48)):(printsingle(x/10),putchar((x%10)^48));}
    template<typename Tp> void print(Tp x){if(x<0)x=-x,putchar('-');printsingle(x);}
    template<typename Tp> void println(Tp x){print(x),putchar(0xa);}
}

void init(int c,int t){
    #ifdef TakanashiHoshino
    // freopen("../day2/xxx/xxx.in","r",stdin);
    // freopen("../day2/xxx/xxx.out","w",stdout);
    #else
    // freopen("perm.in","r",stdin);
    // freopen("perm.out","w",stdout);
    #endif
}

map<pair<int,int>,int> mp;
int Query(int l,int r){
    if(l>r) swap(l,r);
    if(mp.count({l,r})) return mp[{l,r}];
    return mp[{l,r}]=query(l,r);
}

int a[30010],b[30010];
void solve(int l,int r,int qpos,int *ar){
    int ql=Query(l,qpos),qr=Query(r,qpos);
    if(ql==qr){
        for(int i=l;i<=r;i++) ar[i]=ql;
        return;
    }
    ar[l]=ql,ar[r]=qr;
    int mid=(l+r)>>1;
    solve(l,mid,qpos,ar);
    solve(mid+1,r,qpos,ar);
}

std::vector<int> perm(int n){
    mp.clear();
    mp[{0,n-1}]=n;
    for(int i=0;i<n;i++) a[i]=b[i]=0;

    std::vector<int> ans(n,-1);

    int poszero=-1;
    for(int i=n-1;i>=0&&poszero==-1;i--){
        b[i]=Query(0,i);
        if(!b[i]) poszero=i+1;
    }

    for(int i=poszero;i>=0;i--) a[i]=Query(i,n-1);
    ans[poszero]=0;

    set<int> s;
    for(int i=1;i<n;i++) s.insert(i);

    for(int i=poszero+1;i<n ;i++) if(b[i-1]!=b[i]) ans[i]=b[i-1],s.erase(b[i-1]);
    for(int i=poszero-1;i>=0;i--) if(a[i+1]!=a[i]) ans[i]=a[i+1],s.erase(a[i+1]);

    for(int i=0;i<n;i++){
        if(ans[i]!=-1) continue;
        auto it=s.lower_bound(i<poszero?a[i]:b[i]);
        ans[i]=*it;
        s.erase(it);
    }

    return ans;
}

/*

g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static -DTakanashiHoshino -Wall -Wextra -Wshadow 
./perm < ../day2/perm/perm3.in

Password: TeamA$2026SX_Day2*AC~

By AeeE5x
    -Forever.-

怀着孤独唱着歌 / 这串电子音 / 是连接起你我的魔法

*/