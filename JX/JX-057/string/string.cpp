#include <bits/stdc++.h>
#define debug(val) cerr<<"DEBUG: "#val" = "<<(val)<<"\n"
using namespace std;
typedef long long ll;
const ll mod=998244353;
const int N=5100,K=15;
int n,k;
int a[N],b[N];
void solve(){
    for (int m=n;m<=K;m++){
        if (m!=4) continue;
        for (int op=0;op<(1<<m);op++){
            int cnt=0;
            for (int i=0;i<m;i++){
                if ((op>>i)&1) b[i+1]=1;
                else b[i+1]=0;
            }
            bool flag=0;
            for (int l=1;l+n-1<=m;l++){
                int r=l+n-1;
                bool ok=1;
                for (int i=l;i<=r;i++){
                    if (b[i]!=a[i-l+1]) ok=0;
                }
                if (ok) flag=1;
            }
            if (!flag) continue;
            for (int l=1;l<=m;l++){
                for (int r=l;r<=m;r++){
                    int len=r-l+1;
                    if (len<n) cnt++;
                    if (len==n){
                        for (int i=1;i<=n;i++){
                            if (b[l+i]<a[i]){
                                cnt++;
                                break;
                            }
                        }
                    }
                }
            }
            if (cnt==k){
                for (int i=1;i<=m;i++) printf("%d",b[i]);
                printf("\n");
                return;
            }
        }
    }
    printf("Impossible\n");
    return;
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,Tcs;
    scanf("%d%d",&c,&Tcs);
    while (Tcs--){
        scanf("%d%d",&n,&k);
        string s;
        cin >> s;
        for (int i=1;i<=n;i++){
            a[i]=(s[i-1]-'0');
        }
        solve();
    }
    return 0;
}

