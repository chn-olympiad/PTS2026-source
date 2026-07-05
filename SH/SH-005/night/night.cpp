#include <bits/stdc++.h>
using namespace std;
int c,t,n,m,p,a[260],b[260],sa[260],p1,p2,p3,q1,q2,q3,pl[260],st[260],tt;
bool f[260][260][260][3],g[260][260][260][3],f2[260][260][260],g2[260][260][260],flg;
namespace M1 {
    int xsum;
    inline void solve() {
        xsum=0;
        for (int i=1;i<=n;++i) xsum^=a[i];
        if (b[1]==xsum) {
            cout<<"Yes\n";
            if (n==1) cout<<'\n';
            for (int i=1;i<=n-m;++i) cout<<'1'<<" \n"[i==n-m];
        }
        else cout<<"No\n";
    }
}
namespace BF {
    int x[210],l,r;
    bool flg;
    inline void solve() {
        for (int i=0;i<(1<<n-m);++i) {
            l=101;
            r=n+100;
            memcpy(x+101,a+1,n<<2);
            for (int j=1;j<=n-m;++j) if (i>>j-1&1) {
                x[++r]=x[l]^x[l+1];
                l+=2;
            }
            else {
                x[--l]=x[r]^x[r-1];
                r-=2;
            }
            flg=1;
            for (int j=1;j<=m;++j) flg&=x[l+j-1]==b[j];
            if (flg) {
                cout<<"Yes\n";
                if (n==m) cout<<'\n';
                for (int j=1;j<=n-m;++j) cout<<2-(i>>j-1&1)<<" \n"[j==n-m];
                return;
            }
        }
        cout<<"No\n";
    }
}
inline bool chk(bool *x) {
    return x[0]|x[1]|x[2];
}
inline void check(vector<int> x) {
    int n=x.size();
    cout<<"Yes\n";
    for (int i=0;i<n;++i) cout<<x[i]<<" \n"[i==n-1];
    if (!n) cout<<'\n';
}
inline vector<int> merge(pair<vector<int>,vector<int>> x) {
    vector<int> ans=x.first;
    int n=x.second.size();
    for (int i=0;i<n;++i) ans.push_back(x.second[i]);
    return ans;
}
inline pair<vector<int>,vector<int>> packf(int l,int r,int k) {
    pl[k]=r;
    pl[0]=l-1;
    if (f[l][r][k][2]) st[k]=2;
    else if (f[l][r][k][1]) st[k]=1;
    for (int i=k-1;i;--i) if (st[i+1]==1) {
        pl[i]=pl[i+1]-1;
        if (f[l][pl[i]][i][1]) st[i]=1;
    }
    else if (st[i+1]==0) {
        pl[i]=pl[i+1]-4;
        while ((sa[pl[i]]^sa[pl[i+1]])!=b[i+1]) pl[i]-=3;
    }
    else {
        pl[i]=pl[i+1]-4;
        while ((sa[pl[i]]^sa[pl[i+1]])!=b[i+1]) pl[i]-=3;
        if (f[l][pl[i]][i][2]) st[i]=2;
        else if (f[l][pl[i]][i][1]) st[i]=1;
    }
    vector<int> pre,suf;
    p=k;
    while (p&&st[p]==2) --p;
    for (int i=k;i>p;--i) {
        tt=pl[i]-pl[i-1];
        while (tt>4) {
            suf.push_back(2);
            suf.push_back(2);
            suf.push_back(1);
            tt-=3;
        }
        suf.push_back(2);
        suf.push_back(2);
    }
    for (int i=p+1;i<=k;++i) suf.push_back(1);
    p=1;
    while (p<=k&&st[p]==0) ++p;
    for (int i=1;i<p;++i) {
        tt=pl[i]-pl[i-1];
        while (tt>4) {
            pre.push_back(1);
            pre.push_back(1);
            pre.push_back(2);
            tt-=3;
        }
        pre.push_back(1);
        pre.push_back(1);
    }
    for (int i=1;i<p;++i) pre.push_back(2);
    return {pre,suf};
}

