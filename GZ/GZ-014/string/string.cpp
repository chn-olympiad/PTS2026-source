//GZ-014 贵阳市南明区李端棻中学 姜铭灿 
#include <iostream>
#include <cstring>
#include <cstdio>
#include <queue>
#include <map>
using namespace std;
typedef unsigned long long ULL;
const int MAXN = 2e2 + 5;
const ULL P = 1333331;
int C, T, n, k;
long long ans;
string s;
int check(string t){
	int m = t.size(), cnt = 0;
	for(int l = 0; l < m; l++){
		string tmp = "";
		for(int r = l; r < m; r++) tmp += t[r], cnt += tmp < s;
	}
	return (cnt > k ? 1 : (cnt == k ? 0 : -1));
}

int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> C >> T;
	while(T--){
		cin >> n >> k;
		cin >> s;
			string ans = "";
			queue <string> que;
			que.push(s);
			map <string, bool> vis;
			while(!que.empty()){
				string u = que.front();
				que.pop();
				if(vis[u]) continue;
				vis[u] = 1;
				int st = check(u);
				if(!st){
					ans = u;
					break;
				}
				if(st < 0 && u.size() < 16)
					que.push(u + "0"), que.push(u + "1"), que.push("0" + u), que.push("1" + u);
			}
			if(ans.empty()) cout << "Impossible\n";
			else cout << ans << "\n";
	}
	return 0;
}
