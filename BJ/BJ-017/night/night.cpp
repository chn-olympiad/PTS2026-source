#include<bits/stdc++.h>
using namespace std;
int a[255],b[255];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;cin >> c >> t;
	while(t--){
		int n,m;cin >> n >> m;
		for(int i = 1;i <= n;i++)cin >> a[i];
		for(int i = 1;i <= m;i++)cin >> b[i];
		int len = n - m;
		if(len == 0){
			bool flg = true;
			for(int i = 1;i <= n;i++)if(a[i] != b[i])flg = false;
			if(!flg)cout << "No\n";
			else cout << "Yes\n\n";
		}
		else if(n - m <= 16){
			int ans = -1;
			for(int S = 0;S < 1 << len;S++){
				deque<int > q;
				for(int i = 1;i <= n;i++)q.push_back(a[i]);
				for(int i = 0;i < len;i++){
					if((S >> i) & 1){int x = q.front();q.pop_front();int y = q.front();q.pop_front();q.push_back(x ^ y);}
					else{int x = q.back();q.pop_back();int y = q.back();q.pop_back();q.push_front(x ^ y);}
				}
				bool flg = true;
				for(int i = 1;i <= m;i++){
					if(b[i] != q.front())flg = false;
					q.pop_front();
				}
				if(flg){ans = S;break;}
			}
			if(ans != -1){
				cout << "Yes\n";
				for(int i = 0;i < n - m;i++){
					if((ans >> i) & 1)cout << 1 << ' ';
					else cout << 2 << ' ';
				}
				cout << '\n';
			}
			else cout << "No\n";
		}
		else if(m == 1){
			int sum = 0;
			for(int i = 1;i <= n;i++)sum ^= a[i];
			if(sum != b[1])cout << "No\n";
			else{
				for(int i = 1;i <= n - m;i++)cout << 1 << ' ';
				cout << '\n';
			}
		}
		else{
			cout << "No\n";
		}
	}
	return 0;
}