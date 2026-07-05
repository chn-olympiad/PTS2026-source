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
int C,T,l,k,fx;
int he[210],ta[210],n1,n2;
string s;
bool pd0( string t )
{
    for( int i=0;i<l;i++ )
        if( t[i]!='0' ) return false;
    return true;
}
int main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    C=rd(),T=rd();
    while( T-- )
    {
        l=rd(),k=rd();
        int lmin=99999999;
        getline(cin,s);
        if( pd0(s) )
        {
            int n=l,f=0;
            if( (n+n-l)*n/2>k ) { printf("Impossible\n"); continue; }
        }
    }
    return 0;
}
