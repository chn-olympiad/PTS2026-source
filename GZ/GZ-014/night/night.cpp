//GZ-014 贵阳市南明区李端棻中学 姜铭灿 
#include <iostream>
#include <cstring>
#include <cstdio>
#include <vector>
#include <deque>
#include <map>
using namespace std;
const int MAXN = 3e2 + 5;
int C, T, n, m, a[MAXN], b[MAXN];
vector <int> tmp, ans;
deque <int> A; 
bool spec(){
	if(n != m) return 0;
	for(int i = 1; i <= n; i++)
		if(a[i] != b[i]) return 0;
	return 1;
}
bool is_e(){
	for(int i = 1; i <= m; i++)	
		if(b[i] != A.front()) return 0;
		else A.pop_front();
	return 1;
}

bool check(){
	A.clear();
	for(int i = 1; i <= n; i++) A.push_back(a[i]);
	for(int i = 0, t1, t2; i < n - m; i++){
		if(tmp[i] == 1) t1 = A.front(), A.pop_front(), t2 = A.front(), A.pop_front(), A.push_back(t1 ^ t2);
		else t1 = A.back(), A.pop_back(), t2 = A.back(), A.pop_back(), A.push_front(t1 ^ t2);
	}
	return is_e();
}

void dfs(int pos){
	if(!ans.empty()) return ;
	if(pos > n - m){
		if(check()) ans = tmp;
		return ;
	}
	tmp.push_back(1);
	dfs(pos + 1);
	tmp.pop_back();
	tmp.push_back(2);
	dfs(pos + 1);
	tmp.pop_back();
}
int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin >> C >> T;
	while(T--){
		cin >> n >> m;
		for(int i = 1; i <= n; i++) cin >> a[i];
		for(int i = 1; i <= m; i++) cin >> b[i];
		if(spec()){	cout << "Yes\n\n"; continue; } 
		if(m == 1){
			int s = 0;
			for(int i = 1; i <= n; i++) s ^= a[i];
			if(s != b[m]) cout << "No\n";
			else{
				cout << "Yes\n";
				for(int i = 1; i <= n - m; i++) cout << 1 << " ";
				cout << "\n";
			}
		} else{
			tmp.clear(), ans.clear();
			dfs(1);
			if(ans.empty()) cout << "No\n";
			else{
				cout << "Yes\n";
				for(int i = 0; i < n - m; i++) cout << ans[i] << " ";
				cout << "\n";
			}
		}
		
	}
	return 0;
}
// LEAVE ALL BEHIND. SEE U!
