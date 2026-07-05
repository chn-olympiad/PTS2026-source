#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
template<typename T>void read(T &x)
{
    x=0;char ch=getchar();
    int f=1;
    for(;!isdigit(ch);ch=getchar()) if(ch=='-') f=-1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+ch-'0';
    x*=f;
}
template<typename T>void write(T x)
{
    if(x<0)
    {
        putchar('-');
        x=-x;
    }
    if(x>9) write(x/10);
    putchar(x%10+'0');
}
template<typename T>void writeln(T x){write(x);putchar('\n');}
template<typename T>void writesp(T x){write(x);putchar(' ');}
namespace BF
{
    const int N=255;
    int a[N];
    int n,m;
    int b[N];
    bool check(int s)
    {
        deque<int> q;
        for(int i=1;i<=n;i++) q.push_back(a[i]);
        for(int i=0;i<(n-m);i++)
            if(s>>i&1)
            {
                int x=q.back();q.pop_back();
                int y=q.back();q.pop_back();
                q.push_front(x^y);
            }
            else
            {
                int x=q.front();q.pop_front();
                int y=q.front();q.pop_front();
                q.push_back(x^y);
            }
        for(int i=1;i<=m;i++)
        {
            int x=q.front();q.pop_front();
            if(b[i]!=x) return 0;
        }
        return 1;
    }
    void solve()
    {
        read(n);read(m);
        for(int i=1;i<=n;i++) read(a[i]);
        for(int i=1;i<=m;i++) read(b[i]);
        int c=n-m;
        int ans=-1;
        for(int s=0;s<(1<<c);s++)
            if(check(s))
            {
                ans=s;
                break;
            }
        if(ans==-1) puts("No");
        else puts("Yes");
        if(ans==-1) return ;
        for(int i=0;i<n-m;i++) writesp(((ans>>i)&1)+1);putchar('\n');
    }
}
namespace sub1
{
    const int N=255;
    int a[N];
    int n,m;
    int b[N];
    void solve()
    {
        read(n);read(m);
        for(int i=1;i<=n;i++) read(a[i]);
        for(int i=1;i<=m;i++) read(b[i]);
        int aval=0,bval=0;
        for(int i=1;i<=n;i++) aval^=a[i];
        for(int i=1;i<=m;i++) bval^=b[i];
        if(aval!=bval) puts("No");
        else puts("Yes");
        if(aval!=bval) return ;
        for(int i=0;i<(n-m);i++) writesp(1);putchar('\n');
    }
}
namespace sub2
{
    const int N=255;
    int a[N];
    int n,m;
    int b[N];
    int g[N];
    vector<int> ans;
    void solve()
    {
        read(n);read(m);
        for(int i=1;i<=n;i++) read(a[i]);
        for(int i=1;i<=m;i++) read(b[i]);
        int l=1,r=0;
        bool hv=1;
        for(int i=1;i<=m;i++)
        {
            int val=0;
            while(r<n)
            {
                val^=a[++r];
                if(val==b[i]&&(r-l+1)%3==1&&(r-l+1!=1||hv)) break;
            }
            if(!(val==b[i]&&(r-l+1)%3==1&&(r-l+1!=1||hv)))
            {
                puts("No");
                return ;
            }
            if(r-l+1!=1) hv=0;
            g[i]=r-l+1;
            l=r+1;
        }
        puts("Yes");
        // for(int i=1;i<=m;i++) cout<<g[i]<<" ";cout<<endl;
        ans.clear();
        for(int i=m;i>=1;i--)
        {
            if(g[i]==1) break;
            while(g[i]!=4)
            {
                ans.push_back(2);
                ans.push_back(2);
                ans.push_back(1);
                g[i]-=3;
            }
            ans.push_back(2);
            ans.push_back(2);
        }
        for(int i=1;i<=m;i++) if(g[i]!=1) ans.push_back(1);
        for(int v:ans) writesp(v);putchar('\n');
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int cid,T;
    read(cid);read(T);
    if(cid<=2) while(T--) BF::solve();
    else if(cid<=3) while(T--) sub1::solve();
    else while(T--) sub2::solve();
    return 0;
}
