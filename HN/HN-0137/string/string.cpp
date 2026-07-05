#include<bits/stdc++.h>

using namespace std;

const int N = 3005;

struct node{
	int a, b, c;
};

node pre[N][N];
int flag, cnt, n, k, opt, T, dp[N][N], id;
string o, s;

void Check(string p){
	flag = 0;
	cnt = 0;
	for(int i = 0; i < (int)p.size(); i++){
		string okk;
		for(int j = i; j < (int)p.size(); j++){
			okk += p[j];
			cnt += (okk < s);
			flag |= (okk == s);
		}
	}
	if(flag && cnt == k){
		if(o.size() == 0 || o.size() > p.size())o = p;
	}
}

void dfs(string s){
	if(s.size() > 15)return ;
	Check(s);
	dfs(s + '0');
	dfs(s + '1');
}

void Find1(int x, int y){
	if(x == 0 && y == 0)return ;
	Find1(pre[x][y].a, pre[x][y].b);
	cout << pre[x][y].c;
}

void Solve(){
	cin >> n >> k;
	cin >> s;
	o = "";
	int flag1 = 1, flag2 = 1;
	for(auto c : s){
		flag1 &= (c == '0');
		flag2 &= (c == '1');
	}
	if(n <= 15){
		dfs("");
		if(!o.size())cout << "Impossible\n";
		else cout << o << '\n';
		return ;
	}
	if(flag1){
		if(n * (n + 1) / 2 - 1 > k){
			cout << "Impossible\n";
			return ;
		}
		for(int i = 0; i <= k; ++i){
			for(int j = 0; j <= k; ++j){
				dp[i][j] = (int)1e9;
			}
		}
		dp[0][1] = 1;
		for(int i = 0; i <= k; ++i){
			for(int j = i; j <= k; ++j){
				if(dp[i][1] > dp[i][j] + 1){
					pre[i][1] = {i, j, 1};
				}
				dp[i][1] = min(dp[i][j] + 1, dp[i][1]);
				if(i + min(n - 1, j) <= k){
					if(dp[i + min(n - 1, j)][j + 1] > dp[i][j] + 1){
						pre[i + min(n - 1, j)][j + 1] = {i, j, 0};
					}
					dp[i + min(n - 1, j)][j + 1] = min(dp[i + min(n - 1, j)][j + 1], dp[i][j] + 1);
				}
			}
		}
		id = -1;
		for(int j = 0; j <= k; ++j){
			if(id == -1 || dp[k - (n * (n + 1) / 2 - 1)][j] < dp[k - (n * (n + 1) / 2 - 1)][id])id = j;
		}
		if(dp[k - (n * (n + 1) / 2 - 1)][id] == (int)1e9){
			cout << "Impossible\n";
			return ;
		}
		Find1(k, id);
		cout << s << '\n';
		return ;
	}
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	for(cin >> opt >> T; T--; Solve());
	return 0;
}
