//邓洛克 SN-1006 西安市铁一中学 
#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T,n,m,a[20],b[20],c[20],d[20],ans;
void dfs(int cur){
	if(ans) return;
	if(cur == n - m + 1){
		deque<int> q;
		for(int i = 1;i <= n;i++){
			q.push_back(a[i]);
		}
		for(int i = 1;i <= n - m;i++){
			if(c[i] == 1){
				int x = q.front();
				q.pop_front();
				int y = q.front();
				q.pop_front();
				q.push_back(x ^ y);
			}
			else{
				int x = q.back();
				q.pop_back();
				int y = q.back();
				q.pop_back();
				q.push_front(x ^ y);
			}
		}
		for(int i = 1;i <= m;i++){
			if(b[i] != q.front()){
				return;
			}
			q.pop_front();
		}
		ans = true;
		for(int i = 1;i <= n - m;i++){
			d[i] = c[i];
		}
		return;
	}
	c[cur] = 1;
	dfs(cur + 1);
	c[cur] = 2;
	dfs(cur + 1);
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> C >> T;
	while(T--){
		ans = 0;
		memset(c,0,sizeof(c));
		cin >> n >> m;
		for(int i = 1;i <= n;i++){
			cin >> a[i];
		}
		for(int i = 1;i <= m;i++){
			cin >> b[i];
		}
		dfs(1);
		if(ans){
			cout << "Yes" << endl;
			for(int i = 1;i <= n - m;i++){
				cout << d[i] << " ";
			}
			cout << endl;
		}
		else{
			cout << "No" << endl;
		}
	}
	return 0;
}
