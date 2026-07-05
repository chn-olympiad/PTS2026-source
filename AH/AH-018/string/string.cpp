#include <bits/stdc++.h>
#define filename "string"
using namespace std;

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3fll
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)
#define pii pair<int, int>
#define all(v) v.begin(), v.end()

template<class T> bool vmin(T &a, T b) { return b < a ? (a = b, 1) : 0; }
template<class T> bool vmax(T &a, T b) { return b > a ? (a = b, 1) : 0; }
template<class T> void clear(T &a) { T().swap(a); }

const int N = 205;

int Type;

int n, k;
char s[N];

namespace sub1 {
    void main() {
        string s = "";
        upw(i, 1, n) s.push_back(::s[i]);
        upw(len, n, 15) {
            string res = "?";
            upw(mask, 0, (1 << len) - 1) {
                string t;
                t.resize(len);
                upw(i, 0, len - 1) t[i] = (mask & (1 << i)) ? '1' : '0';
                if(t.find(s) >= n) continue;
                //cerr << "meow\n";
                map<string, int> mp;
                upw(i, 0, len - 1) upw(j, i, len - 1) mp[t.substr(i, j - i + 1)]++;
                int cnt = 0;
                for(auto &ele : mp) {
                    if(ele.first == s) break;
                    cnt += ele.second;
                }
                if(cnt == k) {
                    res = t;
                    break;
                }
            }
            if(res[0] != '?') {
                cout << res << '\n';
                return;
            }
        }
        puts("Impossible");
    }
}

namespace sub2 {
    const int M = 3005;
    int f[M], pre[M];
    void main() {
        memset(f, 0x3f, sizeof(f)), memset(pre, 0, sizeof(pre));
        int lower = n * (n + 1) / 2 - 1;
        if(lower > k) return puts("Impossible"), void();
        if(lower == k) {
            upw(i, 1, n) cout << s[i];
            cout << '\n';
            return;
        }
        //cerr << "meow\n";
        f[0] = 0;
        for(int j = n; ; ++j) {
            int cnt = (n - 1) * (j + (j - (n - 1) + 1)) / 2;
            if(cnt > k) break;
            f[cnt] = j;
        }
        upw(i, lower, k) if(f[i] < 1e9) {
            //if(i <= lower + 20) cerr << "meow " << i << ' ' << f[i] << '\n';
            upw(j, 1, k) {
                int cnt = j < n ? j * (j + 1) / 2 : (n - 1) * (j + (j - (n - 1) + 1)) / 2;
                //if(i == lower && j <= 20) cerr << j << ' ' << cnt << '\n';
                if(cnt && i + cnt <= k) {
                    if(vmin(f[i + cnt], f[i] + j + 1)) pre[i + cnt] = i;
                }
            }
        }
        //cerr << n << '\n';
        //upw(i, k - 20, k) if(f[i] < 1e9) {
        //    cerr << i << ' ' << f[i] << ' ' << pre[i] << '\n';
        //}
        if(f[k] >= 1e9) return puts("Impossible"), void();
        vector<int> vec;
        int repcnt = 0;
        for(int i = k; i; i = pre[i]) {
            int val = f[i] - f[pre[i]];
            if(pre[i]) --val;
            vec.push_back(val);
            if(++repcnt >= 100000) break;
        }
        reverse(all(vec));
        //for(auto v : vec) cerr << v << ' '; cerr << '\n';
        upw(i, 0, (int)vec.size() - 1) {
            upw(j, 1, vec[i]) cout << 0;
            if(i < (int)vec.size() - 1) cout << 1;
        }
        puts("");
    }
}

namespace sub3 {
    const int N = 55;
    const int M = 2005;
    bitset<N> f[2][M][M];
    map<tuple<int, int, int, int>, tuple<int, int, int, int, int> > pre;
    void main() {
        clear(pre);
        memset(f, 0, sizeof(f));
        f[0][0][0][0] = 1;
        int reslen = -1, resx = -1, reso = -1;
        int CNT = 0;
        upw(o, 0, 1) upw(i, 0, k / n + 50) {
            //cerr << "meow\n
            upw(j, 0, k) {
                upw(x, 0, n + 2) {
                        ++CNT;
                    if(f[o][i][j][x]) {
                        //not selected
                        f[o][i + 1][j + i][min(x + 1, n + 2)] = 1;
                        pre[tuple<int, int, int, int>(i + 1, j + i, min(x + 1, n + 2), o)] = {i, j, x, o, 0};
                        //selected
                        if(o == 0 && x >= n - 1 || o == 1 && x >= n || x == 0 && i != 0) {
                            if(j + n - 1 <= k) {
                                f[1][i + 1][j + n - 1][0] = 1;
                                pre[tuple<int, int, int, int>(i + 1, j + n - 1, 0, 1)] = {i, j, x, o, 1};
                            }
                        }
                    }
                }
            }
            int flag = 0;
            upw(x, 0, n + 2) upw(o, 0, 1) {
                if(f[o][i][k][x]) {
                    //cerr << get<4>(pre[tuple<int, int, int, int>(i, o, k, x)]) << '\n';
                    reslen = i;
                    resx = x;
                    reso = o;
                    flag = 1;
                    break;
                }
            }
            if(flag) break;
        }
        //cerr << CNT << '\n';
        if(reslen == -1) return puts("Impossible"), void();
        //cerr << ' ' << reslen << '\n';
        //return;
        int a = reslen, b = k, c = resx, d = reso;
        vector<int> ans;
        int rem = 0;
        upw(round, 1, reslen) {
            auto pre = sub3::pre[tuple<int, int, int, int>(a, b, c, d)];
            if(get<4>(pre)) rem = n;
            //cerr << round << ' ' << rem << '\n';
            ans.push_back(rem ? 1 : 0);
            rem = max(rem - 1, 0);
            a = get<0>(pre), b = get<1>(pre), c = get<2>(pre), d = get<3>(pre);
        }
        for(auto c : ans) cout << c;
        cout << '\n';
    }
}

void WaterM() {
    scanf("%d%d%s", &n, &k, s + 1);
    if(Type <= 3) return sub1::main();
    if(Type <= 6) return sub2::main();
    if(Type <= 9) return sub3::main();
}

signed main() {
    freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
    signed _ = 1;
    scanf("%d", &Type);
    scanf("%d", &_);
    upw(round, 1, _) WaterM();
    return 0;
}
