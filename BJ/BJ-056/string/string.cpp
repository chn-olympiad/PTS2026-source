#include <bits/stdc++.h>
using namespace std;

typedef pair<int, int> pii;
const int maxn = 205;
const int maxm = 2005;
const int maxN = 1275;

char s[maxn];
int lcp[maxn][maxn];
bitset<maxm> F[505][maxN][2];

struct str
{
    int l, r;
    bool operator < (const str &b)const
    {
        int len = lcp[l][b.l];
        if (l + len <= r && b.l + len <= b.r) return s[l + len] < s[b.l + len];
        else if (l + len <= r) return false;
        else if (b.l + len <= b.r) return true;
        else return (r - l) < (b.r - b.l);
    }
    bool operator == (const str &b)const
    {
        if (r - l != b.r - b.l) return false;
        if (lcp[l][b.l] < r - l + 1) return false; return true;
    }
};
vector<str> vec;

bool all[maxN];
int lc[maxN], to[maxN][2];

void work()
{
    int n, k; cin >> n >> k >> s + 1; s[n + 1] = '#';
    for (int i = 1; i <= n + 1; i++) lcp[i][n + 1] = lcp[n + 1][i] = 0;
    for (int i = n; i; i--)
        for (int j = i; j <= n; j++)
        {
            if (s[i] == s[j]) lcp[i][j] = lcp[i + 1][j + 1] + 1; else lcp[i][j] = 0;
            lcp[j][i] = lcp[i][j];
        }
    vec = {(str){n + 1, n + 1}};
    for (int i = 1; i <= n; i++) for (int j = i; j <= n; j++) vec.emplace_back((str){i, j});
    sort(vec.begin(), vec.end()), vec.resize(unique(vec.begin(), vec.end()) - vec.begin());
    int ID = 0; for (int i = 0; i < vec.size(); i++) if (vec[i].l == 1 && vec[i].r == n) ID = i;

    int totmin = n - 1;
    for (int i = 2; i <= n; i++)
    {
        int len = lcp[1][i];
        if (i + len - 1 == n) totmin += len;
        else if (s[len + 1] < s[i + len]) totmin += len; else totmin += n - i + 1;
    }

    int m = vec.size();
    for (int i = 0; i < m; i++)
    {
        int l = vec[i].l, r = vec[i].r;
        if (!i) all[i] = (s[1] == '1'), lc[i] = 0;
        else
        {
            int Fl = 0; lc[i] = 0;
            for (int j = l; j <= r; j++)
            {
                if (s[j] < s[j - l + 1]) { Fl = 1; break; }
                else if (s[j] > s[j - l + 1]) { Fl = 2; break; }
                lc[i]++;
            }
            if (Fl == 1) all[i] = 1;
            else if (Fl == 2) all[i] = 0;
            else
            {
                if (l == 1 && r == n) all[i] = 0, lc[i]--;
                else all[i] = (s[r - l + 2] == '1');
            }
        }

        for (int o = 0; o < 2; o++)
        {
            to[i][o] = 0; int nl = 0; str ntmp;
            for (int j = 1; j <= n; j++)
            {
                if (s[j] != '0' + o) continue;
                int len = min(r - l + 1, lcp[j + 1][l]);
                if (len + 1 > nl) nl = len + 1, ntmp = (str){j, j + len};
            }
            if (nl) to[i][o] = lower_bound(vec.begin(), vec.end(), ntmp) - vec.begin();
        }
    }

    for (int i = 0; i < m; i++) for (int o = 0; o < 2; o++) F[0][i][o].reset();
    F[0][0][0][0] = 1;
    for (int len = 1; len <= 500; len++)
    {
        for (int i = 0; i < m; i++) F[len][i][0].reset(), F[len][i][1].reset();
        for (int i = 0; i < m; i++)
            for (int o = 0; o < 2; o++)
                for (int op = 0; op < 2; op++)
                {
                    int x = to[i][op];
                    F[len][x][o | (x == ID)] |= (F[len - 1][i][o] << (all[x] ? len : lc[x]));
                }
        for (int i = 0; i < m; i++)
            if (F[len][i][1][k])
            {
                int x = i, K = k; bool no = 1;
                for (int j = len - 1; ~j; j--)
                {
                    K -= (all[x] ? (j + 1) : lc[x]);
                    for (int t = 0; t < m; t++)
                    {
                        if (to[t][0] == x && F[j][t][no][K]) { cout << '0'; x = t; break; }
                        if (to[t][1] == x && F[j][t][no][K]) { cout << '1'; x = t; break; }
                        if (to[t][0] == x && x == ID && no && F[j][t][0][K]) { cout << '0'; no = 0, x = t; break; }
                        if (to[t][1] == x && x == ID && no && F[j][t][0][K]) { cout << '1'; no = 0, x = t; break; }
                    }
                }
                cout << "\n";
                return;
            }
    }
    cout << "Impossible\n";
}

int main()
{
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    ios::sync_with_stdio(false), cin.tie(0);

    int cid, T; cin >> cid >> T;
    while (T--) work();
    return 0;
}