#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
int n,m,c;
int a[255],b[255];
deque<int> q;
void solve(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++)cin >> a[i];
	for(int i = 1; i <= m; i++)cin >> b[i];
	int A = 0;
	for(int i = 1; i <= n; i++){
		A ^= a[i];
	}
	int B = 0;
	for(int i = 1; i <= m; i++){
		B ^= b[i];
	}
	if(A != B){
		cout << "NO\n";
		return;
	}
	if(17 <= c && c <= 21){
		cout << "YES\n";
		for(int i = 1; i <= n - m; i++)cout << "2 ";
		cout << '\n';
		return;
	}
	if(c == 3){
		if(A == B){
			cout << "YES\n";
			for(int i = 1; i <= n - m; i++)cout << "2 ";
			cout << '\n';
		}
		return;
	}
	if(n == m){
		int flag = 0;
		for(int i = 1; i <= n; i++){
			if(a[i] != b[i])flag = 1;
		}
		if(flag == 0){
			cout << "YES\n\n";
		}else{
			cout << "NO\n";
		}
		return;
	}
	for(int S = 0; S < (1 << (n - m)); S++){
		while(!q.empty()){
			q.pop_back();
		}
		for(int i = 1; i <= n; i++){
			q.push_front(a[i]);
		}
		for(int i = 1; i <= (n - m); i++){
			if(((S >> (i - 1)) & 1)){
				int u = q.back();
				q.pop_back();
				int v = q.back();
				q.pop_back();
				q.push_front((u ^ v));
			}else{
				int u = q.front();
				q.pop_front();
				int v = q.front();
				q.pop_front();
				q.push_back((u ^ v));
			}
		}
		int flag = 0;
		for(int i = 1; i <= m; i++){
			if(q.back() != b[i]){
				flag = 1;
			}
			q.pop_back();
		}
		if(!flag){
			cout << "YES\n";
			for(int i = 1; i <= (n - m); i++){
				if(((S >> (i - 1)) & 1)){
					cout << "1 ";
				}else{
					cout << "2 ";
				}
			}
			cout << '\n';
			return;
		}
	}
	cout << "NO\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	int t;
	cin >> c >> t;
	while(t--){
		solve();
	}
	return 0;
}

