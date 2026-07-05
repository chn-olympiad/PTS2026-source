#include<bits/stdc++.h>
using namespace std;
const int kMaxN = 5005,mod = 998244353;
int a[kMaxN],b[kMaxN];
int c[kMaxN],ans[kMaxN];
int l,r;
int n,m;
bool u = 0;
void dfs(int x){
	if(u) return;
	if(x == n - m+1){
		l = n+1,r=n+n;
		for(int i = 1;i <= n;i++){
			c[i+n] = a[i];
		}
		for(int i = 1;i < x;i++){
			if(ans[i] == 1){
				c[++r] = c[l++]^c[l++];
			}else{
				c[--l] = c[r--]^c[r--];
			}
		}
		bool check = 1;
		for(int i = l;i <= r;i++){
			if(c[i] != b[i-l+1]){
				check = 0;
			}
		}
		if(check == 1){
			u = 1;
			cout << "Yes\n";
			for(int i = 1;i < x;i++){
				cout << ans[i] << " ";
			}
			cout << '\n';
		}
		return;
	}
	ans[x] = 1;
	dfs(x+1);
	ans[x] = 2;
	dfs(x+1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,t;
	cin >> id >> t;
	while(t--){
		u = 1;
		cin >> n >> m;
		int sum = 0;
		u = 0;
		for(int i = 1;i <= n;i++){
			cin >> a[i];
			sum ^= a[i];
		}
		for(int i = 1;i <= m;i++){
			cin >> b[i];
		}
		if(m == 1){
			if(b[1] == sum){
				cout <<"Yes\n";
				for(int i = 1;i <= n-m;i++){
					cout << 1 << " ";
				}
				cout << '\n';
			}else{
				cout <<"No\n";
			}
		}else{
			dfs(1);
			if(u == 0){
				cout << "No\n";
			}
		}
		
	}
}

