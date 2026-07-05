#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 1010;

int n,m;
deque<int> dq;
int a[N], b[N];
int step[N];
bool vis;
void dfs(int x){
	
	if(dq.size() < m || vis)return;
	if(dq.size() == m){
		bool flag = 0;
		for(int i = 1; i <= m; i++){
			if(dq.front() != b[i])flag = 1;
			int t = dq.front();
			//cout << t << " ";
			dq.pop_front();
			dq.push_back(t);
		}
		if(!flag){
			cout << "Yes\n";
			
			
			for(int i = 1; i <= n - m; i++)cout << step[i] << " ";
			cout << '\n';
			vis = true;
			return;
		}
		//cout << "||\n";
	}
	
	int t1=dq.front();
	dq.pop_front();
	int t2 = dq.front();
	dq.pop_front();
	dq.push_back(t1 ^ t2);
	step[x] = 1;
	
	dfs(x + 1);
	dq.pop_back();
	dq.push_front(t2);
	dq.push_front(t1);
	
	t1=dq.back();
	dq.pop_back();
	t2 = dq.back();
	dq.pop_back();
	dq.push_front(t1 ^ t2);
	step[x] = 2;
	
	dfs(x + 1);
	dq.pop_front();
	dq.push_back(t2);
	dq.push_back(t1);
	
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin >> c >> T;
	while(T--){
		while(!dq.empty())dq.pop_front();
		cin >> n >> m;
		vis = 1;
		for(int i = 1; i <= n; i++){
			cin >> a[i];
			dq.push_back(a[i]);
		}
		for(int i = 1; i <= m; i++){
			cin >> b[i];
			if(b[i] != a[i])vis = 0;
		}
		if(n == m && vis == 1){
			cout << "Yes\n";
			cout << '\n';
			continue;
		}
		vis = 0;
		dfs(1);
		if(!vis){
			cout << "No\n";
		}
	}
}

/*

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