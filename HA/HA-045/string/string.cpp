#include<iostream>
using namespace std;

const int MAXN = 505;
int c, T;
int n, k;
int C[MAXN][MAXN];
string s, ans, pw[MAXN];

bool dfs(int pos, string t){
//	cout << pos << ' ' << t << '\n';
	int sz = t.size();
	if(pos >= n){
//		cout << "hhh\n";
		int cnt = 0, flag = 0;
		for(int i = 1;i + n - 1 < sz;i ++){
			int j = i + n - 1;
//			cout << i << ' ' << j << '\n';
			string cnt = "";
			for(int k = i;k <= j;k ++) cnt += t[k];
//			cout << cnt << '\n';
			if(cnt == s){
//				cout << "oh\n";
				flag = 1;
				break;
			}
		}
		if(flag){
			int res = 0;
			for(int i = 1;i < sz;i ++){
				for(int j = i;j < sz;j ++){
					string cnt = "";
					for(int k = i;k <= j;k ++){
						cnt += t[k];
					}
					if(cnt < s) res ++;
				}
			}
			if(res == k){
//				cout << "oh\n";
//				cout << t << '\n';
				ans = t;
				return true;
			}
		}
	}
	if(pos == 15) return false;
	int a = 0;
	a |= dfs(pos + 1, t + "1");
	a |= dfs(pos + 1, t + "0");
	return a;
}

void solve1(){
	if(dfs(1, " ")){
		for(char x : ans){
			if(x == ' ') continue;
			cout << x;
		}
		cout << '\n';
	}
	else{
		cout << "Impossible\n";
	}
}

void init1(){
	pw[0] = "";
	for(int i = 1;i <= 500;i ++){
		pw[i] = pw[i - 1] + "0";
	}
	int f = 0;
	for(int i = 1;i <= 500;i ++){
		f += i;
		C[i][i + 1] = f;
		int w = 1;
		for(int j = i, re = 2;j >= 1;re ++, j --){
			C[i][j] = f - w;
			w += re;
		}
		for(int j = i + 2;j <= 500;j ++){
			C[i][j] = f;
		}
	}
//	for(int i = 1;i <= 500;i ++){
//		for(int j = 1;j <= 500; j++){
//			cout << C[i][j] << ' ';
//		}
//		cout << '\n';
//	}
}

void solve2(){
	int tag = k;
	string res = "";
	bool flag = 0;
	for(int i = 500;i >= 1;i --){
		for(int l = 30;l >= 1;l --){
			if(l * C[i][n] <= tag){
				if(i >= n) flag = 1;
				tag -= l * C[i][n];
				for(int j = 1;j <= l;j ++){
					res += pw[i];
					if(j != l) res += "1";
					else{
						if(tag) res += "1"; 
					}
				}
				break;
			}
		}
	}
	if(!tag && flag){
		cout << res << '\n';
	}
	else{
		cout << "Impossible\n";
	}
}

void solve3(){
//	int tag = k;
//	for(int i = 500;i >= 1;i --){
//		if(C[i][i + 1] <= tag){
//			
//		}
//	}
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin.tie(0) -> ios::sync_with_stdio(0);
	cin >> c >> T;
	while(T --){
		cin >> n >> k;
		cin >> s;
		if(c == 1 || c == 2 || c == 3){
			solve1(); 
		}
		else if(c == 4 || c == 5 || c == 6){
			init1();
			solve2();
		}
		else{
			solve3();
		}
	}
	return 0;
}
