//至于具体的测试方法,自然是由你回答小绯的询问。相信你不会拒绝的!
#include<bits/stdc++.h>
using namespace std;

int read()
{
    int sum=0,f=1;
    char ch=getchar_unlocked();
    while(ch<'0' || ch>'9')
    {
        if(ch=='-') f=-1;
        ch=getchar_unlocked();
    }
    while('0'<= ch && ch<='9')
    {
        sum=sum*10+(ch-'0');
        ch=getchar_unlocked();
    }
    return sum*f;
}

int CASEID,n,m;
signed main()
{
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    CASEID=read();
    while(n--)
    {
        read();read();
    }
    m=read();
    while(m--)
    {
        cout<<rand()%2<<'\n';
    }
    return 0;
}
/*
g++ -o test -std=gnu++14 -O2 -static industry.cpp && ./test
*/