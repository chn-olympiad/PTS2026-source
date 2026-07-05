#include <bits/stdc++.h>

using namespace std;
typedef long long ll;
const int MAXN = 252;

int c,T;
int n,m;
ll a[MAXN];
ll b[MAXN];

bool bbbb;
int p[MAXN];
int ans[MAXN];

deque <ll> deq;
bool Check()
{
    while(!deq.empty()) deq.pop_back();
    for(int i = 1;i <= n;i++) deq.push_back(a[i]);
    for(int i = 1;i <= n - m;i++)
    {
        if(p[i] == 1)
        {
            ll x = deq.front(); deq.pop_front();
            ll y = deq.front(); deq.pop_front();
            deq.push_back(x ^ y);
        }
        else
        {
            ll x = deq.back(); deq.pop_back();
            ll y = deq.back(); deq.pop_back();
            deq.push_front(x ^ y);
        }
    }

    int cc = 0;
    while(!deq.empty())
    {
        if(deq.front() != b[++cc])
            return false;
        deq.pop_front();
    }

    return true;
}

void Dfs(int step)
{
    if(bbbb) return;
    if(step == n - m + 1)
    {
        if(Check())
        {
            bbbb = true;
            for(int i = 1;i <= n - m;i++)
                ans[i] = p[i];
        }
        return;
    }

    p[step] = 1;
    Dfs(step + 1);
    if(bbbb) return;
    p[step] = 2;
    Dfs(step + 1);
}

mt19937_64 RAND(time(0));
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);
    srand(time(0));
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    cin >> c >> T;
    while(T--)
    {
        cin >> n >> m;
        ll xora = 0,xorb = 0;
        for(int i = 1;i <= n;i++)
            cin >> a[i],xora ^= a[i];
        for(int j = 1;j <= m;j++)
            cin >> b[j],xorb ^= b[j];
        
        if(n - m == 0)
        {
            ll bb = true;
            for(int i = 1;i <= n;i++)
            {
                if(a[i] != b[i])
                {
                    cout << "No\n";
                    bb = false;
                    break;
                }
            }

            if(bb)
                cout << "Yes\n\n";
            continue;
        }

        if(xora != xorb)
        {
            cout << "No\n";
            continue;
        }

        if(c <= 2 || n - m <= 15)
        {
            bbbb = false;
            for(int i = 1;i <= n - m;i++) p[i] = ans[i] = 0;
            Dfs(1);
            if(!bbbb)
                cout << "No\n";
            else
            {
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i++)
                    cout << ans[i] << " ";
                cout << '\n';
            }

            continue;
        }

        if(7 <= c && c <= 11)
        {
            bool bbbb = false;
            for(int i = 1;i <= n - m && !bbbb;i++)
            {
                for(int j = i + 1;j <= n - m && !bbbb;j++)
                {
                    for(int k = j + 4;k <= n - m && !bbbb;k += 3)
                    {
                        if((n - m - k) % 3 != 1)
                            break;
                        for(int l = 1;l <= n - m;l++) p[l] = 0;
                        for(int l = 1;l < i;l++) p[l] = 2;
                        p[i] = 1;
                        for(int l = i + 1;l <= j;l++) p[l] = 2;
                        for(int l = j + 1;l < k;l += 3)
                            p[l] = p[l + 1] = 1,p[l + 2] = 2;
                        p[k] = 1;
                        for(int l = k + 1;l < n - m;l += 3)
                            p[l] = p[l + 1] = 1,p[l + 2] = 2;
                        p[n - m] = 1;
                        if(Check())
                        {
                            bbbb = true;
                            cout << "Yes\n";
                            for(int i = 1;i <= n - m;i++)
                                cout << p[i] << " ";
                            cout << '\n';
                            break;
                        }
                    }
                }
                
                continue;
            }
            if(!bbbb)
                cout << "No\n";
            continue;
        }

        if(c == 3 || m == 1)
        {
            cout << "Yes\n";
            for(int i = 1;i <= n - m;i++)
                cout << 1 << " ";
            cout << '\n';
            continue;
        }

        // if(4 <= c && c <= 6)
        // {
            for(int i = 1;i <= n - m;i++)
                p[i] = i % 2 + 1;
            if(Check())
            {
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i++)
                    cout << p[i] << " ";
                cout << '\n';
                continue;
            }

            for(int i = 1;i <= n - m;i++)
                p[i] = 2 - i % 2;
            if(Check())
            {
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i++)
                    cout << p[i] << " ";
                cout << '\n';
                continue;
            }
        // }

        bool bbb = false;
        for(int i = 1;i <= 2000000 / n;i++)
        {
            for(int j = 1;j <= n - m;j++)
                p[j] = RAND() % 2 + 1;
            if(Check())
            {
                bbb = true;
                cout << "Yes\n";
                for(int i = 1;i <= n - m;i++)
                    cout << p[i] << " ";
                cout << '\n';
                break;
            }
        }

        if(!bbb)
            cout << "No\n";
    }

    return 0;
}
