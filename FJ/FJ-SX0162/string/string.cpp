// Expection: 15pts (#1~#3)
#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define p3i pair<int,pii>
#define fi first
#define se second
#define pb push_back
#define all(x) (x).begin(),(x).end()
const int inf=0x3f3f3f3f, llinf=0x3f3f3f3f3f3f3f3f;
namespace IO
{
    void read(int &x)
    {
        x=0; char c=getchar(); bool f=0;
        while(!isdigit(c)){ f|=(c=='-'); c=getchar(); }
        while(isdigit(c)){ x=(x<<3)+(x<<1)+(c^48); c=getchar(); }
        if(f) x=-x;
    }
    void read(string &s)
    {
        s=""; char c=getchar();
        while(!isprint(c) || isspace(c)) c=getchar();
        while(isprint(c) && !isspace(c)){ s+=c; c=getchar(); }
    }
    void write(int x)
    {
        if(x<0){ putchar('-'); x=-x; }
        string s="";
        do{ s+=(x%10)^48; x/=10; }while(x);
        reverse(all(s));
        for(char c:s) putchar(c);
    }
    void write(string s){ for(char c:s) putchar(c); }
    template<typename T> void writeln(T x){ write(x); puts(""); }
}
namespace W_C_B_H
{
    using namespace IO;
    const int N=205;
    int c,_,n,k;
    bool flag;
    string s,t,u;
    void main()
    {
        read(c), read(_);
        while(_--)
        {
            flag=0;
            read(n), read(k), read(s);
            for(int d=0;d+n<=15;d++)
            {
                for(int i=0;i<(1<<d);i++)
                {
                    t="";
                    int tmp=i;
                    for(int j=0;j<d;j++)
                    {
                        t+=(tmp&1)^48;
                        tmp>>=1;
                    }
                    for(int j=0;j<=d;j++)
                    {
                        u=(j?t.substr(0,j):"")+s+(j<d?t.substr(j):"");
                        int sum=0;
                        for(int l=0;l<d+n;l++)
                        {
                            for(int len=1;l+len-1<d+n;len++)
                            {
                                sum+=(u.substr(l,len)<s);
                                if(sum>k) break;
                            }
                            if(sum>k) break;
                        }
                        if(sum==k)
                        {
                            writeln(u);
                            flag=1;
                            break;
                        }
                    }
                    if(flag) break;
                }
                if(flag) break;
            }
            if(!flag)
            {
                puts("Impossible");
            }
        }
    }
}
signed main()
{
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    W_C_B_H::main();
    return 0;
}