pair<vector<int>,vector<int>> packg(int l,int r,int k) {
    pl[k]=r;
    pl[0]=l-1;
    if (f[l][r][k][2]) st[k]=2;
    else if (f[l][r][k][1]) st[k]=1;
    for (int i=k-1;i;--i) if (st[i+1]==1) {
        pl[i]=pl[i+1]-1;
        if (f[l][pl[i]][i][1]) st[i]=1;
    }
    else if (st[i+1]==0) {
        pl[i]=pl[i+1]-4;
        while ((sa[pl[i]]^sa[pl[i+1]])!=b[i+1]) pl[i]-=3;
    }
    else {
        pl[i]=pl[i+1]-4;
        while ((sa[pl[i]]^sa[pl[i+1]])!=b[i+1]) pl[i]-=3;
        if (f[l][pl[i]][i][2]) st[i]=2;
        else if (f[l][pl[i]][i][1]) st[i]=1;
    }
    vector<int> pre,suf;
    p=k;
    while (p&&st[p]==2) --p;
    for (int i=k;i>p;--i) {
        tt=pl[i]-pl[i-1];
        while (tt>4) {
            suf.push_back(2);
            suf.push_back(2);
            suf.push_back(1);
            tt-=3;
        }
        suf.push_back(2);
        suf.push_back(2);
    }
    for (int i=p+1;i<=k;++i) suf.push_back(1);
    p=1;
    while (p<=k&&st[p]==0) ++p;
    for (int i=1;i<p;++i) {
        tt=pl[i]-pl[i-1];
        while (tt>4) {
            pre.push_back(1);
            pre.push_back(1);
            pre.push_back(2);
            tt-=3;
        }
        pre.push_back(1);
        pre.push_back(1);
    }
    for (int i=1;i<p;++i) pre.push_back(2);
    return {pre,suf};
}
int main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>c>>t;
    for (int _=1;_<=t;++_) {
        cin>>n>>m;
        for (int i=1;i<=n;++i) cin>>a[i],sa[i]=sa[i-1]^a[i];
        for (int i=1;i<=m;++i) cin>>b[i];
        if (m==1) M1::solve();
        else if (n<=16) BF::solve();else{
        for (int i=1;i<=n;++i) for (int j=i;j<=n;++j) memset(f[i][j]+1,0,m*3);
        for (int i=1;i<=n;++i) for (int j=i;j<=n;++j) memset(g[i][j]+1,0,m*3);
        for (int i=1;i<=n;++i) for (int j=i;j<=n;++j) memset(f2[i][j]+1,0,m);
        for (int i=1;i<=n;++i) for (int j=i;j<=n;++j) memset(g2[i][j]+1,0,m);
        for (int i=1;i<=n;++i) for (int j=i;j<=n;++j) {
            if ((sa[j]^sa[i-1])==b[1]) {
                if (i==j) f[i][j][1][1]=1;
                else if ((j-i)%3==0) f[i][j][1][0]=1;
                else if ((j-i)%3==1) f2[i][j][1]=1;
            }
            if ((sa[j]^sa[i-1])==b[m]) {
                if (i==j) g[i][j][m][1]=1;
                else if ((j-i)%3==0) g[i][j][m][0]=1;
                else if ((j-i)%3==1) g2[i][j][m]=1;
            }
        }
        for (int j=1;j<=n;++j) for (int k=2;k<=m;++k) {
            if (a[j]==b[k]) for (int i=1;i<j;++i) f[i][j][k][1]|=f[i][j-1][k-1][0]|f[i][j-1][k-1][1];
            p=j-3;
            while (p>0&&(sa[j]^sa[p-1])!=b[k]) p-=3;
            if (p>0) for (int i=1;i<p;++i) {
                f[i][j][k][0]|=f[i][p-1][k-1][0];
                f[i][j][k][2]|=chk(f[i][p-1][k-1]);
            }
        }
        for (int i=n;i;--i) for (int k=1;k<m;++k) {
            if (a[i]==b[k]) for (int j=i+1;j<=n;++j) g[i][j][k][1]|=g[i+1][j][k+1][0]|g[i+1][j][k+1][1];
            p=i+3;
            while (p<=n&&(sa[p]^sa[i-1])!=b[k]) p+=3;
            if (p<=n) for (int j=p+1;j<=n;++j) {
                g[i][j][k][0]|=g[p+1][j][k+1][0];
                g[i][j][k][2]|=chk(g[p+1][j][k+1]);
            }
        }
        for (int j=1;j<=n;++j) for (int k=2;k<=m;++k) {
            p=j-1;
            while (p>0&&(sa[j]^sa[p-1])!=b[k]) p-=3;
            if (p>0) for (int i=1;i<p;++i) f2[i][j][k]|=f2[i][p-1][k-1];
        }
        for (int i=n;i;--i) for (int k=1;k<m;++k) {
            p=i+1;
            while (p<=n&&(sa[p]^sa[i-1])!=b[k]) p+=3;
            if (p<=n) for (int j=p+1;j<=n;++j) g2[i][j][k]|=g2[p+1][j][k+1];
        }
        flg=0;
        if (f[1][n][m][0]|f[1][n][m][1]|f[1][n][m][2]) flg=1;
        if (!flg&&f2[1][n][m]) flg=1;
        for (int i=1;i<n&&!flg;++i) for (int j=1;j<m;++j) {
            if (g2[1][i][j+1]&chk(f[i+1][n][j])) {
                flg=1;
                break;
            }
            p1=1;
            p2=2;
            p3=3;
            while (p1<=i&&sa[p1]!=b[j+1]) p1+=3;
            while (p2<=i&&sa[p2]!=b[j+1]) p2+=3;
            while (p3<=i&&sa[p3]!=b[j+1]) p3+=3;
            q1=n;
            q2=n-1;
            q3=n-2;
            while (q1>i&&(sa[n]^sa[q1-1])!=b[j+1]) q1-=3;
            while (q2>i&&(sa[n]^sa[q2-1])!=b[j+1]) q2-=3;
            while (q3>i&&(sa[n]^sa[q3-1])!=b[j+1]) q3-=3;
            if (p1<=i&&q2>i&&chk(f[i+1][q2-1][j])&&(g2[p1+1][i][j+2]||j==m-1&&sa[i]==b[j+1]&&i%3==1)) {
                flg=1;
                break;
            }
            if (p2<=i&&q3>i&&chk(f[i+1][q3-1][j])&&(g2[p2+1][i][j+2]||j==m-1&&sa[i]==b[j+1]&&i%3==2)) {
                flg=1;
                break;
            }
            if (p3<=i&&q1>i&&chk(f[i+1][q1-1][j])&&(g2[p3+1][i][j+2]||j==m-1&&sa[i]==b[j+1]&&i%3==0)) {
                flg=1;
                break;
            }
            if (chk(g[1][i][j+1])&f2[i+1][n][j]) {
                flg=1;
                break;
            }
            p1=1;
            p2=2;
            p3=3;
            while (p1<=i&&sa[p1]!=b[j]) p1+=3;
            while (p2<=i&&sa[p2]!=b[j]) p2+=3;
            while (p3<=i&&sa[p3]!=b[j]) p3+=3;
            q1=n;
            q2=n-1;
            q3=n-2;
            while (q1>i&&(sa[n]^sa[q1-1])!=b[j]) q1-=3;
            while (q2>i&&(sa[n]^sa[q2-1])!=b[j]) q2-=3;
            while (q3>i&&(sa[n]^sa[q3-1])!=b[j]) q3-=3;
            if (p2<=i&&q1>i&&chk(g[p2+1][i][j+1])&&(f2[i][q1-1][j-1]||j==1&&(sa[n]^sa[i])==b[j]&&(n-i)%3==1)) {
                flg=1;
                break;
            };
            if (p3<=i&&q2>i&&chk(g[p3+1][i][j+1])&&(f2[i][q2-1][j-1]||j==1&&(sa[n]^sa[i])==b[j]&&(n-i)%3==2)) {
                flg=1;
                break;
            }
            if (p1<=i&&q3>i&&chk(g[p1+1][i][j+1])&&(f2[i][q3-1][j-1]||j==1&&(sa[n]^sa[i])==b[j]&&(n-i)%3==0)) {
                flg=1;
                break;
            }
        }
        if (flg) {
            cout<<"Yes\n";
            if (n==m) cout<<'\n';
            for (int i=1;i<=n-m;++i) cout<<'1'<<" \n"[i==n-m];
        }
        else cout<<"No\n";}
    }
}