#include <bits/stdc++.h>
using namespace std;
int c,t;
long long a[501],b[501];
deque<long long> que;
void work()
{
    int n,m;
    cin >> n >> m;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<=m;i++) cin>>b[i];
    if(n == m)
    {
        bool flag=true;
        for(int i=1;i<=n;i++)
        {
            if(a[i] != b[i]) flag=false;
        }
        if(flag) cout << "Yes" << endl;
        else cout << "No" << endl;
        cout << endl;
        return ;
    }
    que.clear();
    if(m == 1)
    {
        for(int i=1;i<=n;i++) que.push_back(a[i]);
        while(que.size() >= 2)
        {
            long long a=que.front();
            que.pop_front();
            long long b=que.front();
            que.pop_front();
            que.push_back(a^b);
        }
        if(que.front() == b[1])
        {
            cout << "Yes" << endl;
            for(int i=1;i<=n-1;i++) cout << "1 ";
            cout << endl;
        }
        else cout << "No" << endl;
        return ;
    }
    if(c == 1||c == 2)
    {
        int t=n-m;
        bitset<250> bs;
        for(int i=0;i<pow(2,t);i++)
        {
            que.clear();
            for(int j=1;j<=n;j++) que.push_back(a[j]);
            bs=i;
            for(int j=0;j<t;j++)
            {
                if(bs[j] == 1)
                {
                    long long a=que.front();
                    que.pop_front();
                    long long b=que.front();
                    que.pop_front();
                    que.push_back(a^b);
                }
                if(bs[j] == 0)
                {
                    long long a=que.back();
                    que.pop_back();
                    long long b=que.back();
                    que.pop_back();
                    que.push_front(a^b);
                }
            }
            bool flag=true;
            for(int j=1;j<=m;j++)
            {
                if(que[j-1] != b[j]) flag=false;
            }
            if(flag)
            {
                cout << "Yes" << endl;
                for(int j=0;j<t;j++)
                {
                    if(bs[j] == 1) cout << "1 ";
                    if(bs[j] == 0) cout << "2 ";
                }
                cout << endl;
                return ;
            }
        }
        cout << "No" << endl;
        return ;
    }

    cout << "No" << endl;
}
int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin >> c >> t;
    while(t--)
    {
        work();
    }
    return 0;
}
