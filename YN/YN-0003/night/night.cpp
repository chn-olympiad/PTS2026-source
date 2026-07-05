#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=506;
ll Tid,T,n,m,a[N],b[N],c[N],d[N];
bool bo;

void dfs(ll x){
    if (bo){
        return;
    }
    if (x>n-m){
        ll L=n,R=n+n-1;
        for (ll i=L;i<=R;i++){
            d[i]=a[i-n+1];
        }
        for (ll i=1;i<=n-m;i++){
            if (c[i]==2){
                d[--L]=d[R]^d[R-1];
                d[R]=d[R-1]=0;
                R-=2;
            }else{
                d[++R]=d[L]^d[L+1];
                d[L]=d[L+1]=0;
                L+=2;
            }
        }
        for (ll i=L;i<=R;i++){
            if (b[i-L+1]!=d[i]){
                return;
            }
        }
        bo=1;
        //for (ll i=L;i<=R;i++){
        //    cout << d[i] << " ";
        //}
        return;
    }
    c[x]=2;
    dfs(x+1);
    if (bo){
        return;
    }
    c[x]=1;
    dfs(x+1);
    if (bo){
        return;
    }
}
int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    //freopen("night2.in","r",stdin);
    //freopen("c.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin >> Tid >> T;
    while(T--){
        cin >> n >> m;
        for (ll i=1;i<=n;i++){
            cin >> a[i];
        }
        for (ll i=1;i<=m;i++){
            cin >> b[i];
        }
        if (m==1){
            ll res=0;
            for (ll i=1;i<=n;i++){
                res^=a[i];
            }
            if (res!=b[1]){
                cout << "No\n";
            }else{
                cout << "Yes\n";
                for (ll i=1;i<n;i++){
                    cout << 1 << " ";
                }
                cout << "\n";
            }
        }else{
            bo=0;
            dfs(1);
            if (bo){
                cout << "Yes\n";
                for (ll i=1;i<=n-m;i++){
                    cout << c[i] << " ";
                }
                cout << "\n";
            }else{
                cout << "No\n";
            }
        }
    }
    return 0;
}
