#include <bits/stdc++.h>
using namespace std;
const int N = 2e5 + 10, INF = 0x3f3f3f3f;
int n, k, len;
char s[N], t[N], q[N];

bool check(int m)
{
    bool ok = 0;
    int cnt = 0;
    for (int i = 1; i <= m; i ++ )   
    {
        int flag = 1;
        for (int j = i; j <= m; j ++ )
        {
            if ((j - i + 1 <= n && s[j - i + 1] < t[j]) && flag == 1) break;
            if (j - i + 1 <= n && s[j - i + 1] > t[j]) flag = -1;
            if (j - i + 1 == n && flag == 1) 
            {
                ok = 1;
                break;
            }
            cnt ++ ;
        }        
    }
    return (ok && (cnt == k));
}

void dfs(int x)
{
    if (x == 16) return;
    t[x] = '0';
    if (x < len && x >= n && check(x))
    {
        len = x;
        for (int i = 1; i <= len; i ++ ) q[i] = t[i];
        return;
    }        
    dfs(x + 1);
    t[x] = '1';
    if (x < len && x >= n && check(x))
    {
        len = x;
        for (int i = 1; i <= len; i ++ ) q[i] = t[i];
        return;
    }           
    dfs(x + 1);
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int c, T;
    cin >> c >> T;

    while (T -- )
    {
        len = INF;
        cin >> n >> k >> (s + 1);
        if (c <= 3)
        {
            dfs(1);
            if (len == INF) cout << "Impossible" << endl;
            else 
            {
                for (int i = 1; i <= len; i ++ ) cout << q[i];
                cout << endl;
            }
        }
        else if (c <= 6)
        {
            int cnt = (n * n + n) / 2 - 1;
            if (k < cnt || (n == 1 && k)) cout << "Impossible" << endl;
            else 
            {
                int ti = 0;
                k -= cnt;
                int m = n, cnt = n - 1;
                for (int i = 1; i <= m; i ++ ) t[i] = q[i] = '0';
                while (k >= cnt) 
                {
                    m = n;
                    for (int i = 1; i <= ti; i ++ ) t[ ++ m] = '0';
                    int res = 0, tmpk = k;
                    if (tmpk) t[ ++ m] = '1';
                    while (tmpk > 0)
                    {
                        if (tmpk < res + 1 || res + 1 > cnt) t[ ++ m] = '1', res = 0;
                        else t[ ++ m] = '0', res ++, tmpk -= res;
                    }
                    if (m < len) 
                    {
                        len = m;
                        for (int i = 1; i <= m; i ++ ) q[i] = t[i];
                    } 
                    ti ++ ;
                    k -= cnt, t[ ++ m] = '0';
                }

                m = n;
                for (int i = 1; i <= ti; i ++ ) t[ ++ m] = '0';
                int res = 0, tmpk = k;
                if (tmpk) t[ ++ m] = '1';
                while (tmpk > 0)
                {
                    if (tmpk < res + 1 || res + 1 > cnt) t[ ++ m] = '1', res = 0;
                    else t[ ++ m] = '0', res ++, tmpk -= res;
                }
                if (m < len) 
                {
                    len = m;
                    for (int i = 1; i <= m; i ++ ) q[i] = t[i];
                }                 

                for (int i = 1; i <= len; i ++ ) cout << q[i];
                cout << endl;
            }
        }
    }

    return 0;
}
