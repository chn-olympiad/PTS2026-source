#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MAXN = 300;

int n, a[MAXN], b[MAXN], m, op[MAXN], pre[MAXN]; 
bool flag ;

deque <int> dq;

bool check(){
	dq.clear();
	for(int i = 1; i <= n; i++)
		dq.push_back(a[i]);	
	for(int i = 1; i <= n-m; i++){
		if(op[i] == 1){
			int x = dq.front();
			dq.pop_front();
			int y = dq.front();
			dq.pop_front();
			dq.push_back(x^y);
		}else if(op[i] == 2){
			int x = dq.back();
			dq.pop_back();
			int y = dq.back();
			dq.pop_back();
			dq.push_front(x^y);
		}
	}
	bool ed = true;
	for(int i = 1; i <= m; i++){
		if(dq.front() != b[i]){
			ed = false;
			break;
		}else {
			dq.pop_front();
		}
	}
	if(ed == true){
		puts("Yes");
		for(int i = 1; i <= n-m; i++)
			cout << op[i] << ' ';
		cout << endl;
	}
	return ed;
}

void dfs(int id){
	if(flag) return ;
	if(id == n-m){
		flag |= check();
		return ;
	}
	op[id+1] = 1;
	dfs(id+1);
	op[id+1] = 2;
	dfs(id+1);
}

int main() {
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c, t;
	cin >> c >> t;
	if(c <= 3){
		while(t--){
			cin >> n >> m;
			for(int i = 1; i <= n; i++)
				cin >> a[i];
			for(int i = 1; i <= m; i++)
				cin >> b[i];
			if(m == 1){
				int az = 0;
				for(int i = 1; i <= n; i++)
					az ^= a[i];
				if(az == b[1]){
					puts("Yes");
					for(int i = 1; i <= n-m; i++)
						cout << "1 ";
					cout << endl;
				}else cout << "No" << endl;
			}else {
				flag = false;
				dfs(0);
				if(!flag) cout << "No" << endl;
			}
//			cout << endl;
		}
	}else {
		while(t--){
			cin >> n >> m;
			for(int i = 1; i <= n; i++)
				cin >> a[i];
			for(int i = 1; i <= m; i++)
				cin >> b[i];
			for(int i = 1; i <= n; i++)
				op[i] = 2;
			flag = false;
			for(int i = 1; !flag && i <= n-m; i++){
				op[i] = 1;
				flag = check();
			}
			if(!flag){
				for(int i = 1; i <= n-m; i++){
					op[i] = 2;
					flag = check();
				}
			}
			if(!flag && n == m){
				cout << "Yes\n";
			}
			else if(!flag)
				cout << "No\n";
//			cout << '\n';
		}
	}
		
	return 0;
}
