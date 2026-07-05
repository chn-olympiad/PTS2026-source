#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,m,d[500006],c[500006],b[500006],a[500006],cnt,testid,T;
deque<int> q;
void dfs(int x){
	if(x == n-m+1){
		bool p = 1;
//		int cnt = 0;
		for(int i = 1;i <= m; i++){
			int o = q.front();
			q.pop_front();
			if(o != b[i]) p = 0;
			q.push_back(o);
		}
		if(p&&!d[0]){
			d[0] = 1;
			for(int i = 1;i <= n-m; i++)
				d[i] = c[i];
		}
		return ; 
	}
	c[x] = 1;
	int one = q.front();
	q.pop_front();
	int sec = q.front();
	q.pop_front();
	q.push_back(one^sec);
	dfs(x+1);
	q.pop_back();
	q.push_front(sec);
	q.push_front(one);
	one = q.back();
	q.pop_back();
	sec = q.back();
	q.pop_back();
	q.push_front(one^sec);
	c[x] = 2;
	dfs(x+1);
	q.pop_front();
	q.push_back(sec);
	q.push_back(one);
}
void solve(){
	d[0] = 0;
	for(int i = 1;i <= n-m; i++)
		c[i] = d[i] = 0;
	while(!q.empty()) q.pop_back();
	cin >> n >> m;
	int sum = 0;
	for(int i = 1;i <= n; i++)
		cin >> a[i],sum ^= a[i],q.push_back(a[i]);
	for(int i = 1;i <= m; i++)
		cin >> b[i];
	if(m == 1){
		if(sum != b[1])
			cout << "No\n";
		else {
			cout << "Yes\n";
			for(int i = 1;i <= n-m; i++)
				cout << 1 << " ";
			cout << endl;
		}
	}else if(n <= 16&&m <= 16){
		dfs(1);
		if(d[0]){
			cout << "Yes\n";
			for(int i = 1;i <= n-m;i++)
				cout << d[i] << " ";
			cout << endl;
		}else cout << "No\n";
	}else cout << "No\n";
}
main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> testid >> T;
	while(T--)
		solve();
	return 0;
}
