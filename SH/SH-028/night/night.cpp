#include<bits/stdc++.h>
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=1005;
int cid,_,n,m,a[N],b[N],ans[N],Ans[N],len,flgans;
void sv(int l,int r)
{
    if(flgans) return;
    if(r-l+1==m)
    {
        bool flg=0;
        for(int i=1;i<=m;i++)
        {
            if(b[i]!=a[l+i-1])
            {
                flg=1;
                break;
            }
        }
        if(!flg)
        {
            flgans=1;
            for(int i=1;i<=len;i++) Ans[i]=ans[i];
        }
        return;
    }
    ans[++len]=1;
    int ta=a[l],tb=a[l+1];
    a[r+1]=a[l]^a[l+1],a[l]=0,a[l+1]=0;
    sv(l+2,r+1);
    a[l]=ta,a[l+1]=tb,a[r+1]=0;
    len--;
    ans[++len]=2;
    ta=a[r-1],tb=a[r];
    a[l-1]=ta^tb,a[r-1]=0,a[r]=0;
    sv(l-1,r-2);
    len--,a[l-1]=0,a[r-1]=ta,a[r]=tb;
    return;
}
void solve()
{
    len=0,flgans=0;
    int x=0,y=0;
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>a[i],x^=a[i];
    for(int i=1;i<=m;i++) cin>>b[i],y^=b[i];
    if(x!=y)
    {
        cout<<"No\n";
        return;
    }
    if(m==1)
    {
        cout<<"Yes\n";
        for(int i=1;i<n;i++) cout<<1<<' ';
        cout<<'\n';
        return;
    }
    /*if(m==2)
    {
        bool flg=0;
        for(int i=1;i<=n;i++)
        {
            int res=0;
            for(int j=i;j<=n;j++)
            {
                res^=a[j];
                if(res==b[1]||res==b[2]) flg=1;
            }
        }
        if(!flg) cout<<"No\n";
        else cout<<"Yes\n";
        return;
    }*/
    for(int i=n+1;i<=2*n;i++) a[i]=a[i-n],a[i-n]=0;
    sv(n+1,2*n);
    if(!flgans) cout<<"No\n";
    else
    {
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++) cout<<Ans[i]<<' ';
        cout<<'\n';
    }
    for(int i=1;i<=N-5;i++) a[i]=0;
    return;
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>cid>>_;
    while(_--) solve();
    return 0;
}
//g++ night.cpp -o night -std=gnu++14 -O2 -static -Wall && ./night
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/