#include<bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(),(x).end()
typedef long long ll;
#define infi 0x3f3f3f3f
#define infl 0x3f3f3f3f3f3f3f3f
typedef unsigned int uint;
typedef unsigned long long ull;
template<typename T,typename N>
void dmin(T&x,const N&y)
{
    if(x>y)
        x=y;
}
template<typename T,typename N>
void dmax(T&x,const N&y)
{
    if(x<y)
        x=y;
}
void nm16()
{
    int n,m;
    cin>>n>>m;
    deque<int>a(n),b(m);
    for(auto&x:a)
        cin>>x;
    for(auto&x:b)
        cin>>x;
    for(int S=0;S<1<<n-m;++S)
    {
        auto tmp=a;
        for(int i=0;i<n-m;++i)
            if(S>>i&1)
            {
                int x=tmp.front();
                tmp.pop_front();
                x^=tmp.front();
                tmp.pop_front();
                tmp.push_back(x);
            }
            else
            {
                int x=tmp.back();
                tmp.pop_back();
                x^=tmp.back();
                tmp.pop_back();
                tmp.push_front(x);
            }
        if(tmp==b)
        {
            cout<<"Yes"<<endl;
            for(int i=0;i<n-m;++i)
                cout<<(S>>i&1?1:2)<<' ';
            cout<<endl;
            return;
        }
    }
    cout<<"No"<<endl;
}
void bf()
{
    int n,m;
    cin>>n>>m;
    int x=0,y=0;
    for(int i=0;i<n;++i)
    {
        int p;
        cin>>p;
        x^=p;
    }
    for(int i=0;i<m;++i)
    {
        int p;
        cin>>p;
        y^=p;
    }
    if(x==y)
    {
        cout<<"Yes"<<endl;
        for(int i=0;i<n-m;++i)
            cout<<1<<' ';
        cout<<endl;
    }
    else
        cout<<"No"<<endl;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    if(c<=2)
        while(t--)
            nm16();
    else
        while(t--)
            bf();
    return 0;
}
