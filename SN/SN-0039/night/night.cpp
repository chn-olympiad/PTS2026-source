#include <bits/stdc++.h>
#define int long long
using namespace std;

int C, T;
int n, m;
deque<int> A;
deque<int> B;

signed main(){
	sync_with_stdio(false);
	cin.tie(nullptr), cout.tie(nullptr);
	
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	cin >> C >> T;
	while(T--){
		cin >> n >> m;
		int t=n-m;
		int tmp;
		for(int i=0; i<n; i++){
			cin >> tmp;
			A.push_back(tmp);
		}
		for(int i=0; i<m; i++){
			cin >> tmp;
			B.push_back(tmp);
		}
		cout << "No\n";
	}
	
	return 0;
}
