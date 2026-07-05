#include "perm.h"
#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define ld long double
#define N (int)(1e5 + 5)
#define M (int)(1e6 + 5)
#define inf (int)(1e9)
#define mod (int)(1e9 + 7)
#define qwe(i, l, r) for(int i = l; i <= r; i++)
#define ewq(i, r, l) for(int i = r; i >= l; i--)
#define P pair<int, int>
#define MP make_pair
#define fi first
#define se second
using namespace std;
int Case;
inline int read(){
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || '9' < ch){
        f = ch == '-' ? -f : f;
        ch = getchar();
    }
    while('0' <= ch && ch <= '9'){
        x = (x << 1) + (x << 3) + (ch ^ 48);
        ch = getchar();
    }
    return x * f;
}
int a[11][11];
bool vis[11];
vector<int>b(11), Ans(11);
void init(int c, int t){Case = c;}
int solve(int l, int r){
    if(l == r) return l;
    int mid = (l + r) >> 1;
    if(!query(l, mid)) return solve(mid + 1, r);
    else return solve(l, mid);
}
void dfs(int now, int n){
    if(now == n){
        bool flag = 1;
        qwe(l, 0, n - 1){
            if(!flag) break;
            qwe(r, l, n - 1){
                int x = 0;
                vector<int>Vis(11, 0);
                qwe(i, l, r) Vis[b[i]] = 1;
                qwe(i, 0, n - 1){
                    if(!Vis[i]){
                        x = i;
                        break;
                    }
                }
                if(x != a[l][r]){
                    flag = 0;
                    break;
                }
            }
        }
        if(flag) Ans = b;
        return;
    }
    qwe(i, 0, n - 1){
        if(!vis[i]){
            b[now] = i;
            vis[i] = 1;
            dfs(now + 1, n);
            vis[i] = 0;
        }
    }
}
vector<int> perm(int n){
    vector<int>ans(n + 1, 0);
    if(1 <= Case && Case <= 3){
        qwe(l, 0, n - 1)
            qwe(r, l, n - 1) a[l][r] = query(l, r);
        qwe(i, 0, n - 1) b[i] = Ans[i] = 0;
        b[0] = a[1][n - 1], b[n - 1] = a[0][n - 2];
        vis[b[0]] = vis[b[1]] = 1;
        dfs(1, n - 1);
        return Ans;
    }
    else if(4 <= Case && Case <= 8){
        int id = solve(0, n - 1);

    }
    else if(9 <= Case && Case <= 10){
        qwe(i, 0, n) vis[i] = 0;
        int lst = 1, lstid = 0, cnt = 1;
        qwe(i, 1, n - 1){
            int x = query(0, i);
            if(x > lst){
                qwe(j, lst, x - 1) ans[i - (j - lst)] = j, vis[j] = 1;
                lst = x;
            }
        }
        qwe(i, 1, n - 1){
            if(!ans[i]){
                while(vis[cnt]) cnt++;
                ans[i] = cnt, vis[cnt] = 1;
            }
        }
        return ans;
    }
    else if(11 <= Case && Case <= 12){
        int id = solve(0, n - 1), l = id, r = id, now = 1;
        while(0 < l || r < n - 1){
            if(1 <= l && query(l - 1, id) != now) l--, ans[l] = now;
            else r++, ans[r] = now, now++;
            now++;
        }
    }
    return ans;
}
/*

Makka pakka :D
*/
