#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;

int c, t, n, m;
int a[255], b[255], q[255];

void solve1(){
	for(int i = 0; i < (1 << (n - m)); i++){
		deque<int> dq;
		for(int i = 1; i <= n; i++){
			dq.push_back(a[i]);
		}
		for(int j = 0; j < n - m; j++){
			if((i >> j) & 1){
				int x = dq.front(); dq.pop_front();
				int y = dq.front(); dq.pop_front();
				dq.push_back(x ^ y);
			}else{
				int x = dq.back(); dq.pop_back();
				int y = dq.back(); dq.pop_back();
				dq.push_front(x ^ y); 
			}
		}
		bool ok = true;
		for(int j = 1; j <= m && ok; j++){
			if(dq[j - 1] != b[j]) ok = false;
		}
		if(ok){
			cout << "Yes" << endl;
			for(int j = 0; j < n - m; j++){
				if((i >> j) & 1){
					cout << 1 << " ";
				}else{
					cout << 2 << " "; 
				}
			}
			cout << endl;
			return;
		}
	} 
	cout << "No" << endl;
}

void solve2(){
	int sum = 0;
	for(int i = 1; i <= n; i++){
		sum ^= a[i];
	}
	if(sum == b[1]){
		cout << "Yes" << endl;
		for(int i = 1; i < n; i++){
			cout << 1 << " ";
		}
		cout << endl;
	}else{
		cout << "No" << endl;
	}
}

void solve3(){
	for(int i = 1; i <= n; i++){
		q[i] = q[i - 1] ^ a[i];
	}	
	for(int i = 1; i < n; i++){
		if(q[i] == b[2] && (q[n] ^ q[i]) == b[1]){
			cout << "Yes" << endl;
			for(int j = 1; j <= n - 2; j++){
				cout << 1 << " ";
			}
			cout << endl;
			return;
		}
	}
	cout << "No" << endl;
}

void solve(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++){
		cin >> a[i];
	}
	for(int i = 1; i <= m; i++){
		cin >> b[i];
	}
	if(c == 0 || (c >= 1 && c <= 2)){
		solve1();
	}else if(c == 3){
		solve2();
	}else if(c >= 5 && c <= 6){
		solve3();
	}
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> c >> t;
	while(t--) solve();
	return 0;
}
