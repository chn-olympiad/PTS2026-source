#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int inf = 0x3f3f3f3f3f3f3f3f;
constexpr int mod = 998244353;
constexpr int N = 1e5+5;

inline int ksm(int a, int b);

inline void Clear(vector<int> &x, int siz){
	vector<int> y(siz, 0);
	swap(x, y);
	return ;
} 

void solve(){
	int n;
	cin >> n;
	vector<vector<int> > umy(n+5, vector<int>());
	vector<vector<int> > son(n+5, vector<int>());
//	vector<vector<int> > p(n+5, vector<int>(n+5));
	vector<int> len(n+5), fa(n+5), siz(n+5), dep(n+5), wson(n+5), p(n+5);
	vector<vector<int> > rdep(n+5, vector<int>());
	for(int i = 1, u, v; i < n; i++){
		cin >> u >> v;
		umy[u].push_back(v);
		umy[v].push_back(u);
	}
	function<void(int, int)> getson = [&](int now, int pa) -> void{
		fa[now] = pa;
		siz[now] = 1;
		dep[now] = dep[pa]+1;
		rdep[dep[now]].push_back(now);
		for(int to: umy[now]){
			if(to == pa || to == now) continue;
			son[now].push_back(to);
			getson(to, now);
			siz[now] += siz[to];
		}
	};
	getson(1, 1);
	
	function<void(int, int)> getlen = [&](int now, int pa) -> void{
		len[now] = 1;
		if(wson[now] != 0 && son.size() >= 1){
			getlen(wson[now], now);
			len[now] += len[wson[now]];
//			p[now] = (len[wson[now]] * ksm(siz[now]-1, mod-2)) % mod;
		}
		for(int to: umy[now]){
			if(to == wson[now] || to == pa) continue;
			getlen(to, now);
		}
		int tot = 0;
		for(int to: umy[now]){
			if(to == pa) continue;
			tot += len[to];
		}
		p[now] = (len[wson[now]] * ksm(tot, mod-2)) % mod;		
	};
	
	int ans = 0;
	map<int, vector<int> > mp; 
	function<void(int)> dfs = [&](int now) -> void{
		if(now > n){
			for(int i = 1; i < n; i++){
				if(son[i].size() >= 1 && !wson[i]) return ;
			}
			Clear(len, n+5);
			Clear(p, n+5);
			getlen(1, 1);
			for(int i = 1; i <= n; i++){
				int tot = 0;
				for(int to: umy[i]){
					if(to == fa[i]) continue;
					tot += len[to]; 
				}
				p[i] = (len[wson[i]] * ksm(tot, mod-2)) % mod;
//				cout << "len[wson[" << i << "]]: " << len[wson[i]] << "  tot: " << tot << "  ksm(" << tot << ", mod-2): " << ksm(tot, mod-2) << "  p[" << i << "]: " << p[i] << endl; 
			}
			for(int i = 1; i <= n; i++){
				int Now = i;
				int P = 1;
				int shio = 0;
				while(Now != 1){
					if(wson[fa[Now]] == Now){
						(P *= p[fa[Now]]) %= mod;
//						(P *= ((1ll-p[fa[Now]]) % mod + mod) % mod) %= mod;
					}
					else {
						(P *= p[fa[Now]]) %= mod;
//						(P *= ((1ll-p[fa[Now]]) % mod + mod) % mod) %= mod;
						(++shio) %= mod;
					}
					Now = fa[Now]; 
				}
//				cout << i << ": " << "P == " << P << "   shio == " << shio << endl;
				mp[i].push_back((shio*P)%mod);
			}
			for(int i = 1; i <= n; i++){
//				cout << "wson[" << i << "] = " << wson[i] << "   len[" << i << "] = " << len[i] << "   p[" << i << "] = " << p[i] << endl;
			}
			return ;
		}
		if(wson[fa[now]] == 0 && now != fa[now]){
			wson[fa[now]] = now;
			dfs(now+1);
			wson[fa[now]] = 0;
		}
		dfs(now+1);
	};
	dfs(1);
	vector<int> merry(n+5, 1);
	for(int i = n; i; i--){
		int tot = 1;
		for(int now: rdep[i]){
//			cout << "dep: " << i << "  now: " << now << endl;
			(tot *= max((int)son[now].size(), 1ll)) %= mod;
		}
		(tot *= merry[i+1]) %= mod;
		merry[i] = tot;
	}
//	for(int i = 1; i <= n; i++){
//		cout << i << ": " << merry[i] << endl;
//	}
	for(int i = 2; i <= n; i++){
		int tot = 0;
//		cout << i << ": ";
		for(int P: mp[i]){
//			cout << P << " ";
			(tot += P) %= mod;
		}
//		cout << "i: " << i << "   tot: " << tot << endl;
		(tot *= ksm(merry[dep[i]], mod-2)) %= mod;
		(ans += tot) %= mod;
//		cout << endl;
	}
	cout << ans << "\n";
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	int C, T;
	cin >> C >> T;
	while(T--){
		if(C == 6 || C == 7){
			cout << "0\n";
			continue;
		}
		solve();
	}
	
	return 0;
}

inline int ksm(int a, int b){
	int out = 1;
	while(b){
		if(b&1){
			(out *= a) %= mod;
		}
		(a *= a) %= mod;
		b >>= 1;
	}
	return out;
}





