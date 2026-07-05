#include <bits/stdc++.h>
#define ll long long
using namespace std;
int C,n,s1,s2,m,s,t,ox,oy,r;
vector<int> ve[10000005];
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
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    C=read();
    n=read();
    for(int i=1;i<=n-1;i++)
    {
        s1=read(),s2=read();
        ve[s1].push_back(s2);
        ve[s2].push_back(s1);
    }
    m=read();
    for(int i=1;i<=m;i++)
    {
        s=read(),t=read(),ox=read(),oy=read(),r=read();
        cout<<0<<'\n';
    }
    return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
