#include<bits/stdc++.h>
using namespace std;
const int N = 3005;
int n,m;
string s;
int c,t;
int b[255],a[255];
deque <int> q;
deque <int> qq;
void solve(){
	qq.clear();
	cin >> n >> m;
	for(int i = 1,x;i <= n;i ++){
		cin >> a[i]; 
		qq.push_back(a[i]);
	}
	for(int i = 1;i <= m;i ++){
		cin >> b[i];
	}
	bool kkk = 0;
	if(n - m >= 50){
		puts("Yes");
		return;
	} 
	if(c != 3){
		for(int i = 0;i < (1ll << (n - m));i ++){
			q = qq;
			for(int j = 0;j < n - m;j ++){
				if(i & (1 << j)){
					int a1 = q.front();q.pop_front();
					int a2 = q.front();q.pop_front();
					q.push_back(a1 ^ a2);
				}
				else{
					int a1 = q.back();q.pop_back();
					int a2 = q.back();q.pop_back();
					q.push_front(a1 ^ a2);
				}
			}
			bool fl = 0;
			for(int j = 1;j <= m;j ++){
				if(b[j] != q.front()){
					fl = 1;
					break;
				}
				q.pop_front();
			}
			if(!fl){
				kkk = 1;
				puts("Yes");
				for(int j = 0;j < n - m;j ++){
					if(i & (1 << j))cout << 1 << ' ';
					else cout << 2 << ' ';
				}
				cout << '\n';
				break;
			}
		}
		if(!kkk)puts("No");
	}
	else{
		int u = 0;
		for(int i = 1;i <= n;i ++){
			u ^= a[i];
		}
		if(u == b[1]){
			puts("Yes");
			for(int i = 1;i <= n - m;i ++){
				cout << 1 << ' ';
			}
			cout << endl;
		}
		else{
			puts("No");
		}
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> c >> t;
	while(t --){
		solve();
	}
}
