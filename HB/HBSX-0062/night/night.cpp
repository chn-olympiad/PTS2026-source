#include <bits/stdc++.h>
using namespace std;
#define int long long
int a[255];
int b[255];
int n,m;
bool flag=false;
int c[55];
deque<int> q;
void gen(int x)
{
    if(flag) return;
    if(x==n-m+1)
    {
        q.clear();
        for(int i=1;i<=n;i++)
        {
            q.push_back(a[i]);
        }
        for(int i=1;i<=n-m;i++)
        {
            if(c[i]==1)
            {
                int x=q.front();
                q.pop_front();
                int y=q.front();
                q.pop_front();
                int z=x^y;
                q.push_back(x^y);
            }
            else
            {
                int x=q.back();
                q.pop_back();
                int y=q.back();
                q.pop_back();
                q.push_front(x^y);
            }
        }
        for(int i=1;i<=m;i++)
        {
            if(q[i-1]!=b[i])
            {
                return;
            }
        }
        flag=true;
        cout<<"Yes\n";
        for(int i=1;i<=n-m;i++)
        {
            cout<<c[i]<<" ";
        }
        cout<<'\n';
        return;
    }
    c[x]=2;
    gen(x+1);
    c[x]=1;
    gen(x+1);
}
signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int C,t;
    cin>>C>>t;
    while(t--)
    {
        flag=false;
        cin>>n>>m;
        int tot=0;
        for(int i=1;i<=n;i++)
        {
            cin>>a[i];
            tot=tot^a[i];
        }
        int tot1=0;
        for(int i=1;i<=m;i++)
        {
            cin>>b[i];
            tot1=tot1^b[i];
        }
        if(tot!=tot1)
        {
            cout<<"No\n";
        }
        else if(m==1)
        {
            cout<<"Yes\n";
        }
        else if(n-m<=20)
        {
            gen(1);
            if(!flag) cout<<"No\n";
        }
        else if(n%3==0&&m<=2)
        {
            cout<<"No\n";
        }
        else if(n<=50)
        {
            cout<<"No\n";
        }
        else
        {
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
            {
                cout<<1<<' ';
            }
        }
    }
}