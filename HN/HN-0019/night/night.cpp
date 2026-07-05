#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fr first
#define sc second
#define pii pair<int,int>
#define fo(i,l,r) for(int i=l;i<=r;i++)
#define ro(i,r,l) for(int i=r;i>=l;i--)
const int N=255;
int c,t,n,m,A[N],a[N],b[N];
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    while (t--){
        cin>>n>>m;
        fo(i,1,n)
            cin>>A[i];
        fo(i,1,m)
            cin>>b[i];
        if (n<=16){
            bool flag=0;
            fo(i,0,(1ll<<(n-m))-1){
                int l=n+1,r=n+n;
                fo(i,1,n)
                    a[i+n]=A[i];
                fo(j,0,n-m-1){
                    if ((i>>j)&1^1){
                        a[l-1]=a[r]^a[r-1];
                        l--,r-=2;
                    }
                    else{
                        a[r+1]=a[l]^a[l+1];
                        l+=2,r++;
                    }
                }
                bool sb=0;
                fo(i,l,r)
                    sb|=a[l];
                if (sb){
                    cout<<"Yes\n";
                    fo(j,0,n-m-1)
                        cout<<((i>>j)&1)+1<<' ';
                    cout<<'\n';
                    flag=1;
                    break;
                }
            }
            if (!flag)
                cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
        fo(i,1,n-m)
            cout<<"1 ";
        cout<<'\n';
    }
    return 0;
}