#include <bits/stdc++.h>
#define pb push_back
using namespace std;
bool ST;

const int N = 3e2 + 5;

int C,n,m,fleg,a[N],b[N],mo[N];
deque<int> tmp;

void dfs(int u){
	if (fleg) return;
	if (u > n - m){
//		cout << u << endl;
		while (tmp.size()) tmp.pop_back();
		for (int i = 1;i <= n;++i) tmp.pb(a[i]);
		for (int i = 1;i <= n - m;++i){
			if (mo[i] == 1){
				int x = tmp.front();tmp.pop_front();
				int y = tmp.front();tmp.pop_front();
				tmp.pb(x ^ y); 
			}else{
				int x = tmp.back();tmp.pop_back();
				int y = tmp.back();tmp.pop_back();
				tmp.push_front(x ^ y); 
			}
		}int flag = 1;
		for (int i = 1;i <= m;++i){
			flag &= (b[i] == tmp.front());
			tmp.pop_front();
		}if (flag){
			cout << "Yes\n";
			for (int i = 1;i <= n - m;++i) cout << mo[i] << ' ';
			cout << '\n';fleg = 1;
		}return;
	}mo[u] = 1;
	dfs(u + 1);
	if (fleg) return;
	mo[u] = 2;
	dfs(u + 1);
}

void solve(){
	cin >> n >> m;//cout << n << ' ' << m << endl;
	for (int i = 1;i <= n;++i) cin >> a[i];
	for (int i = 1;i <= m;++i) cin >> b[i];
	fleg = 0;
	if (m == 1){
		int tot = 0;
		for (int i = 1;i <= n;++i) tot ^= a[i];
		if (tot == b[1]){
			cout << "Yes\n";
			for (int i = 1;i <= n - 1;++i) cout << "1 ";
			cout << '\n';
		}else cout << "No\n";
		return;
	}dfs(1);
	if (!fleg) cout << "No\n";
}

bool ED;
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
//	mt19937 rnd(time(0));
	
	int T;cin >> C >> T;
	while (T--) solve();

//	cerr << "\ntime used: " << 1.0 * clock() / CLOCKS_PER_SEC * 1000.0 << " ms\n";
//	cerr << "memory used: " << 1.0 * abs(&ST - &ED) / 1024.0 / 1024.0 << " MB"; 
	return 0;
}
