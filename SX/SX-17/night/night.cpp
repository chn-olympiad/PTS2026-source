#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T;
int n,m;
int a[N],b[N];
namespace sub1
{
    deque<int> A;
    void main()
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i];
        for(int i=1;i<=m;i++) cin>>b[i];
        for(int i=0;i<(1<<n-m);i++)
        {
            for(int j=1;j<=n;j++) A.push_back(a[j]);
            for(int j=0;j<n-m;j++)
            {
                if((i>>j)&1)
                {
                    int r=A.back();A.pop_back();
                    r^=A.back(),A.pop_back();
                    A.push_front(r);
                }
                else
                {
                    int r=A.front();A.pop_front();
                    r^=A.front(),A.pop_front();
                    A.push_back(r);
                }
            }
            int flag=1;
            for(int j=1;j<=m;j++)
            {
                flag&=(b[j]==A.front());
                A.pop_front();
            }
            if(flag)
            {
                cout<<"Yes\n";
                for(int j=0;j<n-m;j++)
                {
                    cout<<((i>>j)&1)+1<<' ';
                }cout<<'\n';
                return;
            }
        }
        cout<<"No\n";
    }
}
namespace sub2
{
    void main()
    {
        int sum=0,B=0;
        cin>>n>>m;
        for(int i=1;i<=n;i++) cin>>a[i],sum^=a[i];
        for(int i=1;i<=m;i++) cin>>b[i],B^=b[i];
        if(B==sum)
        {
            cout<<"Yes\n";
            for(int i=1;i<n;i++) cout<<1<<' ';cout<<'\n';
        }
        else cout<<"No\n";
    }
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>c>>T;
    if(c<=2) while(T--) sub1::main();
    else while(T--) sub2::main();
}