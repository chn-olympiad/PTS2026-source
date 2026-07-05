#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, t, n, m, a[250], b[250];
signed main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> c >> t;
	if (c == 3){
		while (t--){
			cin >> n >> m;
			int s=0;
			for (int i=1, a; i<=n; i++){
				cin >> a;
				s ^= a;
			}
			int b;
			cin >> b;
			if (s != b)
				cout << "No\n";
			else{
				cout << "Yes\n";
				for (int i=1; i<=n-m; i++)
					cout << 1 << ' ';
				cout << '\n';
			}
		}
	}
	else{
		while (t--){
			cin >> n >> m;
			for (int i=1; i<=n; i++)
				cin >> a[i];
			for (int i=1; i<=m; i++)
				cin >> b[i];
			deque<int> q;
			for (int i=0; i<(1<<n-m); i++){
				for (int j=1; j<=n; j++)
					q.push_back(a[j]);
				for (int j=1; j<=n-m; j++){
					if (i & (1 << j - 1)){
						int x=q.front();
						q.pop_front();
						int y=q.front();
						q.pop_front();
						q.push_back(x^y);
					}
					else{
						int x=q.back();
						q.pop_back();
						int y=q.back();
						q.pop_back();
						q.push_front(x^y);
					}
				}
				int f=1;
				for (int j=1; j<=m; j++){
					int x=q.front();
					q.pop_front();
					if (x != b[j])
						f = 0;
				}
				if (f){
					cout << "Yes\n";
					for (int j=1; j<=n-m; j++){
						if (i & (1 << j - 1))
							cout << 1 << ' ';
						else
							cout << 2 << ' ';
					}
					cout << '\n';
					goto end;
				}
			}
			cout << "No\n";
			end:;
		}
	}
}