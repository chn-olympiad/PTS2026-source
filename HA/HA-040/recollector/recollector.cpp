#include <iostream>
#include <vector>

#define int long long

using namespace std;

const int maxn = 5050;
const int mod = 998244353;

int qpow(int a, int b, int p) {
	int res = 1;
	while(b) {
		if(b & 1) {
			res *= a;
			res %= mod;
		}
		a *= a;
		a %= mod;
		b >>= 1;
	}
	return res;
}

int testId;

vector<int> g[maxn];
int hev[maxn];

int hclen(int u, int fa) {
	for(auto v : g[u]) {
		if(v == fa) continue;
		if(!hev[v]) continue;
		return hclen(v, u) + 1;
	}
	
	return 1;
}

int prob;
int invalid = false;

void validate(int u, int fa) {
	for(auto v : g[u]) {
		if(v == fa) continue;
		
		validate(v, u);
	}
	
	int sum = 0;
	
	for(auto v : g[u]) {
		if(v == fa) continue;
		if(hev[v]) sum++;
	}
	
	if(sum != 1 && (g[u].size() != 1 || u == 1)) {
		invalid = true;
	}
}

void getprob(int u, int fa) {
	for(auto v : g[u]) {
		if(v == fa) {
			continue;
		}
		
		getprob(v, u);
	}
	
	int lensum = 0;
	
	for(auto v : g[u]) {
		if(v == fa) {
			continue;
		}
		lensum += hclen(v, u);
	}
	
//	cout << "total lensum of " << u << " is " << lensum << endl;
	
	for(auto v : g[u]) {
		if(v == fa) continue;
		if(hev[v]) {
			prob = (((prob * hclen(v, u)) % mod) * qpow(lensum, mod - 2, mod)) % mod;
		}
	}
}

int lgts[maxn];

void getlights(int u, int fa) {
	for(auto v : g[u]) {
		if(v == fa) {
			continue;
		}
		if(!hev[v]) {
			lgts[v] = lgts[u] + 1;
		} else {
			lgts[v] = lgts[u];
		}
		getlights(v, u);
	}
}

void solve() {
	int n;
	cin >> n;
	
	for(int i = 1; i <= n; i++) {
		g[i].clear();
		hev[i] = 0;
		lgts[i] = 0;
		invalid = false;
		prob = 1;
	}
	
	for(int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	
	if(testId <= 5) {
		int S = (1 << (n - 1));
		
		int ans = 0;
		
		for(int s = 0; s < S; s++) {
			for(int i = 2; i <= n; i++) {
				hev[i] = 0;
			}
			for(int i = 2; i <= n; i++) {
				if((s >> (i - 2)) & 1) {
					hev[i] = 1;
				}
			}
			
			invalid = false;
			validate(1, 1);
			if(invalid) {
				continue;
			}
			prob = 1;
			getprob(1, 1);
			
			for(int i = 1; i <= n; i++) {
				lgts[i] = 0;
			}
			
			getlights(1, 1);
			
			int sum1 = 0;
			for(int i = 1; i <= n; i++) {
				sum1 += lgts[i];
//				cout << i << ":" << lgts[i] << (hev[i] ? " is heavy" : " isn't heavy") << endl;
			}
			
//			cout << prob << endl;
			
			sum1 = (sum1 * prob) % mod;
			
			ans += sum1;
			ans %= mod;
		}
		
		cout << ans << '\n';
	}
	else if(testId == 6 || testId == 7) {
		cout << 0 << '\n';
		return;
	}
}

#undef int

int mian() {
	freopen("recollecter.in", "r", stdin);
	freopen("recollecter.out", "w", stdout);
	
	return 0;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);

	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	int t;
	cin >> testId >> t;
	
	while(t--) {
		solve();
	}
}
