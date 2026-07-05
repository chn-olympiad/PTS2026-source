#include<bits/stdc++.h>
#include<deque>

using namespace std;

const int N = 300;
int n,m,a[N],b[N],a1[N];
int l,ans[N];
deque<int> q;

void sovle()
{
    cin >> n >> m;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= m; i++) cin >> b[i];
    if(n == m)
    {
        cout << "Yes\n\n";
        //cout << "\n";
        return ;
    }
    int k = (n - m - 1);
    for(int i = 0; i < (1 << (k + 1)); i++)
    {
        l = 0;
        while(q.size()) q.pop_back();
        for(int l = 1; l <= n; l++)
            q.push_back(a[l]);
        //cout << i << "\n";
        for(int j = 0; j <= k; j++)
        {
            if(i >> j & 1)
            {
                int l1 = q.front();
                q.pop_front();
                int r1 = q.front();
                q.pop_front();
                q.push_back(l1 ^ r1);
                ans[++l] = 1;
            }
            else
            {
                int l1 = q.back();
                q.pop_back();
                int r1 = q.back();
                q.pop_back();
                q.push_front(l1 ^ r1);
                ans[++l] = 2;
            }
        }
        int pd = 1;
        for(int j = 1; j <= m; j++)
        {
            if(b[j] ^ q.front()) pd = 0;
            q.pop_front();
        }
        if(pd == 1)
        {
            cout << "Yes\n";
            for(int i = 1; i <= l; i++)
                cout << ans[i] << " ";
            cout << "\n";
            return ;
        }
    }
    cout << "No\n";
}

int main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int c,T;
    cin >> c >> T;
    while(T--) sovle();
}