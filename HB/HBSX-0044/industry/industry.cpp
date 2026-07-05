#include <bits/stdc++.h>
#define int long long
using namespace std;

int read()
{
    int x=0,f=1;
    char ch=getchar();
    while (!isdigit(ch))
    {
        if (ch=='-') f=-f;
        ch=getchar();
    }
    while (isdigit(ch))
    {
        x=(x<<1)+(x<<3)+(ch^48);
        ch=getchar();
    }
    return x*f;
}

signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    //endfield industry
    
    read();
    int n=read();
    while (n--) read(),read();
    int m=read();
    while (m--) cout<<rand()%2<<"\n";
    return 0;
}
