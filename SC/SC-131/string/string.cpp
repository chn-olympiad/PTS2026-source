#include<bits/stdc++.h>
//#undef STDIO
const int N = 210;
int c, t, n, k;
char ss[N];
std::string s;
namespace bf{
	std::string t, ans;
	bool flg;
	bool check(){
		if(t.find(s) == t.npos) return false;
		int cnt = 0;
		for(int l = 0; l < (int)t.size(); l++){
			for(int r = l; r < (int)t.size(); r++){
				if(t.substr(l, r - l + 1) < s) cnt++;
			}
		}
		return cnt == k;
	}
	void dfs(int i){
		if(i > 15){
			return;
		}
		if(check()){
			if(flg || t.size() < ans.size()) ans = t;
			flg = false;
			return;
		}
		t += '0';
		dfs(i + 1);
		t.pop_back();
		t += '1';
		dfs(i + 1);
		t.pop_back();
	}
	void solve(){
		t = "";
		ans = "";
		flg = true;
		dfs(1);
		if(!flg) printf("%s\n", ans.data());
		else printf("Impossible\n");
	}
}
int main(){
#ifndef STDIO
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
#endif
	scanf("%d%d", &c, &t);
	while(t--){
		scanf("%d%d%s", &n, &k, ss);
		s = ss;
//		printf("%d, %d:\n", n, k);
		bf::solve();
	}
	fflush(stdout);
	fclose(stdin);
	fclose(stdout);
	return 0;
}