#include<bits/stdc++.h>
using namespace std;
const int MAXN = 2020 , INF = 0x3f3f3f3f;
int c , T;
int n , k;
string s;
namespace brute{
	int check(int len){ //检查是否存在长度为len的摩卡串
		int sta = (1 << len) - 1;
		string tmp;
		for(int i = 0 ; i <= sta ; i++){
			tmp.clear();
			for(int j = 1 ; j <= len ; j++) tmp += ((i >> (j - 1)) & 1) + '0';
			if(tmp.find(s) < tmp.size()){
				int cnt = 0;
				for(int l = 0 ; l < tmp.size() ; l++) for(int nowlen = 1 ; l + nowlen - 1 < tmp.size() ; nowlen++) cnt += (tmp.substr(l , nowlen) < s);
				if(cnt == k) return i;
			}
		}
		return -1;
	}
	void solve(){
		while(T--){
			cin >> n >> k;
			cin >> s;
			bool flag = 0;
			int res = -1;
			for(int i = n ; i <= 15 ; i++){
				res = check(i);
				if(res != -1){
					flag = 1;
					for(int j = 1 ; j <= i ; j++) cout << ((res >> (j - 1)) & 1);
					cout << '\n';
					break;
				}
			}
			if(!flag) cout << "Impossible\n";
		}
		return;
	}
}
namespace sub0{
	string tmp;
	int dp[MAXN][MAXN];
	tuple <int , int , int> lst[MAXN][MAXN]; //dp[i][j]将k消耗到剩下i，上一次放1是放在j格之前时(代表当前位置连续着有j个0)，要放的最少的个数
	int check(string tx , string ty){
		if(tx.find(ty) < tx.size()){
			int cnt = 0;
			for(int l = 0 ; l < tx.size() ; l++){
				for(int nowlen = 1 ; l + nowlen - 1 < tx.size() ; nowlen++){
					cnt += (tx.substr(l , nowlen) < ty);
					// if(tx.substr(l , nowlen) < ty && cnt > 1985) cout << l << ' ' << nowlen << ' ' << tx.substr(l , nowlen) << ' ' << tx[l] << '\n';
				}
			}
			return cnt;
		}
		return -1;
	}
	void solve(){
		cout.flush();
		while(T--){
			cin >> n >> k;
			cin >> s;
			if((n + 1) * n / 2 - 1 > k){
				cout << "Impossible\n";
				continue;
			}
			k -= ((n + 1) * n / 2 - 1); //k为还需要收获的个数
			for(int i = k ; i >= 0 ; i--) for(int j = 1 ; j <= n - 1 ; j++) dp[i][j] = INF , lst[i][j] = {0 , 0 , 0};
			dp[k][n - 1] = 0;

			for(int i = k ; i > 0 ; i--){
				for(int j = 1 ; j <= n - 1 ; j++){
					if(i - min(j + 1 , n - 1) >= 0){
						if(dp[i - min(j + 1 , n - 1)][min(j + 1 , n - 1)] > dp[i][j] + 1){
							dp[i - min(j + 1 , n - 1)][min(j + 1 , n - 1)] = dp[i][j] + 1;
							lst[i - min(j + 1 , n - 1)][min(j + 1 , n - 1)] = {i , j , 0};
						}
					}
					if(dp[i - 1][1] > dp[i][j] + 2){
						dp[i - 1][1] = dp[i][j] + 2;
						lst[i - 1][1] = {i , j , 1};
					}
				}
			}
			pair <int , int> res = {INF , 0};
			for(int i = 1 ; i <= n - 1 ; i++) res = min(res , {dp[0][i] , i});
			tmp.clear();

			int nowi = 0 , nowj = res.second;
			while(lst[nowi][nowj] != make_tuple(0 , 0 , 0)){
				int tmpi = get <0> (lst[nowi][nowj]) , tmpj = get <1> (lst[nowi][nowj]);
				if(get <2> (lst[nowi][nowj]) == 0) tmp += "0";
				else tmp += "01";
				nowi = tmpi , nowj = tmpj;
			}
			reverse(tmp.begin() , tmp.end());
			tmp = s + tmp;
			cout << tmp << '\n';
		}
		return;
	}
}
int main(){
	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	cin.tie(0) , cout.tie(0) , ios::sync_with_stdio(false);
	cin >> c >> T;
	if(c >= 1 && c <= 3){
		brute::solve();
		cout.flush();
		return 0;
	}
	if(c >= 4 && c <= 6){
		sub0::solve();
		cout.flush();
		return 0;
	}
	return 0;
}
/*
cd ./work/string
g++ string.cpp -std=gnu++14 -O2 -static -o string
./string
*/