#include <bits/stdc++.h>
using namespace std;
int tks,t,n,v;
string s,mk;
void dfs(int i, int l, int r, int &cnt, int ln){
	if (cnt) return;
	if (i == ln){
		int ct = 0;
		for (int j = 0;j < mk.size();j++)
			for (int k = j;k < mk.size();k++)
				if (mk.substr(j,k - j + 1) < s) ct++;
		if (ct == v) cnt++,cout<<mk<<endl;
		return;
	}
	if (l <= i && i <= r){
		mk[i] = s[i - l];
		dfs(i + 1,l,r,cnt,ln);
	}
	else {
		mk[i] = '0';
		dfs(i + 1,l,r,cnt,ln);
		mk[i] = '1';
		dfs(i + 1,l,r,cnt,ln);
	}
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	scanf("%d%d", &tks, &t);
	while (t--){
		scanf("%d%d", &n, &v);
		cin>>s;
		int cnt = 0;
		for (int len = s.size();len <= 15;len++)
			for (int l = 0,r = s.size() - 1;r < len;l++,r++) mk.resize(len),dfs(0,l,r,cnt,len);
		if (cnt == 0) puts("Impossible");
	}
	return 0;
}