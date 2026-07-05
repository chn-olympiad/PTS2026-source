#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5e5+7,MOD=998244353;
ll C,T,n,m,a[1000005],b[1000005];
vector<int> ve[1000005];
int read()
{
    int inp=0,sign=1;
    char ch=getchar();
    while(ch<'0'||ch>'9')
    {
        if(ch=='-') sign=-1;
        ch=getchar();
    }
    while(ch>='0'&&ch<='9')
    {
        inp=inp*10+ch-'0';
        ch=getchar();
    }
    return inp*sign;
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    C=read(),T=read();
    while(T--)
    {
        n=read(),m=read();
        int k=0,l=0;
        for(int i=1;i<=n;i++) a[i]=read(),k^=a[i];
        for(int i=1;i<=m;i++) b[i]=read(),l^=b[i];
        if(k!=l||n<m)
        {
            cout<<"No"<<'\n';
            continue;
        }
        cout<<"Yes"<<'\n';
        for(int i=1;i<=n-m;i++) cout<<1<<' ';
        cout<<'\n';
    }
    return 0;
}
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
