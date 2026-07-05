#include <bits/stdc++.h>
using namespace std;
const int N=210;
const int M=3010;
typedef long long ll;
const int inf=1e9;

int cid,T;
int n,k;
int a[N];

namespace BF{
    bool chk(int len,int msk) {
        int cnt=0;
        bool flag=0;
        for(int i=1;i<=len;i++) {
            for(int j=i;j<=len;j++) {
                if(j-i<n) {
                    if((msk>>j-1&1)>a[j-i+1]) break;
                    if((msk>>j-1&1)<a[j-i+1]) {
                        cnt+=len-j+1;
                        break;
                    }
                    if(j-i+1<n) cnt++;
                    else flag=1;
                }
                else break;
            }
        }
        return flag && cnt==k;
    }

    int calc(int len) {
        for(int i=0;i<1<<len;i++) {
            if(chk(len,i)) return i;
        }
        return -1;
    }
    
    void solve() {
        for(int i=1;i<=15;i++) {
            int val=calc(i);
            if(val==-1) continue;
            for(int j=0;j<i;j++) printf("%d",val>>j&1);printf("\n");
            return ;
        }
        printf("Impossible\n");
    }
}

namespace Sub0{
    int f[M];
    pair<int,int> dp[M];

    void solve() {
        for(int i=1;i<=k;i++) {
            f[i]=0;
            for(int j=1;j<n && j<=i;j++) f[i]+=i-j+1;
        }
        if(f[n]>k) {
            printf("Impossible\n");
            return ;
        }
        for(int i=1;i<=k;i++) dp[i]={inf,0};
        for(int i=1;i<=k;i++) {
            for(int j=1;f[j]<=i;j++) {
                if(dp[i-f[j]].first+j+1<=dp[i].first) {
                    dp[i].first=dp[i-f[j]].first+j+1;
                    dp[i].second=j;
                }
            }
        }
        while(k>0) {
            int ps=dp[k].second;
            for(int i=1;i<=ps;i++) printf("0");
            k-=f[ps];
            if(k) printf("1");
        }
        printf("\n");
    }
}

namespace Sub1{
    int f[M];
    pair<int,pair<int,bool> > dp[M];

    void solve() {
        for(int i=1;i<=k;i++) {
            f[i]=0;
            for(int j=1;j<n && j<=i;j++) f[i]+=i-j+1;
        }
        // vector<
    }
}

int main() {
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    scanf("%d%d",&cid,&T);
    while(T--) {
        scanf("%d%d",&n,&k);
        for(int i=1;i<=n;i++) scanf("%1d",&a[i]);
        if(cid>=1 && cid<=3) {
            BF::solve();
            continue;
        }
        if(cid>=4 && cid<=6) {
            Sub0::solve();
            continue;
        }
        if(cid>=7 && cid<=9) {
            Sub1::solve();
            continue;
        }
    }
    return 0;
}
