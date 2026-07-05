#include <bits/stdc++.h>
using namespace std;

const int N = 200 + 12;

int c, n, k, Ans[N][2], mn; string s, ans;

void dfs(int qs, int hs, bool flg){
    if(qs + hs + n - 2 > 15 || qs + hs + n - 2 >= mn) return;
    if(flg){
        string S;
        for(int i = 1; i < qs; i ++) S.push_back(char(Ans[i][0] + '0'));
        S += s;
        for(int i = 1; i < hs; i ++) S.push_back(char(Ans[i][1] + '0'));
        int res = 0;
        for(int i = 0; i < S.size(); i ++){
            if(res > k) break;
            if(S[i] < s[0]) res += S.size() - i;
            else if(S[i] == s[0]){
                if(i + n - 1 < S.size()){
                    for(int j = i, l = 0; l < s.size(); j ++, l ++){
                        if(S[j] == s[l]){
                            if(l + 1 != s.size()) ++ res;
                        }else{
                            if(S[j] > s[l]) break;
                            else{
                                res += S.size() - j;
                                break;
                            }
                        }
                    }
                }else{
                    for(int j = i, l = 0; j < S.size(); j ++, l ++){
                        if(S[j] == s[l]){
                            if(l + 1 != s.size()) ++ res;
                        }else{
                            if(S[j] > s[l]) break;
                            else{
                                res += S.size() - j;
                                break;
                            }
                        }
                    }
                }
            }
        }
        if(res == k){
            if(S.size() < mn){
                mn = S.size(); ans = S;
            }
        }
    }
    if(!flg){
        Ans[qs][0] = 0; dfs(qs + 1, hs, flg); dfs(qs + 1, hs, flg ^ 1);
        Ans[qs][0] = 1; dfs(qs + 1, hs, flg); dfs(qs + 1, hs, flg ^ 1);
        Ans[qs][0] = 0;
    }else{
        Ans[hs][1] = 0; dfs(qs, hs + 1, flg);
        Ans[hs][1] = 1; dfs(qs, hs + 1, flg);
        Ans[hs][1] = 0;
    }
}

int Mn;
char A[N << 3], B[N << 3];

void DFS(int id, int res, int siz){
    if(id > Mn) return;
    if(res > k) return;
    if(res == k){
        Mn = id - 1;
        for(int i = 1; i < id; i ++) B[i] = A[i];
        return;
    }
    A[id] = '0'; DFS(id + 1, res + min(n - 1, siz + 1), siz + 1);
    A[id] = '1'; DFS(id + 1, res, 0);
}

void solve(){
    cin >> n >> k >> s;
    if(c <= 3){
        mn = 1e9; dfs(1, 1, false); dfs(1, 1, true);
        if(mn == 1e9) cout << "Impossible\n";
        else cout << ans << '\n';
    }else if(c <= 6){
        int siz = n, res = n * (n + 1) / 2 - 1; Mn = 1e9;
        while(res < k){
            if(k - res <= 50){
                Mn = 1e9; DFS(1, res, siz);
                break;
            }
            if(siz < n - 1){
                if(res + siz + 1 <= k){
                    s.push_back('0'); res += siz + 1; ++ siz;
                }else{
                    s.push_back('1'); siz = 0;
                }
            }else{
                if(res + n - 1 <= k){
                    s.push_back('0'); res += n - 1; ++ siz;
                }else{
                    s.push_back('1'); siz = 0;
                }
            }
        }
        if(res != k && Mn == 1e9) cout << "Impossible\n";
        else{
            if(res == k) cout << s << '\n';
            else{
                cout << s;
                for(int i = 1; i <= Mn; i ++) cout << B[i];
                cout << '\n';
            }
        }
    }else if(c <= 9){
        int res = n * (n + 1) / 2 - 1, siz = n;
        if(res == k){
            cout << s << '\n';
            return;
        }
        int Min = 1e9, Mini = 0, Minj = 0, Mink = 0, f = 0;
        for(int i = 0; res < k; i ++){
            if(i) res += siz + 1, ++ siz;
            if(res > k) break;
            if(res == k){
                if(i + n < Min){
                    Min = i + n; Mini = i; Minj = Mink = 0; f = 0;
                }
                break;
            }
            int Res = res, Siz = siz;
            for(int j = 0; Res < k && i + n + j < Min; j ++){
                // cerr << i << ' ' << j << ' ' << Res << '\n';
                if(n == 1 && j > 1) break;
                if(j) Res += i + n - 1, ++ Siz;
                if(Res > k) break;
                if(Res == k){
                    if(i + n + j < Min){
                        Min = i + n + j; Mini = i; Minj = j; Mink = 0; f = 0;
                    }
                    break;
                }
                int RES = Res, SIZ = Siz;
                for(int l = 0; RES < k; l ++){
                    if(l <= n){
                        if(l) RES += i + l + n - 1, ++ SIZ;
                        // if(n == 48 && i == 5 && j == 0 && l == 3) cerr << RES << '\n';
                        if(RES > k) break;
                        if(RES == k){
                            if(i + n + j + l < Min){
                                Min = i + n + j + l; Mini = i; Minj = j; Mink = l; f = 0;
                            }
                            break;
                        }
                    }else{
                        if((k - RES) % SIZ == 0){
                            if(i + n + j + l - 1 + (k - RES) / SIZ < Min){
                                Min = i + n + j + l - 1 + (k - RES) / SIZ, Mini = i; Minj = j; Mink = l - 1; f = (k - RES) / SIZ;
                            }
                        }
                        RES += i + l + n - 1; ++ SIZ;
                        if(RES > k) break;
                        if(RES == k){
                            if(i + n + j + l < Min){
                                Min = i + n + j + l; Mini = i; Minj = j; Mink = l; f = 0;
                            }
                            break;
                        }
                    }
                }
            }
        }
        if(Min == 1e9) cout << "Impossible\n";
        else{
            for(int i = 1; i <= Mini; i ++) cout << 0;
            cout << s;
            for(int i = 1; i <= Minj; i ++) cout << 1;
            for(int i = 1; i <= Mink; i ++) cout << 0;
            for(int i = 1; i <= f; i ++) cout << 1;
            cout << '\n';
        }
    }
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    int T = 1; cin >> c >> T;
    while(T --) solve();
}