#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,k,testid,T;
string s,Ans;
char c[500006];
bool cmp(string s,string t){
	int p = 0;
	int slen = s.length();
	int tlen = t.length();
	for(int i = 0;i < min(slen,tlen); i++){
		if(s[i] > t[i]){
			p = 2;
			break;
		}else if(s[i] < t[i]){
			p = 1;
			break;
		}
	}
	if(!p){
		return slen >= tlen;
	}else if(p == 1) return 0;
	else return 1;
}
void dfs(int x,int up){
	if(x == up+1){
		int ans = 0;
		bool q = 0;
		for(int i = 1;i <= up; i++){
			string t = "";
			for(int j = i;j <= up; j++){
				t += c[j];
				if(!cmp(t,s))
					ans++;
				if(j-i+1 == (int)s.length()&&s == t)
					q = 1;
			}
		}
		if(ans == k&&q&&Ans.size() == 0){
			for(int j = 1;j <= up; j++)
				Ans += c[j];
		}
		return ;
	}
	c[x] = '0';
	dfs(x+1,up);
	c[x] = '1';
	dfs(x+1,up);
}
void solve(){
	Ans = "";
	for(int i = 1;i <= 50000; i++)
		c[i] = c[0]; 
	cin >> n >> k >> s;
	if(testid <= 3){
		for(int i = s.length();i <= 15; i++){
			dfs(1,i);
			if(Ans.size()) break;
		}
		if(Ans.size() == 0) cout << "Impossible" << endl;
		else cout << Ans << endl;
	}else if(testid <= 6){
		bool u = 1,e = 0;
		int slen = s.length();
		while(k > 0){
			if(!u) Ans += "1"; 
			u = 0;
			for(int i = 1;; i++){
				if(k >= min(i,slen-1)){
					Ans += "0";
					k -= min(i,slen-1);
				}else break;
				if(i >= slen) e = 1;
			}
		}
		if(e) cout << Ans << endl;
		else cout << "Impossible" << endl;
	}
}
main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> testid >> T;
	while(T--)
		solve();
	return 0;
}
