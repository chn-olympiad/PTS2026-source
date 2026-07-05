#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 605,p = 300;
int c,T,n,m,a[N],b[N],ans[N],tot,ff,tmp[N];
void solve1(){
	int l = p + 1,r = p + n;
	while (n > m){
		--n;
		if (p - l + 1 == 2){
			ans[++tot] = 1;
			a[++r] = a[l] ^ a[l+1];
			l += 2;
		}else{
			ans[++tot] = 2;
			a[--l] = a[r] ^ a[r-1];
			r -= 2;
		}
	}
	bool flag = 1;
	for (int i = l,j = 1;i <= r;i++,j++){
		if (a[i] != b[j]) flag = 0;
//		if (T ==40)cout << a[i] << ' ' << b[j] << endl;
	}
	if (flag){
		cout << "Yes\n";
		for (int i = 1;i <= tot;i++){
			cout << ans[i] << ' ';
		}cout<< '\n';
	}else{
		cout << "No\n";
	}
}
int pp[N];
void dfs(int x){
	if (ff) return ;
	if (x > n - m){
		int l = p + 1,r = p + n;
		for (int i = l;i <= r;i++){
			tmp[i] = a[i];
		}
		for (int i = 1;i <= n - m;i++){
			if (pp[i] == 1){
				a[++r] = a[l] ^ a[l+1];
				l += 2;
			}else{
				a[--l] = a[r] ^ a[r-1];
				r -= 2;
			}
		}
		bool flag = 1;
		for (int i = l,j = 1;i <= r;i++,j++){
			if (a[i] != b[j]) flag = 0;
		}
		if (flag){
			ff = 1;
			cout << "Yes\n";
			for (int i = 1;i <= n - m;i++){
				cout << pp[i] << ' ';
			}cout<<'\n';
		}
		for (int i = p+1;i <= p+n;i++){
			a[i] = tmp[i];
		}
		return ;
	}
	pp[x] = 1;
	dfs(x + 1);
	pp[x] = 2;
	dfs(x + 1);
}
void solve(){
	ff = 0;
	dfs(1);
	if (!ff) cout << "No\n";
}
void solve2(){
	int res = 0;
	for (int i = p + 1;i <= p + n;i++){
		res ^= a[i];
	}
	if (res == b[1]){
		cout << "Yes\n";
		for (int i = 1;i <= n - m;i++){
			cout << 1 << ' ';
		}cout<< '\n';
	}else{
		cout << "No\n";
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin >> c >> T;
	while (T--){
		tot = 0;
		cin >> n >> m;
		for (int i = 1;i <= n;i++){
			cin >> a[i + p];
		}
		for (int i = 1;i <= m;i++){
			cin >> b[i];
		}
		if (c <= 2){
			solve();
			continue;
		}
		if (c == 3){
			solve2();
			continue;
		}
		if (7 <= c && c <= 11){
			solve1();
			continue;
		}
		cout << "No\n";
	}
	return 0;
}



