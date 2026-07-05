#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ull unsigned long long
#define fir first
#define sec second
#define ls(x) (x<<1)
#define rs(x) (x<<1|1)
#define lowbit(x) ((x)&(-x))
const int mod=1e9+7;
const int N=250+10;
const int hs_base=331;
int Tid,T;
int n,m,a[N],b[N];
int dq[2*N];
void solve()
{
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    for(int i=0;i<(1<<(n-m));i++)
    {
        int l=17,r=16+n;
        for(int j=l;j<=r;j++) dq[j]=a[j-16];
        for(int o=1;o<=n-m;o++)
        {
            if((i>>(o-1))&1)
            {
                int x=dq[r],y=dq[r-1];
                r-=2;
                dq[--l]=(x^y);
            }
            else
            {
                int x=dq[l],y=dq[l+1];
                l+=2;
                dq[++r]=(x^y);
            }
        }
        int ok=1;
        for(int j=l;j<=r;j++)
        {
            if(dq[j]!=b[j-l+1])
            {
                ok=0;
                break;
            }
        }
        if(ok)
        {
            cout<<"Yes\n";
            for(int o=1;o<=n-m;o++) cout<<(((i>>(o-1))&1)+1)<<" ";
            cout<<"\n";
            return;
        }
    }
    cout<<"No\n";
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>Tid>>T;
    while(T--)
    {
        solve();
    }
}
