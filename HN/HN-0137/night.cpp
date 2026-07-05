#include<bits/stdc++.h>

using namespace std;

const int N = 255;

int n, m, a[N], b[N], c[N], t, h, flag, cnt, suma, sumb, wyt, sum, opt, cc;
vector<pair<int, int>>e;

void Solve(){
	suma = sumb = cnt = 0;
	cin >> n >> m;
	for(int i = 1; i <= n; ++i){
		cin >> a[i];
		suma ^= a[i];
	}
	for(int i = 1; i <= m; ++i){
		cin >> b[i];
		sumb ^= b[i];
	}
	e.clear();
	if(suma != sumb){
		cout << "No\n";
		return ;
	}
	if(m == 1){
		cout << "Yes\n";
		for(int j = 1; j < n; j++)cout << "1 ";
		return ;
	}
	if(n - m <= 16){
		for(int j = 0; j < (1 << (n - m)); j++){
			h = n, t = n - 1;
			for(int k = 1; k <= n; ++k){
				c[++t] = a[k];
			}
			for(int p = 0; p < n - m; p++){
				if(j & (1 << p)){
					int x = (c[t] ^ c[t - 1]);
					t -= 2;
					c[--h] = x;
				}
				else{
					int x = (c[h] ^ c[h + 1]);
					h += 2;
					c[++t] = x;
				}
			}
			flag = 1;
			for(int k = 1; k <= m; k++){
				flag &= (b[k] == c[h + k - 1]);
			}
			if(flag){
				cout << "Yes\n";
				for(int p = 0; p < n - m; p++){
					cout << bool(j & (1 << p)) + 1 << ' ';
				}
				cout << '\n';
				return ;
			}
		}
		cout << "No\n";
		return ;
	}
	wyt = 3;
	for(; wyt <= n && wyt <= m && a[wyt] == b[wyt]; wyt++);
	sum = 0, cc = 0, opt = m;
	for(int i = n; i >= wyt && opt >= wyt; i--){
		sum ^= a[i];
		cc++;
		if(sum == b[opt] && cc % 3 == 1 && cc > 1){
			e.push_back({i, i + cc - 1});
			sum = 0, cc = 0;
			opt--;
		}
	}
	if(opt >= wyt || cc % 3){
		cout << "No\n";
		return ;
	}
	auto x = e.back();
	int l = x.first, r = x.second;
	e.pop_back();
	e.push_back({l - cc + 1, r});
	cout << "Yes\n";
	for(auto x : e){
		int l = x.first, r = x.second;
		for(; l + 3 < r; r -= 3)cout << "2 2 1 ";
		cout << "2 2 ";
	}
	for(int i = 1; i <= (int)(e.size()); i++)cout << "1 ";
	cout << '\n';
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int opt, T;
	cin >> opt >> T;
	for(; T--; Solve());
	return 0;
}
