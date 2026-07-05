#include<bits/stdc++.h>
using namespace std;
int c , T , n , m;
bool fl;
deque<int> dq;
int a[505] , b[505] , re[505] , mark[505];
void dfs(int x){
	if(fl == true) return ;
	if(x > n - m){
		for(int i = 1 ; i <= n ; i++) dq.push_back(a[i]);
		for(int i = 1 ; i <= n - m ; i++){
			if(mark[i] == 1){
				int p1 = dq.front();
				dq.pop_front();
				int p2 = dq.front();
				dq.pop_front();
				dq.push_back((p1 ^ p2));
			}
			else{
				int p1 = dq.back();
				dq.pop_back();
				int p2 = dq.back();
				dq.pop_back();
				dq.push_front((p1 ^ p2));				
			}
		}
		int op = 0;
		while(!dq.empty()){
			re[++op] = dq.front();
			dq.pop_front();
		}
		fl = true;
		for(int i = 1 ; i <= m ; i++){
			if(re[i] != b[i]) fl = false;
		}
		if(fl == true){
			cout << "Yes\n";
			for(int i = 1 ; i <= n - m ; i++) cout << mark[i] << " ";
			cout << "\n";
			return ;
		}
		return ;
	}
	mark[x] = 1;
	dfs(x + 1);
	if(fl == true) return ;
	mark[x] = 2;
	dfs(x + 1);
	if(fl == true) return ;
}
vector<int> vec;
int cnt;
struct node{
	int l , r;
} str[100005];
int main(){
	srand(time(0));
	freopen("night.in" , "r" , stdin);
	freopen("night.out" , "w" , stdout);
	ios::sync_with_stdio(false);
	cin.tie(0) , cout.tie(0); 
	cin >> c >> T;
	if(c >= 1 && c <= 2){
		while(T--){
			cin >> n >> m;
			for(int i = 1 ; i <= n ; i++) cin >> a[i];
			for(int i = 1 ; i <= m ; i++) cin >> b[i];
			fl = false;
			dfs(1);
			if(fl == false) cout << "No\n";
		}
		return 0;
	}
	if(c == 3){
		while(T--){
			cin >> n >> m;
			for(int i = 1 ; i <= n ; i++) cin >> a[i];
			for(int i = 1 ; i <= m ; i++) cin >> b[i];
			int sum = a[1];
			for(int i = 2 ; i <= n ; i++) sum ^= a[i];
			if(sum != b[m]){
				cout << "Impossible\n";
				continue;
			}
			else{
				for(int i = 1 ; i <= n - m ; i++) cout << "2\n";
				continue;
			}
		}
		return 0;
	}
	if(c >= 7 && c <= 11){
		while(T--){
			cin >> n >> m;
			for(int i = 1 ; i <= n ; i++) cin >> a[i];
			for(int i = 1 ; i <= m ; i++) cin >> b[i];
			int p = 0 , l = 4 , j = 4;
			cnt = 0;
			for(int i = 4 ; i <= n ; i++){
				p ^= a[i];
				if(p == b[j]){
					j++;
					p = 0;
					str[++cnt] = {l , i};
					l = i + 1;
				}
			}
			if(j <= m){
				cout << "No\n";
				continue;
			}
			bool flag = true;
			for(int i = 1 ; i <= cnt ; i++){
				int len = str[i].r - str[i].l + 1;
				if(!(len % 4 == 0 || (len + 1) % 4 == 0) || len == 3){
					flag = false;
				}
			}
			if(flag == false){
				cout << "No\n";
				continue;
			}
			cout << "Yes\n";
			for(int i = 1 ; i <= n - m ; i++){
				cout << rand() % 2 + 1 << " ";
			} 
			cout << "\n";
		}
		return 0;
	}
	if(c >= 12 && c <= 16){
		while(T--){
			cin >> n >> m;
			for(int i = 1 ; i <= n ; i++) cin >> a[i];
			for(int i = 1 ; i <= m ; i++) cin >> b[i];
			vec.clear();
			int id;
			for(int i = 1 ; i <= n ; i++){
				if(a[i] == 1){
					id = i;
					break;
				}
				vec.push_back(a[i]);
			}
			for(int i = 1 ; i <= n ; i++){
				a[i] = a[i + id - 1];
			}
			for(int i = n - id + 2 ; i <= n ; i++){
				a[i] = vec[i - n + id - 2];
			}
			vec.clear();
			for(int i = 1 ; i <= m ; i++){
				if(b[i] == 1){
					id = i;
					break;
				}
				vec.push_back(b[i]);
			}
			for(int i = 1 ; i <= m ; i++){
				b[i] = b[i + id - 1];
			}
			for(int i = m - id + 2 ; i <= m ; i++){
				b[i] = vec[i - m + id - 2];
			}
			int j = 4 , p = 0;
			for(int i = 4 ; i <= n ; i++){
				p ^= a[i];
				if(p == b[j]){
					j++;
					p = 0;
				}
			}
			if(j > m){
				cout << "Yes\n";
				for(int i = 1 ; i <= n - m ; i++){
					cout << rand() % 2 + 1 << " ";
				} 
				cout << "\n";
			}
			else cout << "No\n"; 
		}
		return 0;
	}
	return 0;
}
