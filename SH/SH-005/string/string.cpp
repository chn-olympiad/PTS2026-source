#include <bits/stdc++.h>
using namespace std;
int c,t,n,k;
char s[210];
namespace A {
    bool flg,flg2;
    int cnt;
    char t[20],t2[20];
    inline void solve() {
        for (int len=n;len<=15;++len) for (int i=0;i<(1<<len);++i) {
            for (int j=1;j<=len;++j) t[j]=i>>j-1&1^48;
            flg=0;
            for (int j=0;j<=len-n;++j) {
                flg2=1;
                for (int k=1;k<=n;++k) flg2&=s[k]==t[j+k];
                flg|=flg2;
            }
            if (!flg) continue;
            cnt=0;
            for (int l=1;l<=len;++l) for (int r=l;r<=len;++r) {
                memcpy(t2+1,t+l,r-l+1);
                t2[r-l+2]=0;
                cnt+=strcmp(t2+1,s+1)<0;
            }
            if (cnt==k) {
                t[len+1]=0;
                cout<<t+1<<'\n';
                return;
            }
        }
        cout<<"Impossible\n";
    }
}
namespace B {
    int m,cnt,f[2010],pre[2010];
    const int inf=0x3f3f3f3f;
    inline void solve() {
        if (n==1) {
            cout<<"Impossible\n";
            return;
        }
        m=(n+2)*(n-1)/2;
        if (k<m) {
            cout<<"Impossible\n";
            return;
        }
        f[m]=0;
        for (int i=m+1;i<=k;++i) {
            f[i]=inf;
            if (i-n+1>=m&&f[i]>f[i-n+1]+1) {
                f[i]=f[i-n+1]+1;
                pre[i]=1;
            }
            for (int j=n-1;j>=2;--j) if (i-j*(j-1)/2>=m&&f[i]>f[i-j*(j-1)/2]+j) {
                f[i]=f[i-j*(j-1)/2]+j;
                pre[i]=j;
            }
        }
        cout<<s+1;
        for (int i=k;i!=m;) {
            if (pre[i]==1) {
                cout<<'0';
                i-=n-1;
            }
            else {
                cout<<'1';
                for (int j=1;j<pre[i];++j) cout<<'0';
                i-=pre[i]*(pre[i]-1)/2;
            }
        }
        cout<<'\n';
    }
}
int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>c>>t;
    for (int _=1;_<=t;++_) {
        cin>>n>>k>>s+1;
        if (c<=3) A::solve();
        else if (c<=6) B::solve();
    }
}