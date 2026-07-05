/*
12
*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N = 5000 + 5,mod = 998244353;
int a[N],b[N];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=m;i++){
			cin>>b[i];
		}
		if(m == 1){
			int x = 0;
			for(int i=1;i<=n;i++){
				x ^= a[i];
			}
			if(x == b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n - 1;i++){
					cout<<1<<" \n"[i==n - 1];
				}
			}else{
				cout<<"No\n";
			}
			continue;
		}else if(n == m){
			bool flag = true;
			for(int i=1;i<=n;i++){
				flag &= a[i] == b[i];
			}
			cout<<(flag ? "Yes\n\n" : "No\n");
		}else if(n - m <= 16){
			int cnt = n - m;
			int res = -1;
			for(int i=0;i<(1 << cnt);i++){
				deque<int> q;
				for(int j=1;j<=n;j++){
					q.push_back(a[j]);
				}
				for(int j=0;j<cnt;j++){
					if(i & (1 << j)){
						int x = q.front();						
						q.pop_front();
						int y = q.front();
						q.pop_front();
						q.push_back(x ^ y);
//						cout<<"!!! 1 "<<x<<" "<<y<<" "<<(x ^ y)<<'\n';
					}else{
						int x = q.back();						
						q.pop_back();
						int y = q.back();
						q.pop_back();
						q.push_front(x ^ y);
//						cout<<"!!! 2 "<<x<<" "<<y<<" "<<(x ^ y)<<'\n';
					}
/*					for(int k=0;k<q.size();k++){
						cout<<q[k]<<" ";
					}
					cout<<'\n';*/
				}
				bool flag = true;
				for(int j=0;j<m;j++){
//					cout<<q[j]<<" \n"[j == m - 1];
					if(q[j] != b[j + 1]){
						flag = false;
						break;
					}
				}
				if(flag){
					res = i;
					break;
				}
			}
			if(res == -1){
				cout<<"No\n";
			}else{
				cout<<"Yes\n";
				for(int i=0;i<cnt;i++){
					cout<<((res & (1 << i)) ? 1 : 2)<<" ";
				}
				cout<<'\n';
			}
		}else{
			cout<<"No\n";
		}
	}
	return 0;
}
/*
0 1
7 2
3 3 5 6 1 2 8
11 3
*/
