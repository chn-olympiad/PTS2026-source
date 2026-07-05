#include<bits/stdc++.h>
using namespace std;
const int MAXN = 330;
int c , T;
int n , m;
int a[MAXN] , b[MAXN];
namespace brute{
	int res[MAXN];
	bool flag;
	vector <int> s , t;
	vector <int> getvec(vector <int> now , int op){
		if(op == 1){
			int sz = now.size();
			int tmp1 = now[0] , tmp2 = now[1];
			for(int i = 0 ; i < sz - 1 ; i++){
				if(i + 2 < now.size()) now[i] = now[i + 2];
				else now[i] = tmp1 ^ tmp2;
			}
			now.resize(now.size() - 1);
			return now;
		}
		if(op == 2){
			int sz = now.size();
			int tmp1 = now[sz - 2] , tmp2 = now[sz - 1];
			for(int i = sz - 2 ; i >= 1 ; i--) now[i] = now[i - 1];
			now[0] = tmp1 ^ tmp2;
			now.resize(now.size() - 1);
			return now;
		}
		return now;
	}
	void dfs(int now , vector <int> tmp){
		if(now == n - m + 1){
			if(tmp == t) flag = 1;
			return;
		}
		
		res[now] = 1;
		dfs(now + 1 , getvec(tmp , 1));
		if(flag) return;

		res[now] = 2;
		dfs(now + 1 , getvec(tmp , 2));
		if(flag) return;
		return;
	}
	void solve(){
		while(T--){
			s.clear() , t.clear();
			cin >> n >> m;
			int tota = 0 , totb = 0;
			for(int i = 1 ; i <= n ; i++) cin >> a[i] , tota ^= a[i] , s.push_back(a[i]);
			for(int i = 1 ; i <= m ; i++) cin >> b[i] , totb ^= b[i] , t.push_back(b[i]);
			if(tota != totb){
				cout << "No\n";
				continue;
			}
			flag = 0;
			dfs(1 , s);
			if(!flag) cout << "No\n";
			else{
				cout << "Yes\n";
				for(int i = 1 ; i <= n - m ; i++) cout << res[i] << ' ';
				cout << '\n';
			}
		}
		return;
	}
}
namespace m1{
	void solve(){
		while(T--){
			cin >> n >> m;
			int tota = 0 , totb = 0;
			for(int i = 1 ; i <= n ; i++) cin >> a[i] , tota ^= a[i];
			for(int i = 1 ; i <= m ; i++) cin >> b[i] , totb ^= b[i];
			if(tota != totb){
				cout << "No\n";
				continue;
			}
			cout << "Yes\n";
			for(int i = 1 ; i <= n - m ; i++) cout << 1 << ' ';
			cout << '\n';
		}
		return;
	}
}
int main(){
	freopen("night.in" , "r" , stdin);
	freopen("night.out" , "w" , stdout);
	cin.tie(0) , cout.tie(0) , ios::sync_with_stdio(false);
	cin >> c >> T;
	if(c >= 1 && c <= 2 || c == 0){
		brute::solve();
		cout.flush();
		return 0;
	}
	if(c == 3){
		m1::solve();
		cout.flush();
		return 0;
	}
	return 0;
}
/*
cd ./work/night
g++ night.cpp -std=gnu++14 -O2 -static -o night
./night

0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/