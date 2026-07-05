#include <iostream>
#include <cstdio>
#define lowbit(x) (x & (-x))
#define fi first
#define se second
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int inf = 0x3f3f3f3f;
const int N = 755;
bool Begin;
int id, t, n, m;
int a[N], b[N], c[N];
void solve(){
	cin >> n >> m;
	for(int i = 1; i <= n; i++) cin >> a[i];
	for(int i = 1; i <= m; i++) cin >> b[i];
	if(id <= 2){
		for(int i = 0; i < (1 << (n - m)); i++){
			int l = n + 1, r = n * 2;
			for(int j = l; j <= r; j++) c[j] = a[j - l + 1];
			for(int j = 0; j < n - m; j++){
				if(i & (1 << j)) c[l + 1] ^= c[l], l++, c[++r] = c[l], l++;
				else c[r - 1] ^= c[r], r--, c[--l] = c[r], r--;
			}
			bool tag = false;
			for(int j = 1; j <= m; j++)
				tag |= (b[j] != c[l + j - 1]);
			if(!tag){
				cout << "Yes\n";
				for(int j = 0; j < (n - m); j++)
					if(i & (1 << j)) cout << "1 ";
					else cout << "2 ";
				cout << "\n";
				return ;
			}
		}
		cout << "No\n";
		return ;
	}else{
		int sum1 = 0, sum2 = 0;
		for(int i = 1; i <= n; i++) sum1 ^= a[i];
		for(int i = 1; i <= m; i++) sum2 ^= b[i];
		if(sum1 != sum2) cout << "No\n";
		else{
			cout << "Yes\n";
			for(int i = 1; i <= n - m; i++) cout << "1 ";
			cout << "\n";
		}
	}
}
bool End;
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> id >> t;
	while(t--){
		solve();
	}
	//cerr << abs(&Begin - &End) / 1024 / 1024 * 4 << " ";
	return 0;
}
