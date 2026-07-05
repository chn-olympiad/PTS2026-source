#include<bits/stdc++.h>
using namespace std;
int c,t;
namespace work1
{
    void main()
    {
        while(t--)
        {
            int n,m;
            cin>>n>>m;
            vector<int> a(n);
            vector<int> b(m);
            for(int i=0;i<n;i++) cin>>a[i];
            for(int i=0;i<m;i++) cin>>b[i];
            if(n==m)
            {
                if(a==b) cout<<"Yes\n\n";
                else cout<<"No\n";
                continue;
            }
            bool flag=0;
            for(int s=0;s<(1<<n-m);s++)
            {
                vector<int> c=a;
                for(int i=0;i<n-m;i++)
                {
                    if(s>>i&1^1) 
                    {
                        c.push_back(c[0]^c[1]);
                        c.erase(c.begin(),c.begin()+2);
                    }
                    else
                    {
                        int sz=c.size();
                        c.insert(c.begin(),c[sz-2]^c[sz-1]);
                        c.pop_back(),c.pop_back();
                    }
                }
                if(b==c) 
                {
                    cout<<"Yes\n",flag=1;
                    for(int i=0;i<n-m;i++) cout<<1+(s>>i&1)<<' ';
                    cout<<'\n';
                    break;
                }
            }
            if(!flag) cout<<"No\n";
        }
    }
}
namespace work2
{
    void main()
    {
        while(t--)
        {
            int n,m,sum=0;
            cin>>n>>m;
            vector<int> a(n);
            vector<int> b(m);
            for(int i=0;i<n;i++) cin>>a[i],sum^=a[i];
            for(int i=0;i<m;i++) cin>>b[i];
            if(b[0]!=sum) cout<<"No\n";
            else
            {
                cout<<"Yes\n";
                for(int i=1;i<=n-m;i++) cout<<"1 ";
                cout<<'\n';
            }
        }
    }
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>c>>t;
    if(c<=2) work1::main();
    else if(c==3) work2::main();
    return 0;
}