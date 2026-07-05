#include <bits/stdc++.h>
#define int long long
#define N 500231
using namespace std;
const int INF = 4e18;
const int mod = 998244353;

int T = 1, C;

int n, m;
deque <int> a;
bool fnd = 0;
int b[N];
vector <array<int, 3>> op;
void dfs(){
	if(n == m){
		bool flg = 1;
		for(int i = 0; i < n; i++)
			flg &= (a[i] == b[i]);
		if(flg == 1){
			fnd = 1;
			cout << "Yes\n";
			for(auto p : op)
				cout << p[0] << ' ';
			cout << '\n';
			return ;
		}
	}
	if(n > m){
		array <int, 3> ope = {1, a[0], a[1]};
		op.push_back(ope);
		a.push_back(ope[1] ^ ope[2]);
		a.pop_front(); a.pop_front();
		n--;
		dfs();
		if(fnd) return ;
		a.pop_back();
		a.push_front(ope[2]); a.push_front(ope[1]);
		op.pop_back();
		n++;
		
		ope = {2, a[a.size() - 1], a[a.size() - 2]};
		op.push_back(ope);
		a.push_front(ope[1] ^ ope[2]);
		a.pop_back(); a.pop_back();
		n--;
		dfs();
		if(fnd) return ;
		a.pop_front();
		a.push_back(ope[2]); a.push_back(ope[1]);
		op.pop_back();
		n++;
	}
}

void solve(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++){
		int x; cin >> x;
		a.push_back(x);
	}
	for(int i = 0; i < m; i++)
		cin >> b[i];
	dfs();
	if(!fnd) cout << "No\n";
}

signed main(){
	// freopen("night.in", "r", stdin);
	// freopen("night.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	cin >> C >> T;
	while(T--)
		solve();
	return 0;
}
