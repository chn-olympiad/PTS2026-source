#include<bits/stdc++.h>
using namespace std;
const int MAXN = 1e5 + 10;
int c;
int n , m;
vector <int> a[MAXN];
namespace song_fen{
	int deg[MAXN];
	bool check(int s , int t , int rtpos , int r){
		if(s == rtpos){
			if(t == rtpos) return 1;
			if(t != rtpos) return r > 1;
		}
		if(s != rtpos){
			if(t == s) return 1;
			if(t == rtpos) return r > 1;
			if(t != s && t != rtpos) return r > 2; 
		}
		return 0;
	}
	void solve(){
		cin >> n;
		for(int i = 1 ; i <= n - 1 ; i++){
			int u , v;
			cin >> u >> v;
			a[u].push_back(v);
			a[v].push_back(u);
			deg[u]++ , deg[v]++;
		}
		pair <int , int> pos = {0 , 0};
		for(int i = 1 ; i <= n ; i++) pos = max(pos , {deg[i] , i});
		int rtpos = pos.second;
		cin >> m;
		for(int i = 1 ; i <= m ; i++){
			int s , t , ox , oy , r;
			cin >> s >> t >> ox >> oy >> r;
			int ans = 0;
			vector <int> k1 , k2;
			k1.clear() , k2.clear();
			if(ox == 0) k1.push_back(s);
			if(ox == 1){
				k1.push_back(s);
				k1.push_back(t);
				if(s != rtpos && t != rtpos) k1.push_back(rtpos);
			}
			if(oy == 0) k2.push_back(t);
			if(oy == 1){
				k2.push_back(s);
				k2.push_back(t);
				if(s != rtpos && t != rtpos) k2.push_back(rtpos);
			}
			for(int i : k1) for(int j : k2) ans += check(i , j , rtpos , r);
			cout << ans << '\n';
		}
		return;
	}
}
int main(){
	freopen("industry.in" , "r" , stdin);
	freopen("industry.out" , "w" , stdout);
	cin.tie(0) , cout.tie(0) , ios::sync_with_stdio(false);
	cin >> c;
	if(c == 1){
		song_fen::solve();
		cout.flush();
		return 0;
	}
	return 0;
}
/*
好想变成香香软软的猫娘喵...
省选也就到此结束了吧。
或许我的OI生涯也就到此为止了？
我何时才能把实力提升起来啊www
--LightSpot(ZQZBD) 2026.3.8

g++ industry.cpp -o industry -std=gnu++14 -O2 -static
./industry
1
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2

*/