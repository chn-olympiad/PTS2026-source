#include<bits/stdc++.h>
using namespace std;
const int kMaxN = 5005,mod = 998244353;
int len,n,m;
string a;
string s;
string ans;
int sum[kMaxN],pre[kMaxN],ppre[kMaxN];
int dp[kMaxN];
void dfs(int x){
	//cout << x << '\n';
	if(x == len){
		int sum1 = 0,sum2 = 0;
		for(int i = 0;i < len;i++){
			int u = 0;
			for(int j = i,k = 0;j < len;k++,j++){
				if(!u){
					if(k < a.size()){
						if(s[j] < a[k]){
							u = 1;
						}else if(s[j] > a[k]){
							u = 2;
						}
					}
				}
				if(u == 1){
					sum1++;
				}else if(u == 0){
					if(k + 1 == a.size()){
						sum2++;
					}else if(k < a.size()){
						sum1++;
					}
				}
			}
		}
		//cout << s << " " << sum1 << " " << sum2 << '\n';
		if(sum2&&sum1 == m){
			ans = s;
		}
		return;
	}
	s[x] = '1';
	dfs(x+1);
	s[x] = '0';
	dfs(x+1);
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,t;
	cin >> id >> t;
	while(t--){
		cin >> n >> m >> a;
		ans = "Impossible";
		if(id <= 3){
			s ="";
			for(len = 1;len <= 15;len++){
				s   += " ";
				dfs(0);
				if(ans[0]!='I'){
					break;
				}
			}
			cout << ans << '\n';
		}else if(id <= 6){
			if(a.size() == 1){
				if(m == 0){
					ans = "0";
				}
				cout << ans << '\n';
				continue;
			}
			for(int i = 0;i <= m;i++){
				dp[i] = 1e9;
				pre[i] = -1;
			}
			for(int i = 1;i <= 2*m;i++){
				sum[i] = 0;
				for(int j = 1;j <= i&&j < n;j++){
					sum[i] += (i-j+1); 
				}
				if(i >= n&&sum[i] <= m){
					dp[sum[i]] = min(dp[sum[i]],i);
				//	cout << sum[i] <<":::" << dp[sum[i]] << '\n';
				}
				//if(sum[i] <= m){
				//	cout << i << " " << sum[i] << '\n';
				//}
			}
			for(int i = 0;i <= m;i++){
				if(dp[i] != 1e9){
					for(int j = 1;j <= m;j++){
						if(i + sum[j] <= m){
							if(dp[i + sum[j]] > dp[i] + j+1){
								pre[i+ sum[j]] = i;
							}
							dp[i+sum[j]]  = min(dp[i+sum[j]],dp[i] + j+1);
						}
					}
				//	cout << i << ":" << dp[i] << '\n';
				}
			}
			//cout << "Fiohio" << dp[m] << '\n';
			if(dp[m] >= 1e9){
				cout << ans << '\n';
				continue;
			}
			ans = "";
			int p = m;
			while(1){
				//cout << p << "===" << pre[p] << '\n';
				if(pre[p] == -1){
					for(int i = 1;i <= m;i++){
						if(sum[i] == p){
							for(int j = 1;j <= i;j++){
								ans += '0';
							}
							break;
						}
					}
					break;
				}
				for(int i = 1;i <= m;i++){
					if(sum[i] == p-pre[p]){
						for(int j = 1;j <= i;j++){
							ans += '0';
						}
						ans += '1';
						break;
					}
				}
				p = pre[p];
			}
			cout << ans << '\n';
		}else if(id <= 9){
			for(int i = 0;i <= 1e3;i++){
				if((i+n) * (i+n+1)/2 - 1 >= m && m >= (i+n) * (i+n+1)/2 - 1 - i){
					ans ="";
					int p = (i+n) * (i+n+1)/2 - 1 - m;
					for(int j = 1;j <= i -p;j++){
						ans += '0';
					}
					for(int j = 1;j <= n;j++){
						ans += '1';
					}
					for(int j = 1;j <= p;j++){
						ans += '0';
					}
					break;
				} 
			}
			cout << ans << '\n';
		}
	}
}
