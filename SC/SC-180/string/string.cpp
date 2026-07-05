# include <bits/stdc++.h>
# define fr front
# define fir first
# define sec second
# define vec vector
# define pb push_back
# define lb lower_bound
# define ub upper_bound
# define all(x) x.begin(), x.end()
# define mem(a, b) memset(a, b, sizeof(a))

# define lc t[p].l
# define rc t[p].r
# define ls(p) p << 1
# define rs(p) p << 1 | 1
# define lson ls(p), l, mid
# define rson rs(p), mid + 1, r

# define each1(x, a) for(auto (x) : (a))
# define each2(x, a) for(auto (&x) : (a))
# define rep(i, a, b) for(int i = (a); i <= (b); ++ i)
# define pre(i, a, b) for(int i = (a); i >= (b); -- i)
# define G(i, h, u, ne) for(int i = h[u]; i; i = ne[i])
using namespace std;

using DB = double;
using LL = long long;
using LDB = long double;
using PII = pair<int, int>;
using ULL = unsigned long long;

const int N = 2e2 + 10;
const int INF1 = 0x3f3f3f3f, INF2 = INT_MAX;
const LL INF3 = 1e18, INF4 = 0x3f3f3f3f3f3f3f3f, INF5 = LLONG_MAX;

int sub, T, n, k, cnt, backup;

char s[N], t[20], order[20];

void calc(char *str, int l, int len){
	rep(i, 1, min(n, len - l + 1)){
		if(str[i] == s[i]) continue;
		if(str[i] < s[i]){
			cnt += len - l + 1;
			return;
		}
		
		else{
			cnt += i - 1;
			return;
		}
	}
	
	cnt += min(n, len - l + 1);
	if(len - l + 1 >= n) cnt --;
}

bool solve(int len){
	rep(ll, 0, len - n){
		cnt = backup;
		
		rep(i, 1, ll) t[i] = order[i] + '0';
		rep(i, ll + 1, ll + n) t[i] = s[i - ll];
		rep(i, ll + n + 1, len) t[i] = order[i - n] + '0';
//		rep(i, 1, len) cout << t[i];
//		cout << "\n";
		
		rep(l, 1, len){
			calc(t + l - 1, l, len);
//			if(len == 2 && t[1] == '1' && t[2] == '0') cout << "l:" << l << " cnt:" << cnt << "\n";
		}
		
		
		
		if(cnt == k){
			rep(i, 1, len) cout << t[i];
			cout << "\n";
			return true;
		}
	}
	
	return false;
}

bool dfs(int k, int g){
	if(k == g + 1){
		return solve(g + n);
	}
	
	order[k] = 0;
	if(dfs(k + 1, g)) return true;
	order[k] = 1;
	if(dfs(k + 1, g)) return true;
	return false;
}

namespace sub46{
	void solve(int x){
		pre(i, 25, 1){
			if((i + 1) * i / 2 <= x){
				cout << "1";
				rep(j, 1, i) cout << "0";
				x -= (i + 1) * i / 2;
				i ++;
			}
		}
	}
	
	void main(){
		while(T --){
			cin >> n >> k >> s + 1;
			cnt = n * (n + 1) / 2 - 1;
			if(k < cnt){
				cout << "Impossible\n";
				continue;
			}
			
			if(k == cnt){
				rep(i, 1, n) cout << s[i];
				cout << "\n";
				continue;
			}
			
			int sum = n + (k - cnt) / (n - 1);
			rep(i, 1, sum) cout << "0";
			cnt += (n - 1) * (sum - n);
			sum = k - cnt;
			solve(sum);
			cout << "\n";
		}
	}
}

signed main(){
# ifndef LOCAL
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
# endif
//	freopen("string2.in", "r", stdin);
//	freopen("my.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	
	cin >> sub >> T;
	
	if(4 <= sub && sub <= 6){
		sub46::main();
		return 0;
	}
	
	while(T --){
		cnt = 0;
		cin >> n >> k >> s + 1;
		rep(l, 1, n){
			calc(s, l, n);
		}
		
		backup = cnt;
		
//		cout << "backup:" << cnt << "\n";
		
		if(k < cnt){
			cout << "Impossible\n";
			continue;
		}
		
		if(k == cnt){
			rep(i, 1, n){
				cout << s[i];
			}
			
			cout << "\n";
			continue;
		}
		
		bool sol = false;
		
		rep(len, n + 1, 15){
			if(dfs(1, len - n)){
				sol = true;
				break;
			}
		}
		
		if(!sol) cout << "Impossible\n";
	}
	
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

10
Impossible
0101
011100
001100
*/
/*
0 1
1 1
1
*/