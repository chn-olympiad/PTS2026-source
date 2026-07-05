// Expection: 12pts (#1~#3)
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
    const int N=255;
    int c,_,n,m,sum,op[N];
    vector<int>a,b;
    deque<int>dq;
    bool dfs(int p)
    {
        // printf("dfs(%lld), dq =",p);
        // for(int i=0;i<p;i++)
        // {
        //     printf(" %lld",dq[i]);
        // }
        // puts("");

        if(p==m)
        {
            bool ok=1;
            for(int i=0;i<m;i++)
            {
                if(dq[i]^b[i])
                {
                    ok=0;
                    break;
                }
            }
            if(ok)
            {
                puts("Yes");
                for(int i=0;i<n-m;i++)
                {
                    write(op[i]);
                    putchar(' ');
                }
                puts("");
            }
            return ok;
        }

        int x=dq.front();
        dq.pop_front();
        int y=dq.front();
        dq.pop_front();
        dq.push_back(x^y);
        op[n-p]=1;
        if(dfs(p-1)) return 1;
        dq.pop_back();
        dq.push_front(y);
        dq.push_front(x);

        x=dq.back();
        dq.pop_back();
        y=dq.back();
        dq.pop_back();
        dq.push_front(x^y);
        op[n-p]=2;
        if(dfs(p-1)) return 1;
        dq.pop_front();
        dq.push_back(y);
        dq.push_back(x);

        return 0;
    }
    void main()
    {
        read(c), read(_);
        while(_--)
        {
            read(n), read(m);
            sum=0;
            a.resize(n), b.resize(m);
            for(int i=0;i<n;i++)
            {
                read(a[i]);
                sum^=a[i];
            }
            for(int i=0;i<m;i++)
            {
                read(b[i]);
            }
            if(m==1)
            {
                if(sum==b[0])
                {
                    puts("Yes");
                    for(int i=1;i<=n-m;i++)
                    {
                        putchar('1');
                        putchar(' ');
                    }
                    puts("");
                }
                else
                {
                    puts("No");
                }
                continue;
            }
            dq=deque<int>(all(a));
            if(!dfs(n))
            {
                puts("No");
            }
        }
    }
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    W_C_B_H::main();
    return 0;
}