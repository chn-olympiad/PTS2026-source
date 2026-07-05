#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N = 255;
int c,qwq,n,m,a[N],b[N],pre[N],suf[N];
bool dp[N][N][2];
void solve1(){
	for(int S = 0;S < (1 << n - m);S++){
		deque<int> q;
		for(int i = 1;i <= n;i++)q.push_back(a[i]);
		for(int i = 0;i < n - m;i++){
			if(S & (1 << i)){
				int x = q.front();q.pop_front();
				int y = q.front();q.pop_front();
				q.push_back(x ^ y);
			}else{
				int x = q.back();q.pop_back();
				int y = q.back();q.pop_back();
				q.push_front(x ^ y);
			}
		}
		bool flag = true;
		for(int i = 1;i <= m;i++)flag &= (q.front() == b[i]),q.pop_front();
		if(flag){
			cout << "Yes\n";
			for(int i = 0;i < n - m;i++){
				if(S & (1 << i))cout << "1 ";
				else cout << "2 ";
			}
			cout << endl;
			return;
		}
	}
	cout << "No\n";
}
void solve2(){
	int sum = 0;
	for(int i = 1;i <= n;i++)sum ^= a[i];
	if(sum == b[1]){
		cout << "Yes\n";
		for(int i = 1;i < n;i++)cout << "1 ";
		cout << endl;
	}else cout << "No\n";
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >> c >> qwq;
	while(qwq--){
		cin >> n >> m;
		for(int i = 1;i <= n;i++)cin >> a[i];
		for(int i = 1;i <= m;i++)cin >> b[i];
		if(1 <= c && c <= 2)solve1();
		else if(m == 1)solve2();
//		else solve3();
	}
}
