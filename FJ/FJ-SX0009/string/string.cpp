#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/hash_policy.hpp>

using namespace std;
using namespace __gnu_pbds;
using ull = unsigned long long;

mt19937_64 rnd;
ull C1 = rnd(), C2 = rnd(), C3 = rnd(), C4 = rnd();

int n, m, lim;
string S, ans;
gp_hash_table<ull, int> id;
int id_c = 1;
vector< vector< array<int, 3> > > lst;
vector< pair<int, int> > succ;

ull getHash(string S) {
    ull H = 20081103;
    for (auto x : S) H = H * 20080715 + x;
    return H;
}

vector<int> len;
vector< array<int, 3> > nxt[3];

int calc(string T, int lim) {
    int cnt = 0;
    for (int i = 0; i < lim; ++i) {
        for (int j = i; j < T.size(); ++j) {
            if (j - i >= S.size() || T[j] > S[j - i]) break;
            if (T[j] < S[j - i]) {
                cnt += T.size() - j;
                break;
            }
            if (j - i != S.size() - 1) ++cnt;
            if (cnt > m) return cnt;
        }
    }
    return cnt;
}

void getImp() {
    vector<string> W = {"", "0", "1"};
    for (int i = 0; i < n; ++i) {
        string cur;
        for (int j = i; j < n && (i <= lim + 5 && j - i <= lim + 5); ++j) {
            cur += S[j], W.push_back(cur);
            W.push_back(cur + "1");
        }
    }
    sort(W.begin(), W.end()), W.erase(unique(W.begin(), W.end()), W.end());
    len.resize(W.size());
    for (int i = 0; i < W.size(); ++i) len[i] = W[i].size();
    for (int i : {0, 1, 2}) {
        nxt[i].resize(W.size());
        string pre = (i == 0 ? "0" : (i == 1 ? "1" : S));
        for (int j = 0; j < W.size(); ++j) {
            string s = pre + W[j];
            nxt[i][j][0] = upper_bound(W.begin(), W.end(), s) - W.begin() - 1;
            nxt[i][j][1] = calc(s, pre.size());
            s += '0';
            nxt[i][j][2] = calc(s, pre.size()) - nxt[i][j][1];
        }
    }
}

vector< bitset<3005> > f;
int St;

void Bfs() {
    priority_queue< array<int, 3>, vector< array<int, 3> >, greater< array<int, 3> > > pq;
    if (id_c >= lst.size()) lst.resize(lst.size() * 2 + 10);
    if (id_c >= f.size()) f.resize(f.size() * 2 + 10);
    St = id_c;
    f[St][0] = 1, id[0] = St;
    id_c++;
    pq.push({0, 0, 0});
    while (!pq.empty()) {
        auto [usd, len, cur] = pq.top(); pq.pop();
        ull H = usd * C1 + len * C2 + cur * C3;
        int fid = id[H];
        if (f[fid].none()) continue;
        if (f[fid][m] && usd) {
            succ.push_back({len, fid});
        }
        for (int i : {0, 1, 2}) {
            if (usd && i == 2) continue;
            array<int, 3> W = nxt[i][cur];
            int tusd = usd || (i == 2), tlen = len + (i != 2), tcur = W[0];
            if (tlen > lim) continue;
            ull tH = tusd * C1 + tlen * C2 + tcur * C3;
            int nw = 0;
            if (!id[tH]) {
                if (id_c >= lst.size()) lst.resize(lst.size() * 2 + 10);
                if (id_c >= f.size()) f.resize(f.size() * 2 + 10);
                id[tH] = id_c++;
                nw = 1;
            }
            int tfid = id[tH];
            lst[tfid].push_back({fid, i, W[1] + W[2] * (len + (usd ? (int)S.size() : 0) - ::len[cur])});
            f[tfid] |= f[fid] << (W[1] + W[2] * (len + (usd ? (int)S.size() : 0) - ::len[cur]));
            if (nw) pq.push({tusd, tlen, tcur});
        }
    }
}

string getans(int id) {
    int cm = m;
    string Ans;
    while (id != St) {
        for (auto [a, b, c] : lst[id]) {
            if (cm >= c && f[a][cm - c]) {
                Ans += (b == 0 ? "0" : (b == 1 ? "1" : S));
                id = a, cm -= c;
                break;
            }
        }
    }
    return Ans;
}

void solve() {
    id.clear(), succ.clear();
    getImp();
    Bfs();
    if (succ.empty()) return;
    sort(succ.begin(), succ.end());
    ans = getans(succ[0].second);
}

signed main() {
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    int T; scanf("%*d%d", &T);
    while (T--) {
        scanf("%d%d", &n, &m);
        cin >> S;
        ans = "Impossible", lim = 1;
        if (count(S.begin(), S.end(), S[0]) == S.size()) lim = n;
        while (lim <= (1 << 12) && ans == "Impossible") {
            solve(), lim <<= 1;
        }
        if (ans != "Impossible") assert(calc(ans, ans.size()) == m);
        puts(ans.c_str());
    }
    return 0;
}