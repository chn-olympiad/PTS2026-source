#include<iostream>
#include<queue>
using namespace std;
#define int long long
const int N = 255;

int n,m,a[N],b[N],c[N];
bool flag = 0;
deque<int> q;

void dfs(int x)
{
    if(flag) return ;
    if(x == n - m + 1)
    {
        while(!q.empty()) q.pop_front();
        for(int i=1;i<=n;i++) q.push_back(a[i]);
        for(int i=1;i<=n-m;i++)
        {
            if(c[i] == 1)
            {
                int x = q.front(); q.pop_front();
                int y = q.front(); q.pop_front();
                q.push_back(x^y);
            }
            else
            {
                int x = q.back(); q.pop_back();
                int y = q.back(); q.pop_back();
                q.push_front(x^y);
            }
        }
        int i = 1;
        while(!q.empty())
        {
            int x = q.front(); q.pop_front();
            if(x != b[i]) return ;
            i++;
        }
        cout << "Yes" << '\n';
        for(int i=1;i<=n-m;i++) cout << c[i] << " "; cout << '\n';
        flag = 1;
        return ;
    }
    c[x] = 1; dfs(x+1); c[x] = 2; dfs(x+1);
}

signed main()
{
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int ccc, ttt; cin >> ccc >> ttt;
    while(ttt--)
    {
        cin >> n >> m;
        for(int i=1;i<=n;i++) cin >> a[i];
        for(int i=1;i<=m;i++) cin >> b[i];
        if(1 <= ccc && ccc <= 2)
        {
            flag = 0;
            dfs(1);
            if(!flag) cout << "No" << '\n';
        }
        else if(ccc == 3)
        {
            int res = 0;
            for(int i=1;i<=n;i++) res ^= a[i];
            if(res == b[1])
            {
                cout << "Yes" << '\n';
                for(int i=1;i<=n-m;i++) cout << 1 << " "; cout << '\n';
            }
            else cout << "No" << '\n';
        }
        else if(7 <= ccc && ccc <= 11)
        {
            if((n - m) % 3 != 0) {cout << "No" << '\n'; continue;}
            flag = 1;
            while(n >= m)
            {
                a[n-3] ^= (a[n-2] ^ a[n-1] ^ a[n]);
                n -= 3;
                if(n == m)
                {
                    for(int i=1;i<=n;i++)
                        if(a[i] != b[i]) {flag = 0; break;}
                    break;
                }
            }
            if(flag)
            {
                cout << "Yes" << '\n';
                for(int i=1;i<=(n-m)/3;i++) cout << "2 2 1 ";
                cout << '\n';
            }
            else cout << "No" << '\n';
        }
        else
        {

            int resa = 0, resb = 0;
            for(int i=1;i<=n;i++) resa ^= a[i];
            for(int i=1;i<=m;i++) resb ^= b[i];
            if(resa == resb)
            {
                cout << "Yes" << '\n';
                for(int i=1;i<=n-m;i++) cout << 1 << " "; cout << '\n';
            }
            else cout << "No" << '\n';
        }
    }
    return 0;
}
