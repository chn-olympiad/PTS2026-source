#include<bits/stdc++.h>
using namespace std;

const int N = 152, K = 3e3 + 2;
int Ttyp, T, n, k, lim;
char _c[N], Ans[K];
bitset<2002> f[2302][152][2];

int c[N], fail[N], cv_yg[N][2], cv_pre[N][2], nxt[N][2], sum;

int ff[K], F[K], Flst[K];

inline void init(){
    for(int i = 1; i <= n; ++i) c[i] = _c[i] - '0';
    fail[0] = fail[1] = 0;
    for(int i = 2, p = 0; i <= n; ++i){
        while(p && c[p + 1] != c[i]) p = fail[p];
        if(c[p + 1] == c[i]) ++p;
        fail[i] = p;
    }
    for(int i = 0; i <= n; ++i){
        for(int ch = 0; ch < 2; ++ch){
            int now = i;
            cv_yg[i][ch] = cv_pre[i][ch] = nxt[i][ch] = 0;
            if(now == n) now = fail[now];
            while(1){
                if(c[now + 1] >= ch){
                    if(c[now + 1] == ch && now + 1 < n) ++cv_pre[i][ch];
                    else if(c[now + 1] > ch) ++cv_yg[i][ch];
                }
                if(!nxt[i][ch] && c[now + 1] == ch) nxt[i][ch] = now + 1;
                if(now == 0) break;
                now = fail[now];
            }
        }
    } 
    sum = 0;
    for(int i = 1; i <= n; ++i)
        for(int j = i; j <= n; ++j){
            int len = j - i + 1;
            bool ok = false;
            if(len == n) continue;
            for(int k = 1; k <= len; ++k)
                if(c[k] < c[i + k - 1]) break;
                else if(c[k] > c[i + k - 1]) {ok = true; break;}
            sum += ok; 
        }
}
inline bool chk_allzero(){
    for(int i = 1; i <= n; ++i) 
        if(c[i] != 0) return false;
    return true;
}
inline void solve(){
    scanf("%d%d%s", &n, &k, _c + 1);     
    init();
    if(sum > k || (n == 1 && c[1] == 0)){
        puts("Impossible");
        return ;
    }
    
    // for(int i = 0; i <= n; ++i) cout << fail[i] << ' ' << cv[i][0] << ' ' << nxt[i][0] << " | " << cv[i][1] << ' ' << nxt[i][1] << endl;
    if(chk_allzero()){
        int awa = k;
        for(int i = 1; i <= k; ++i){
            ff[i] = 0;
            for(int j = 1; j <= i; ++j) ff[i] += min(n - 1, j);
            if(ff[i] > k) {awa = i; break;}
        }
        // for(int i = 1; i <= k; ++i) cout << ff[i] << ' ';
        // return ;
        for(int i = 0; i <= k; ++i) F[i] = -1;
        for(int i = n; i < awa; ++i) F[ff[i]] = i, Flst[ff[i]] = i;
        for(int i = 1; i < k; ++i){
            if(F[i] == -1) continue;
            for(int j = 1; j < awa; ++j){
                if(i + ff[j] > k) break;
                int res = F[i] + j + 1;
                if(F[i + ff[j]] == -1 || res < F[i + ff[j]])
                    F[i + ff[j]] = res, Flst[i + ff[j]] = j;
            }
        }
        if(F[k] == -1) puts("Impossible");
        else{
            int now = k, pos = F[k];
            while(now){
                int llen = Flst[now];
                for(int i = pos - llen + 1; i <= pos; ++i) Ans[i] = '0';
                pos -= llen;
                Ans[pos] = '1';
                --pos, now -= ff[llen]; 
            }
            for(int i = 1; i <= F[k]; ++i) putchar(Ans[i]);
            putchar('\n');
        }
        return ;
    }
    else if(Ttyp <= 3){
        lim = 25;
    }
    else{
        lim = n + k;
    }
    for(int ans = n; ans <= lim; ++ans){
        for(int i = 0; i <= ans; ++i) 
            for(int j = 0; j <= n; ++j)
               f[i][j][0].reset(), f[i][j][1].reset();
        f[0][0][0].set(0);
        for(int len = 1; len <= ans; ++len){
            for(int i = 0; i <= n; ++i){
                for(int ok = 0; ok < 2; ++ok){
                    if(!f[len - 1][i][ok].any()) continue;
                    for(int ch = 0; ch < 2; ++ch){
                        int add = 0;
                        add = cv_yg[i][ch] * (ans - len + 1) + cv_pre[i][ch];
                        f[len][nxt[i][ch]][ok | (nxt[i][ch] == n)] |= (f[len - 1][i][ok] << add);
                    }
                }
            }
        }
        int pos = -1;
        for(int i = 0; i <= n; ++i)
            if(f[ans][i][1][k] == true){
                pos = i;
                break;
            }
        if(pos != -1){
            int typ = true, K = k;
            for(int len = ans - 1; ~len; --len){
                int lst_i = -1, lst_typ = -1, lst_ch = -1, lst_k = -1;
                for(int i = 0; lst_i == -1 && i <= n; ++i)
                    for(int ok = 0; lst_i == -1 && ok < 2; ++ok)
                        for(int ch = 0; lst_i == -1 && ch < 2; ++ch){
                            int add = cv_yg[i][ch] * (ans - len) + cv_pre[i][ch];
                            if(K >= add && nxt[i][ch] == pos && (ok | (nxt[i][ch] == n)) == typ && f[len][i][ok][K - add]){
                                lst_i = i, lst_typ = ok, lst_ch = ch, lst_k = K - add;
                                break;
                            }
                        }
                pos = lst_i, typ = lst_typ, K = lst_k;
                Ans[len + 1] = lst_ch + '0';
            }
            for(int i = 1; i <= ans; ++i) putchar(Ans[i]);
            putchar('\n');
            return ;
        }
    }
    puts("Impossible");
}
signed main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);
    // T = 1;
    cin >> Ttyp >> T;
    while(T--) solve();
    return 0;
}
