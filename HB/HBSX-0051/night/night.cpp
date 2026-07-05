#include <bits/stdc++.h>
using namespace std;

const int N = 251;
int cid,T;
int n,m;
int a[N],b[N];
int tp[N];
void solve()
{
    cin >> n >> m;
    for(int i=1;i<=n;i++)
    {
        cin >> a[i];
    }
    for(int i=1;i<=m;i++)
    {
        cin >> b[i];
    }
    bool ANS = 0;
    int S = (1<<(n-m))-1;
    for(int i=S;i>=0;i--)
    {
        for(int x=0;x<n-m;x++)
        {
            if((i>>x)&1)
            {
                tp[x+1] = 1;
            }
            else
            {
                tp[x+1] = 0;
            }
        }
        deque<int> q;
        for(int i=1;i<=n;i++)
        {
            q.push_back(a[i]);
        }
        for(int i=1;i<=n-m;i++)
        {
            if(tp[i] == 0)
            {
                int x = q.front();q.pop_front();
                int y = q.front();q.pop_front();
                q.push_back(x^y);
            }
            else
            {
                int x = q.back();q.pop_back();
                int y = q.back();q.pop_back();
                q.push_front(x^y);
            }
        }
        bool fl=1;
        for(int i=1;i<=m;i++)
        {
            if(q.front() != b[i]) {fl=0;break;}
            q.pop_front();
        }
        if(fl)
        {
            cout << "Yes\n";
            for(int i=1;i<=n-m;i++)
            {
                cout << tp[i]+1 << ' ';
            }
            cout << '\n';
            ANS = 1;
            break;
        }
    }
    if(!ANS)
    {
        cout << "No\n";
    }
}
void init()
{

}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> cid >> T;
    
    while(T--)
    {
        solve();
        init();
    }
}