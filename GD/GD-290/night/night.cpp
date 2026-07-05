#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int maxn = 255;
const int inf = 1e9 + 7;
int a[maxn], b[maxn], n, m, sum[maxn];
bool vis[maxn], ans, d[maxn];
vector<int> gg;
void dfs(int x){
	if(ans) return ;
	if(x == 0){
		deque<int> p;
		while(!p.empty()) p.pop_front();
		for(int i = 1;i <= n;i++) p.push_back(a[i]);
		for(int i = 1;i <= n - m;i++){
			if(vis[i]){
				int x = p.back();
				p.pop_back();
				int y = p.back();
				p.pop_back();
				p.push_front(x ^ y);
			}else{
				int x = p.front();
				p.pop_front();
				int y = p.front();
				p.pop_front();
				p.push_back(x ^ y);
			}
		}
		bool k = 1;
		for(int i = 1;i <= m;i++){
			if(p.front() != b[i]){
				k = 0;
				break;
			}
			p.pop_front();
		}
		if(k){
			ans = 1;
			for(int i = 1;i <= n - m;i++) d[i] = vis[i];
		} 
		return ;
	}
	vis[x] = 1;
	dfs(x - 1);
	vis[x] = 0;
	dfs(x - 1);
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	int id, t;
	cin >> id >> t;
	while(t--){
		cin >> n >> m;
		for(int i = 1;i <= n;i++) cin >> a[i];
		for(int i = 1;i <= m;i++) cin >> b[i];
		if(m == 1){
			int p = 0;
			for(int i = 1;i <= n;i++) p ^= a[i];
			if(p == b[1]){
				cout << "Yes" << endl; 
				for(int i = 1;i < n;i++) cout << 1 << ' ';
				cout << endl;
			}else cout << "No" << endl;
		}else if(n - m <= 16){
			ans = 0;
			dfs(n - m);
			if(ans == 0) cout << "No" << endl;
			else{
				cout << "Yes" << endl;
				for(int i = 1;i <= n - m;i++) cout << d[i] + 1 << ' ';
				cout << endl;
			}
		}else if(m == 2){
			for(int i = 1;i <= n;i++) sum[i] = sum[i - 1] ^ a[i];
			for(int i = 1;i <= n;i++){
				for(int j = i;j <= n;j++){
					int x = sum[j] ^ sum[i - 1];
					int y = sum[n] ^ x;
					if((x == b[2] && y == b[1]) || (x == b[1] && y == b[2])){
//						cout << i << ' ' << j << endl;
						ans = 1;
						break;
					}
				}
				if(ans) break;
			}
			if(ans == 0) cout << "No" << endl;
			else cout << "Yes" << endl;
		}
	}
	return 0;
}

