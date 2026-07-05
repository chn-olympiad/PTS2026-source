#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=255;
int aa[N],bb[N];
int xorqzh[N];
bool okl[N],okr[N];
bool dp[N][N];
int dq[N*20],l,r;
signed main() {
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    okr[1]=true;
    for(int i=2;i<N;++i)
        for(int j=1;j<i;++j)
            for(int k=1;k<i;++k) {
                okl[i] |= (okr[j] & okr[k]);
                okr[i] |= (okl[j] & okl[k]);
            }
    int c,T; cin >> c >> T;
    for(int te=1;te<=T;++te) {
        int n,m; cin >> n >> m;
        for(int i=1;i<=n;++i) cin >> aa[i];
        for(int i=1;i<=m;++i) cin >> bb[i];
        for(int i=1;i<=n;++i) xorqzh[i]=xorqzh[i-1] ^ aa[i];
        if(n==m) {
            bool flg=true;
            for(int i=1;i<=n;++i)
                if(aa[i]!=bb[i]) flg=false;
            if(flg) cout << "Yes\n\n";
            else cout << "No\n";
            continue;
        }
        if(m==1) {
            int eee=0;
            for(int i=1;i<=n;++i) eee ^= aa[i];
            if(eee!=bb[1]) cout << "No\n";
            else {
                cout << "Yes\n";
                for(int i=1;i<n;++i) cout << "1 ";
                cout << "\n";
            }
            continue;
        }
        else {
            bool ansfound=false;
            for(int i=0;i<(1 << (n-m));++i) {
                l=2500,r=2499;
				for(int j=1;j<=n;++j) dq[++r]=aa[j];
                for(int j=0;j<(n-m);++j)
                    if(i & (1 << j)) {
                        dq[++r]=dq[l] ^ dq[l+1];
                        l+=2;
                    }
                    else {
                        dq[--l]=dq[r] ^ dq[r-1];
                        r-=2;
                    }
                bool flag=true; int cnt=0;
                for(int i=l,j=1;i<=r;++i,++j)
                    if(dq[i]!=bb[j]) flag=false;
                if(flag) {
                    cout << "Yes\n";
                    for(int j=0;j<(n-m);++j)
                        if(i & (1 << j)) cout << "1 ";
                        else cout << "2 ";
                    cout << "\n";
                    ansfound=true;
                    break;
                }
            }
            if(!ansfound) cout << "No\n";
            continue;
        }
    }
    return 0;
}
