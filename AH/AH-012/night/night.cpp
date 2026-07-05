#include <bits/stdc++.h>
#define ll long long
#define up(i,a,b) for (int i=(a);i<=(b);i++)
#define down(i,a,b) for (int i=(a);i>=(b);i--)
using namespace std;
const int N=505;
int n,m,a[N],b[N];

namespace solve1{
    int p[N],l,r;
    bool check(int mk){
        l=n,r=l+n-1;
        up(i,1,n) p[l+i-1]=a[i];
        up(i,1,n-m){
            if (mk>>i-1&1){
                int x=(p[l]^p[l+1]);
                l+=2;
                p[++r]=x;
            }
            else{
                int x=(p[r]^p[r-1]);
                r-=2;
                p[--l]=x;
            }
        }
        up(i,1,m){
            if (b[i]!=p[l+i-1]) return false;
        }
        return true;
    }
    void solve(){
        cin>>n>>m;
        up(i,1,n) cin>>a[i];
        up(i,1,m) cin>>b[i];
        int cnt=n-m;
        up(i,0,(1<<cnt)-1){
            if (check(i)){
                cout<<"Yes\n";
                up(j,1,cnt){
                    int x=(i>>j-1&1);
                    cout<<x+1<<' ';
                }
                cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
}

namespace solve2{
    void solve(){
        cin>>n>>m;
        up(i,1,n) cin>>a[i];
        up(i,1,m) cin>>b[i];
        int x=0;
        up(i,1,n) x^=a[i];
        if (m==1&&x==b[1]){
            cout<<"Yes\n";
            up(i,1,n-m) cout<<1<<' ';
            cout<<'\n';
        }
        else cout<<"No\n";
    }
}

int main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int c,t;cin>>c>>t;
    while (t--){
        if (c<=2) solve1::solve();
        else solve2::solve();
    }
    return 0;
}
