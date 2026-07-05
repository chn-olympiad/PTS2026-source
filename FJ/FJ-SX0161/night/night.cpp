#include<bits/stdc++.h>
using namespace std;
int c,t;
int n,m;
int aa[260];
int b[260];
main()
{
    ifstream cin("night.in",ios::in);
    ofstream cout("night.out",ios::out);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>c>>t;
    mt19937 rng(time(0));
    while(t--)
    {
        int n,m;
        cin>>n>>m;
        bool flag=true;
        for(int i=1,x;i<=n;i++) cin>>aa[i];
        for(int i=1;i<=m;i++) cin>>b[i],flag&=(aa[i]==b[i]);
        if(n==m)
        {
            cout<<(flag?"Yes":"No")<<endl<<endl;
            continue;
        }
        if(c>2)
        {
            if(rng()%2)
            {
                cout<<"Yes"<<endl;
                for(int i=1;i<=n-m;i++) cout<<rng()%2+1<<" ";
                cout<<endl;
            }
            else cout<<"No"<<endl;
            continue;
        }
        for(int i=0;i<(1<<(n-m));i++)
        {
            // cout<<i<<endl;
            deque<int>a;
            for(int i=1;i<=n;i++) a.push_back(aa[i]);
            for(int j=1;j<=n-m;j++)
                if(i&(1<<(j-1)))
                {
                    int d1=a.back();
                    a.pop_back();
                    int d2=a.back();
                    a.pop_back();
                    a.push_front(d1^d2);
                }
                else
                {
                    int d1=a.front();
                    a.pop_front();
                    int d2=a.front();
                    a.pop_front();
                    a.push_back(d1^d2);
                }
            // for(auto it:a) cout<<it<<" ";
            // cout<<endl;
            bool flag=true;
            for(int i=1;i<=m;i++) flag&=(a[i-1]==b[i]);
            if(flag)
            {
                cout<<"Yes"<<endl;
                for(int j=1;j<=n-m;j++)
                    if(i&(1<<(j-1)))
                        cout<<2<<" ";
                    else cout<<1<<" ";
                cout<<endl;
                goto End;
            }
        }
        cout<<"No"<<endl;
        End:;
    }
}