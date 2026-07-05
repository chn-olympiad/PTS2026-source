#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i,a,b) for(int i = a;i <= b;++i)
#define per(i,a,b) for(int i = b;i >= a;--i)
inline ll read(){
	ll x = 0,f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while('0' <= c && c <= '9')x = x * 10 + c - '0',c = getchar();
	return x * f;
}
void write(ll x){
	if(x < 0)x = -x;
	if(x > 9)write(x / 10);
	putchar(x % 10 + '0');
	return;
}
ll c,_,n,k,dp[3005],us[400],tp,qu;
pair<ll,ll> pre[3005];
string s,res = "Impossible";
ll num[20],m3[23];
void dfs(ll lim,ll pos){
	if(pos == lim + 1){
		tp = 0;
		rep(i,1,lim){
			ll nc = 0;
			// if(lim <= 6)cout << num[i];
			rep(j,i,lim){
				nc = nc * 3 + num[j];
				us[++tp] = nc * m3[lim - (j - i + 1)];
			}
		}
		// if(lim <= 6)cout << endl;
		// if(lim <= 6){
// 
			// rep(i,1,tp)cout << us[i] << " ";
			// cout << endl;
		// }
		sort(us + 1,us + tp + 1);
		ll poss = lower_bound(us + 1,us + tp + 1,qu) - us;
		if(us[poss] != qu)return;
		while(us[poss] == qu)--poss;
		// cout << poss << endl;
		if(poss == k){
			res = "";
			rep(i,1,lim)res += (num[i] + '0' - 1);
		}
		return;
	}
	num[pos] = 1;
	dfs(lim,pos + 1);
	num[pos] = 2;
	dfs(lim,pos + 1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c = read(),_ = read();
	m3[0] = 1;
	rep(i,1,20)m3[i] = m3[i - 1] * 3;
	while(_--){
		n = read(),k = read();
		cin >> s;
		if(4 <= c && c <= 6){
			if(k < (n + 1) * n / 2 - 1)puts("Impossible");
			else{
				rep(i,0,k)dp[i] = 998244353;
				dp[0] = 0;
				rep(i,1,k){
					ll cst;
					if(i < n)cst = (i + 1) * i / 2;
					else{
						cst = (i + i - n + 2) * (n - 1) / 2;
					}
					rep(j,0,k - cst){
						if(dp[j] + i + 1 < dp[cst + j])pre[cst + j] = make_pair(j,i),dp[cst + j] = dp[j] + i + 1;
					}
				}
				ll ps = k;
				while(ps){
					if(ps != k)putchar(49);
					rep(A,1,pre[ps].second)putchar(48);
					ps = pre[ps].first;
				}
				puts("");
			}
		}
		if(1 <= c && c <= 3){
			rep(i,1,15){
				qu = 0;
				rep(i,1,n)qu = qu * 3 + s[i - 1] - '0' + 1;
				if(i >= n)qu *= m3[i - n];
				// cout << qu << endl;
				dfs(i,1);
				if(res != "Impossible"){
					break;
				}
			}
			cout << res << endl;
			res = "Impossible";
		}
	}
	return 0;
}