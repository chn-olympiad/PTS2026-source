#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int inf = 0x3f3f3f3f3f3f3f3f;
constexpr int mod = 998244353;
constexpr int N = 1e5+5;

void solve(){
	int n, m;
	cin >> n >> m;
	vector<int> a(n+5), b(m+5), umy(n+5);
	for(int i = 1; i <= n; i++){
		cin >> a[i];
	}
	for(int i = 1; i <= m; i++){
		cin >> b[i];
	}
	int flag = 0;
	function<void(int)> dfs = [&](int now)->void{
		if(flag) return ;
		if(now > n-m){
			if(flag) return ;
			deque<int> q;
			for(int i = 1; i <= n; i++){
				q.push_back(a[i]);
			}
			for(int i = 1; i <= n-m; i++){
				if(umy[i] == 1){
					int r = q.front();
					q.pop_front();
					r ^= q.front();
					q.pop_front();
					q.push_back(r);
				}
				else {
					int l = q.back();
					q.pop_back();
					l ^= q.back();
					q.pop_back();
					q.push_front(l);
				}
			}
			for(int i = 1; i <= m; i++){
				if(b[i] != q.front()){
					return ;
				}
				q.pop_front();
			}
			cout << "Yes\n";
			for(int i = 1; i <= n-m; i++){
				cout << umy[i] << " ";
			}
			cout << "\n";
			flag = 1;
			return ;
		}
		if(flag) return ;
		umy[now] = 1;
		dfs(now+1);
		if(flag) return ;
		umy[now] = 2;
		dfs(now+1);
		if(flag) return ;
	};
	dfs(1);
	if(!flag){
		cout << "No\n";
	}
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	int C, T;
	cin >> C >> T;
	while(T--){
		solve();
	}
	
	return 0;
}






