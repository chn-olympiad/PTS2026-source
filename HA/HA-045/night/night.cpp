#include<iostream>
#include<queue>
using namespace std;

const int MAXN = 55;
int a[MAXN], b[MAXN], path[MAXN];
int c, t, n, m;
deque<int> A;
bool flag = 0;

void dfs(int pos){
	if(flag) return;
	if(pos == n - m){
		for(int i = 0;i < m;i ++){
			if(A[i] != b[i]){
				return;
			}
		}
		flag = 1;
		return;
	}
	int x = A.front(); A.pop_front();
	int y = A.front(); A.pop_front();
	A.push_back(x ^ y);
	path[pos] = 1;
	dfs(pos + 1);
	if(flag) return;
	
	path[pos] = 0;
	A.pop_back();
	A.push_front(y);
	A.push_front(x);
	
	x = A.back(); A.pop_back();
	y = A.back(); A.pop_back();
	A.push_front(x ^ y);
	path[pos] = 2;
	dfs(pos + 1);
	if(flag) return;
	
	path[pos] = 0;
	A.pop_front();
	A.push_back(y);
	A.push_back(x);
}

int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	cin.tie(0) -> ios::sync_with_stdio(0);
	cin >> c >> t;
	while(t --){
		while(!A.empty()) A.pop_back();
		cin >> n >> m;
		for(int i = 0;i < n;i ++){
			cin >> a[i];
			A.push_back(a[i]);
		}
		for(int j = 0;j < m;j ++){
			cin >> b[j];
		}
		flag = 0;
		dfs(0);
		if(flag){
			cout << "YES\n";
			for(int i = 0;i < n - m;i ++){
				cout << path[i] << ' ';
			}
			cout << '\n';
		}
		else{
			cout << "NO\n";
		}
	}
	
	return 0;
}
