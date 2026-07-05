#include <bits/stdc++.h>
#define int long long
#define inf 2147483647
using namespace std;
int T = 1,c = 0;
string s;
string t;
int n,k;
int w[2020];
int v[2020];
int dp[2010][2];
int fx[2010][2],fy[2010][2],chs[2010][2];
bool b = false;
bool check(){
	int sum = 0,g = true;
	for(int i = 0;i < t.length();i++){
		string now = "";
		for(int j = i;j < t.length();j++){
			now = now + t[j];
			if(now < s){
				sum++;
			}
			if(now == s){
				g = false;
			}
		}
	}
	if(!g && sum == k){
		return 1;
	}else{
		return 0; 
	} 
}
void dfs(int x){
	if(b){
		return ;
	}
	if(x > 15){
		return ;
	}
	if(x >= n){
		if(check()){
			cout << t <<endl;
			b = true;
			return ;
		} 
	}
	t.push_back('0');
	dfs(x + 1);
	if(b){
		return ;
	}
	t.pop_back();
	t.push_back('1');
	dfs(x + 1);
	if(b){
		return ;
	}
	t.pop_back();
}
void solve1(){
    for(int i = 1;i <= 2000;i++){
    	if(i < n){
    		w[i] = i + 1;
    		v[i] = i * (i + 1) / 2;
		}else{
			w[i] = i + 1;
			v[i] = n * (n - 1) / 2;
			v[i] += (i - n + 1) * (n - 1);
		}
//		cout <<v[i] << " " << w[i] <<endl;
	}
	for(int i = 0;i <= k;i++){
		dp[i][0] = dp[i][1] = inf;
	}
	dp[0][0] = 0;
	fy[0][0] = -1;
	for(int i = 1;i <= 2000;i++){
		for(int j = v[i];j <= k;j++){
			if(i >= n && dp[j - v[i]][0] + w[i] < dp[j][1]){
				dp[j][1] = dp[j - v[i]][0] + w[i];
				fx[j][1] = j - v[i];
				fy[j][1] = 0;
				chs[j][1] = i;
			}
			if(dp[j - v[i]][0] + w[i] < dp[j][0]){
				dp[j][0] = dp[j - v[i]][0] + w[i];
				fx[j][0] = j - v[i];
				fy[j][0] = 0;
				chs[j][0] = i;
			}
			if(dp[j - v[i]][1] + w[i] < dp[j][1]){
				dp[j][1] = dp[j - v[i]][1] + w[i];
				fx[j][1] = j - v[i];
				fy[j][1] = 1;
				chs[j][1] = i;
			}
		}
	}
	int nowx = k,nowy = 1;
	if(dp[k][1] == inf){
		cout << "Impossible\n";
		return ;
	}
	string ans = "";
	while(nowy != -1){
//		cout << chs[nowx][nowy] <<endl;
		if(chs[nowx][nowy] != 0){
		    for(int i = 1;i <= chs[nowx][nowy];i++){
				ans += '0';
			}
			ans += '1';	
		}
		nowx = fx[nowx][nowy];
		nowy = fy[nowx][nowy];
//		cout <<nowx << " " << nowy <<endl;
	}
	ans.pop_back();
	cout <<ans << endl;
}
void solve(){
	cin >> n >> k;
	cin >> s;
	b = false;
	t = "";
	if(c <= 3){
		dfs(0);
		if(!b){
			cout <<"Impossible\n";
			return ;
		}
	}else if(c <= 6){
		solve1(); 
	}
} 
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> T;
	while(T--){
		solve();
	} 
	return 0;
}
