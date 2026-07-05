#include <bits/stdc++.h>
#define pb push_back
using namespace std;
typedef long long ll;
typedef vector<int> vi;

const int N=255;
int n,m,a[N],b[N];

namespace sub1 {
    const int _N=25;
    int c[_N]; vi ans; bool tg;

    void dfs(int l,int r,vi qwq) {
        if(tg) return ;
        if(r-l+1==m) {
            bool ok=true;
            for(int i=l,j=1;i<=r;++i,++j) ok&=(c[i]==b[j]);
            if(ok) tg=true,ans=qwq;
            return ;
        }
        int d[_N<<1];
        for(int i=l;i<=r;++i) d[i]=c[i];
        c[l-1]=c[r]^c[r-1];
        qwq.pb(2); dfs(l-1,r-2,qwq);
        for(int i=l;i<=r;++i) c[i]=d[i];
        c[r+1]=c[l]^c[l+1];
        qwq.pop_back(); qwq.pb(1); dfs(l+2,r+1,qwq);
    }

    void solve() {
        for(int i=1;i<=n;++i) c[i+n]=a[i];
        tg=false; dfs(n+1,n+n,vi());
        if(tg) {
            printf("Yes\n");
            for(auto u:ans) printf("%d ",u);
            printf("\n");
        }
        else printf("No\n");
    }
};

namespace sub2 {
    map<vi,bool> mp;
    vi ans; bool tg;
    
    void solve(vi v,vi qwq) {
        if(mp.count(v) || tg) return ;
        mp[v]=true;
        if(v.size()==n) {
            int g[2]={};
            for(int i=1;i<=n;++i) g[v[i-1]]^=a[i];
            if(g[0]!=b[1] || g[1]!=b[2]) return ;
            ans=qwq; tg=true; return ;
        }
        vi ov; ov.clear();
        for(int i=1;i<v.size();++i) ov.pb(v[i]); ov.pb(v[0]); ov.pb(v[0]);
        qwq.pb(2); solve(ov,qwq);
        qwq.pop_back();
        ov.clear();
        ov.pb(v.back()); ov.pb(v.back()); for(int i=0;i+1<v.size();++i) ov.pb(v[i]); 
        qwq.pb(1); solve(ov,qwq);
    }

    void solve() {
        mp.clear(); tg=false;
        solve((vi){0,1},vi());
        if(tg) {
            printf("Yes\n");
            reverse(ans.begin(),ans.end());
            for(auto u:ans) printf("%d ",u);
            printf("\n");
        }
        else printf("No\n");
    }
};

namespace sub {
    map<vi,bool> mp;
    vi ans; bool tg;
    int p[N<<1],va[N<<1];
    int lg[N];

    void solve(vi v,vi qwq,vi cnt) {
        if(mp.count(v) || tg) return ;
        mp[v]=true;
        if(v.size()==n) {
            int g[N]={};
            for(int i=0;i<n;++i) g[v[i]]^=a[i+1];
            for(int i=1;i<=m;++i) if(g[i]!=b[i]) return ;
            ans=qwq; tg=true; return ;
        }
        vi ov; ov.clear();
        for(int i=1;i<v.size();++i) ov.pb(v[i]); ov.pb(v[0]); ov.pb(v[0]);
        qwq.pb(2); ++cnt[v[0]-1]; if(cnt[v[0]-1]<=lg[v[0]]) solve(ov,qwq,cnt); 
        qwq.pop_back(); --cnt[v[0]-1];
        ov.clear(); ++cnt[v.back()-1];
        ov.pb(v.back()); ov.pb(v.back()); for(int i=0;i+1<v.size();++i) ov.pb(v[i]); 
        qwq.pb(1); if(cnt[v.back()-1]<=lg[v.back()]) solve(ov,qwq,cnt);
    }

    void solve() {
        mp.clear(); tg=false;
        vi st; st.clear();
        for(int i=1;i<=m;++i) st.pb(i); 
        for(int i=1;i<=n;++i) va[i]=va[i+n]=a[i];
        for(int i=1;i<=n*2;++i) va[i]^=va[i-1];
        memset(lg,0,sizeof lg);
        for(int i=1;i<=n;++i) for(int j=i;j<=i+n-1;++j) for(int k=1;k<=m;++k) if(b[k]==(va[i-1]^va[j])) lg[k]=max(lg[k],j-i+1);
        int s=0; for(int i=1;i<=m;++i) s+=lg[i];
        int mn=1e9; for(int i=1;i<=m;++i) mn=min(mn,lg[i]);
        if(s<n || !mn) { printf("No\n"); return ; }
        solve(st,vi(),vi(m,1));
        if(tg) {
            printf("Yes\n");
            reverse(ans.begin(),ans.end());
            for(auto u:ans) printf("%d ",u);
            printf("\n");
        }
        else printf("No\n");
    }
};

void wk() {
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i) scanf("%d",&a[i]);
    for(int i=1;i<=m;++i) scanf("%d",&b[i]);
    if(n<=16) { sub1::solve(); return ; }
    if(m==1) {
        int w=0;
        for(int i=1;i<=n;++i) w^=a[i];
        if(w==b[1]) {
            printf("Yes\n");
            for(int i=1;i<n;++i) printf("1 ");
            printf("\n");
        }
        else printf("No\n");
        return ;
    }
    if(m==2) { sub2::solve(); return ; }
    sub::solve();
}

signed main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c,t; scanf("%d%d",&c,&t);

    for(;t--;) wk();

    return 0;
}