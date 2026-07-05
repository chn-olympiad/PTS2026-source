#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define endll " "
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout);
#define pii pair<int,int>
#define fi first
#define se second
#define lowbit(x) x&(-x)
using namespace std;
int gcd(int x,int y){return y==0?x:gcd(y,x%y);}
int lcm(int x,int y){return x/gcd(x,y)*y;}
int ksm(int x,int m,int mod)
{
    int res=1,bas=x%mod;
    while(m)
    {
        if(m&1)
            res=(res*bas)%mod;
        bas=(bas*bas)%mod;
        m >>= 1;
    }
    return res;
}
const int MAXN=500050;
const int INF=0x3f3f3f3f;
const int MOD=998244353;
int n,m,x,y,z,u,v,w,l,r,ans,cnt,tot,sum,head[MAXN],C,T,a[MAXN],b[MAXN];
deque<int> q;
void solve1()
{
    for(int i=1;i<=n-m;i++)
    {
        int x=q.front();
        q.pop_front();
        int y=q.front();
        q.pop_front();
        int val=x^y;
        q.push_back(val);
    }
    bool flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        for(int i=1;i<=n-m;i++)
            cout<<1<<endll;
        cout<<endl;
    }
    else
        cout<<"No"<<endl;
}
void solve2()
{
    int x=q.front();
    q.pop_front();
    int y=q.front();
    q.push_front(x);
    int c=q.back();
    q.pop_back();
    int d=q.back();
    q.pop_back();
    //use first
    q.push_back(d);
    q.push_back(c);
    q.pop_front();
    q.pop_front();
    q.push_back(x^y);
    bool flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        cout<<1<<endl;
        return;
    }
    //use second
    while(!q.empty())
        q.pop_back();
    for(int i=1;i<=n;i++)
        q.push_back(a[i]);
    q.pop_back();
    q.pop_back();
    q.push_front(c^d);
    flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        cout<<2<<endl;
        return;
    }
    cout<<"No"<<endl;
}
void solve3()
{
    int x=q.front();
    q.pop_front();
    int y=q.front();
    q.push_front(x);
    int c=q.back();
    q.pop_back();
    int d=q.back();
    q.push_back(c);
    //---------12
    q.pop_front();
    q.pop_front();
    q.push_back(x^y);
    q.pop_back();
    q.pop_back();
    q.push_front((x^y)^c);
    bool flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        cout<<1<<endll<<2<<endl;
        return;
    }
    //---------21
    while(!q.empty())
        q.pop_back();
    for(int i=1;i<=n;i++)
        q.push_back(a[i]);
    q.pop_back();
    q.pop_back();
    q.push_front(c^d);
    q.pop_front();
    q.pop_front();
    q.push_back(c^d^x);
    flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        cout<<2<<endll<<1<<endl;
        return;
    }
    //-----------11
    while(!q.empty())
        q.pop_back();
    for(int i=1;i<=n;i++)
        q.push_back(a[i]);
    q.pop_front();
    q.pop_front();
    q.push_back(x^y);
    x=q.front();
    q.pop_front();
    y=q.front();
    q.pop_front();
    q.push_back(x^y);
    flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        cout<<1<<endll<<1<<endl;
        return;
    }
    //------------------22
    while(!q.empty())
        q.pop_back();
    for(int i=1;i<=n;i++)
        q.push_back(a[i]);
    q.pop_back();
    q.pop_back();
    q.push_front(c^d);
    c=q.back();
    q.pop_back();
    d=q.back();
    q.pop_back();
    q.push_front(c^d);
    flag=1;
    for(int i=1;i<=m;i++)
    {
        if(q.front()!=b[i])
        {
            flag=0;
            break;
        }
        q.pop_front();
    }
    if(flag==1)
    {
        cout<<"Yes"<<endl;
        cout<<2<<endll<<2<<endl;
        return;
    }
    cout<<"No"<<endl;
}
signed main()
{
    fre("night");
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> C >> T;
    while(T--)
    {
        while(!q.empty())
            q.pop_back();
        cin >> n >>m;
        for(int i=1;i<=n;i++)
        {
            cin >> a[i];
            q.push_back(a[i]);
        }
        for(int i=1;i<=m;i++)
            cin >>b[i];
        if(n==m)
        {
            bool flag=0;
            for(int i=1;i<=n;i++)
            {
                if(a[i]!=b[i])
                {
                    flag=1;
                    break;
                }
            }
            if(flag==0)
                cout<<"Yes"<<endl<<endl;
            else
                cout<<"No"<<endl;
            continue;
        }
        if(n-m==1)
            solve2();
        else if(n-m==2)
            solve3();
        else
            solve1();
    }
    return 0;
}
//human is dead,mismatch.
