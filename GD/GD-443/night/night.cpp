#include <bits/stdc++.h>
using namespace std;
int c, T;
int n, m, b[20];
bool flag;
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	cin >> c >> T;
	while(T--){
		flag = false;
		cin >> n >> m;
		deque<int> q;
		for(int i = 1, x; i <= n; i++){
			cin >> x;
			q.push_back(x);
		}
		for(int i = 1; i <= m; i++){
			cin >> b[i];
		}
		if(n == m){
			bool fl = true;
			for(int i = 1; i <= m; i++){
				if(q.front() != b[i]){
					cout << "NO" << endl;
					fl = false;
					break;
				}
			}
			if(fl){
				cout << "YES" << endl << endl;
			}
			continue;
		}
		for(int i = 0; i < (1<<(n-m)); i++){
			for(int j = 0; j < n-m; j++){
				if((i & (1<<j)) != 0){
					int x, y;
					x = q.front();
					q.pop_front();
					y = q.front();
					q.pop_front();
					q.push_back(x^y);
				}else{
					int x, y;
					x = q.back();
					q.pop_back();
					y = q.back();
					q.pop_back();
					q.push_front(x^y);
				}
			}
			bool fl = true;
			for(int i = 1; i <= m; i++){
				if(q.front() != b[i]){
					fl = false;
					break;
				}
			}
			if(fl){
				flag = true;
				cout << "YES" << endl;
				for(int i = 0; i < n-m; i++){
					if((i & (1<<j)) != 0){
						cout << 1 << " ";
					}else{
						cout << 2 << " ";
					}
				}
				break;
			}
		}
		if(!flag){
			cout << "NO" << endl;
		}
	}
	return 0;
}
