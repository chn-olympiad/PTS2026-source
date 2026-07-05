#include<bits/stdc++.h>
using namespace std;

inline int rd()
{
    int x=0,f=1;
    char c=getchar();
    while( !isdigit(c) ) f=c=='-'?-1:1,c=getchar();
    while( isdigit(c) ) x=x*10+c-'0',c=getchar();
    return x*f;
}
int C,T,n;
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    C=rd(),T=rd();
    while( T-- )
    {
        n=rd();
    }
    return 0;
}
