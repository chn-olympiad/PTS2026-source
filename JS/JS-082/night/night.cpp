#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=100010;
ll c,t,n,m,a[260],b[260],ans[260];
deque<ll> q;
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--)
    {
        cin>>n>>m;
        for(int i=1;i<=n;i++)
            cin>>a[i];
        for(int i=1;i<=m;i++)
            cin>>b[i];
        if(n==m){
            bool pd=1;
            for(int i=1;i<=n;i++)
            if(a[i]!=b[i]){pd=0;break;}
            if(pd)cout<<"YES\n\n";
              else cout<<"NO\n";
            continue;
        }

        if(m==1){
            ll x=0;
            for(int i=1;i<=n;i++)
                x^=a[i];
            if(x==b[1]){
                cout<<"YES\n";
                for(int i=1;i<n;i++)
                    cout<<"1 ";
                cout<<'\n';
            }else cout<<"NO\n";
            continue;
        }
        if(n<=16){
            ll x=n-m;
            bool lpd=1;
        for(int i=0;i<(1<<x);i++)
        {
            q.clear();
            for(int j=1;j<=n;j++)
                q.push_back(a[j]);
            for(int j=1;j<=x;j++)
            if((1<<(j-1))&i){
                ll m1=q.back();
                q.pop_back();
                q.push_front(m1^q.back());
                q.pop_back();
            }else{
                ll m1=q.front();
                q.pop_front();
                q.push_back(m1^q.front());
                q.pop_front();
            }
            bool pd=1;
            for(int j=1;j<=m;j++)
                if(q.front()!=b[j]){pd=0;break;}
                  else q.pop_front();
            if(pd){
                lpd=0;
                cout<<"YES\n";
                for(int j=1;j<=x;j++)
                    if((1<<j-1)&i)cout<<"2 ";
                      else cout<<"1 ";
                cout<<'\n';
                break;
            }
        }
        if(lpd)cout<<"NO\n";
        continue;
        }
    }
    return 0;
}
