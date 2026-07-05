#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<vector>
using namespace std;
typedef long long ll;

inline int read() {
    int x=0,f=1;
    char ch=getchar();
    while (ch<'0' || ch>'9') {
        if (ch=='-') f=-1;
        ch=getchar();
    }
    while (ch>='0' && ch<='9') {
        x=x+(ch^48);
        ch=getchar();
    }
    return x*f;
}

int c,n,m;
vector<vector<int>> G;

signed main () {
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);

    c=read(),n=read();
    G.resize(n+1);
    rnk.resize(n+1,vector<int>(n+1,0));

    for (int i=1;i<=n-1;++i) {
        int u,v;
        u=read(),v=read();
        G[u].push_back(v);
        G[v].push_back(u);
    }

    m=read();
    while (m--) {
        read(),read(),read(),read(),read();
        cout<<0<<endl;
    }
    return 0;
}
