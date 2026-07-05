#include <bits/stdc++.h>
using namespace std;
int c , T, n , k;
bool fl = false , ext = false;
string s , t = "";
int chk(int len){
	for(int i = 0 ; i < len - n + 1 ; ++i){
		string tt = t.substr(i , n);
		if(tt == s)
			fl = true;
	}
	if(!fl) return -1;
	int cnt = 0;
	for(int i = 1 ; i <= t.size() ; ++i){
		for(int j = 0 ; j < t.size() - i + 1 ; ++j){
			string tmp = "";
			for(int k = 0 ; k < i ; ++k)
				tmp += t[j + k];
			if(tmp < s) cnt++;
		}
	}
	return cnt;
}
void dfs(int dep , int len){
	if(ext) return;
	if(dep == len){
		fl = false;
		int cnt = chk(len);
		if(cnt == k){
			cout << t << '\n';
			ext = true;
		}
		return;
	}
	if(t.size() <= dep) t += '0';
	else t[dep] = '0';
	dfs(dep + 1 , len);
	
	if(t.size() <= dep) t += '1';
	else t[dep] = '1';
	dfs(dep + 1 , len);
}

int main(){
	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> c >> T;
	while(T--){
		cin >> n >> k >> s;
		if(c >= 0 && c <= 3){
			for(int i = n ; i <= 15 && ext == false; ++i){
				t = "";
				dfs(0 , i);
			}
			if(ext == false) cout << "Impossible\n";
			ext = fl = false;
		}else{
			cout << "Impossible\n";
		}
	}
	return 0;
}
