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

const int N = 3e2 + 10;
const int INF1 = 0x3f3f3f3f, INF2 = INT_MAX;
const LL INF3 = 1e18, INF4 = 0x3f3f3f3f3f3f3f3f, INF5 = LLONG_MAX;

int sub, T, n, m, ans;
int a[N], b[N];

deque<int> q;

namespace sub3{
	int x;
	
	void solve(){
		while(T --){
			cin >> n >> m;
			rep(i, 1, n) cin >> a[i], x ^= a[i];
			rep(i, 1, m) cin >> b[i];
			if(b[1] == x){
				cout << "Yes\n";
				rep(i, 1, n - m) cout << "1 ";
				cout << "\n";
			}
			
			else{
				cout << "No\n";
			}
		}
	}
}

signed main(){
# ifndef LOCAL
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
# endif
//	freopen("night1.in", "r", stdin);
//	freopen("my.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	
	cin >> sub >> T;
	
	if(sub == 3){
		sub3::solve();
		return 0;
	}
	
	while(T --){
		ans = 0;
		cin >> n >> m;
		rep(i, 1, n) cin >> a[i];
		rep(i, 1, m) cin >> b[i];
		if(n == m){
			bool ok = true;
			rep(i, 1, n){
				if(a[i] != b[i]){
					ok = false;
					break;
				}
			}
			
			if(ok) cout << "Yes\n\n";
			else cout << "No\n";
			continue;
		}
		
		int op = n - m;
		rep(s, 0, (1 << op) - 1){
//			cout << "s:" << s << "\n";
			while(!q.empty()) q.pop_back();
			rep(i, 1, n) q.pb(a[i]);
			rep(i, 1, op){
				if((s >> (i - 1)) & 1){
					int x = q.back();
					q.pop_back();
					int y = q.back();
					q.pop_back();
//					cout << x << " " << y << " " << (x ^ y) << "\n";
					q.push_front(x ^ y);
//					for(auto val : q) cout << "val:" << val << " ";
				}
				
				else{
					q.pb(q[1] ^ q[2]), q.pop_front(), q.pop_front();
				}
			}
			
			bool ok = true;
			
			int i = 1;
			for(auto val : q){
				if(val != b[i]){
					ok = false;
					break;
				}
				
				i ++;
			}
			
			if(ok){
				ans = s;
				break;
			}
		}
		
		if(ans){
			cout << "Yes\n";
			rep(i, 1, op){
				cout << ((ans >> (i - 1)) & 1) + 1 << " ";
			}
			
			cout << "\n";
		}
		
		else cout << "No\n";
	}
	
	return 0;
}
/*
0 1
3 2
3 4 2
6 3
*/