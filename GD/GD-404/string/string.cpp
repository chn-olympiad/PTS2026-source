#include<bits/stdc++.h>
#define int long long
using namespace std;
int dp[2005];
vector<int> vec[2005];
int c , T , n , k , cnt;
string s , kp , ars;
bool fl;
bool cmp(string g){
	for(int i = 0 ; i < min(s.size() , g.size()) ; i++){
		if(s[i] < g[i]) return false;
		if(s[i] > g[i]) return true;
	}
	if(s.size() < g.size()) return false;
	if(s.size() > g.size()) return true;
	return false;
}
void dfs(int x){
	if(fl == true) return ;
	if(x >= cnt){
		int sum = 0;
		bool ppl = false;
		for(int i = 0 ; i < cnt ; i++){
			int j = i + s.size() - 1;
			if(j >= cnt) break;
			if(kp.substr(i , s.size()) == s){
				ppl = true;
				break;
			} 
		}
		if(ppl == false) return ;
		for(int i = 0 ; i < cnt ; i++){
			for(int j = i ; j < cnt ; j++){
				string lin = kp.substr(i , j - i + 1);
				sum += cmp(lin);
			}
		}
		if(sum == k){
			fl = true;
			ars = kp;
			return ;
		}
		return ;
	}
	if(fl == true) return ;
	kp[x] = '0';
	if(fl == true) return ;
	dfs(x + 1);
	if(fl == true) return ;
	kp[x] = '1';
	if(fl == true) return ;
	dfs(x + 1);
	if(fl == true) return ;
}
signed main(){
	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	ios::sync_with_stdio(false);
	cin.tie(0) , cout.tie(0);
	cin >> c >> T;
	if(c >= 1 && c <= 3){
		while(T--){
			cin >> n >> k >> s;
			for(int i = n ; i <= 15 ; i++){
				kp = s;
				for(int j = 1 ; j <= i - n ; j++) kp = kp + "0";
				cnt = i;
				fl = false;
				dfs(0); 
				if(fl == true){
					cout << ars;
					break;
				}
			}
			if(fl == false) cout << "Impossible";
			cout << "\n";
		}
		return 0;	
	}
	if(c >= 4 && c <= 6){
		while(T--){
			cin >> n >> k >> s;
			int ooo = (n + 2) * (n - 1) / 2;
			if(ooo > k){
				cout << "Impossible\n";
				continue;
			}
			for(int i = 0 ; i <= 2000 ; i++) vec[i].clear();
			memset(dp , 0x3f , sizeof dp);
			dp[0] = 0;
			for(int i = 1 ; i <= 3 * n ; i++){
				int qian = i , hou = max(1ll , i - n + 2);
				int sum = (qian + hou) * (qian - hou + 1) / 2;
				if(sum > 2000) break;
				dp[sum] = i + 1;
				vec[sum].push_back(i); 
			}
			for(int i = 0 ; i <= 2000 ; i++){
				for(int j = 1 ; j <= 3 * n ; j++){
					int qian = j , hou = max(1ll , j - n + 2);
					int sum = (qian + hou) * (qian - hou + 1) / 2;
					if(i + sum > 2000) break;
					if(dp[i] + j + 1 < dp[i + sum]){
						vec[i + sum].clear();
						for(auto k : vec[i]){
							vec[i + sum].push_back(k);
						}
						vec[i + sum].push_back(j);
					}
					dp[i + sum] = min(dp[i + sum] , dp[i] + j + 1);					
				}
			}
			int minx = 1e9 , id , p;
			for(int i = n ; i <= k ; i++){
				int qian = i , hou = max(1ll , i - n + 2);
				int sum = (qian + hou) * (qian - hou + 1) / 2;
				if(sum > k) break;
				if(dp[k - sum] > 1e8) continue;
				if(i + dp[k - sum] < minx){
					minx = i + dp[k - sum];
					id = i;
					p = sum;
				}
			}
			for(int i = 1 ; i <= id ; i++) cout << "0";
			for(auto i : vec[k - p]){
				cout << "1";
				for(int j = 1 ; j <= i ; j++) cout << "0";
			}
			cout << "\n";
		} 
		return 0;
	}
	if(c >= 7 && c <= 9){
		while(T--){
			cin >> n >> k >> s;
			bool flag = false;
			for(int i = n ; i <= k ; i++){
				int qian = i;
				int sum = (qian + 1) * qian / 2;
				if(sum < k) continue;
				if(sum == k){
					for(int j = 1 ; j <= i ; j++) cout << "0";
					flag = true;
					break;
				}	
				for(int j = n ; j <= k ; j++){
					int yu = sum - k;
					if(j - n == 0) yu--;
					else yu -= (j - n + 2) * (j - n + 1) / 2;
					if(yu % (j - n + 1) != 0) continue;
					int oo = yu / (j - n + 1);
					if(oo + j > i) continue;
					for(int k = 1 ; k <= i - oo - j ; k++) cout << "0";
					for(int k = 1 ; k <= j ; k++) cout << "1";
					for(int k = 1 ; k <= oo ; k++) cout << "0";
					flag = true;
					break;
				}
				if(flag == true) break;
			}
			if(flag == false) cout << "Impossible";
			cout << "\n";
		}
		return 0;
	}
	return 0;
}
