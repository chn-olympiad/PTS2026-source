#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
#define db double
#define pir pair<int, int>
#define fs first
#define sc second
#define Ciallo true
#define MAXN 260
ll read(){
	ll f = 1, s = 0;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		s = s * 10 + c - '0';
		c = getchar();
	}
	return f * s;
}

ll a[MAXN],b[MAXN];
int n,m;
namespace BoxA{
	bool chk(int S){
		deque <int> q;
		for(int i = 1;i <= n; ++i)q.push_back(a[i]);
		for(int i = 1;i <= n - m; ++i){
			if(S & (1 << i - 1)){
				int x = q.front();q.pop_front();
				int y = q.front();q.pop_front();
				q.push_back(x ^ y);
			}else{
				int x = q.back();q.pop_back();
				int y = q.back();q.pop_back();
				q.push_front(x ^ y);
			}
		}
		
		for(int i = 1;i <= m; ++i){
			int x = q.front();
			q.pop_front();
			if(x != b[i])return false;
		}
		
		return Ciallo;
	}
	
	void work(){
		
		if(n == m){
			if(chk(0)){
				cout << "Yes\n\n";
			}else{
				cout << "No\n";
			}
			return;
		}
		
		for(int i = 0;i < (1 << n - m); ++i){
			if(chk(i)){
				cout << "Yes\n";
				for(int j = 1;j <= n - m; ++j){
					if(i & (1 << j - 1))cout << 1 << " ";
					else cout << 2 << " ";
				}
				cout << endl;
				return;
			}
		}
		cout << "No\n";
	}
}

namespace BoxB{
	void work(){
		ll sum1 = 0, sum2 = 0;
	
		for(int i = 1;i <= n; ++i)sum1 ^= a[i];
		for(int i = 1;i <= m; ++i)sum2 ^= b[i];
		if(a[i] == b[i]){
			cout << "Yes\n";
			for(int i = 1;i <= n - m; ++i)cout << 1 << " ";
			cout << endl;
			return;
		}
		cout << "No\n";
	}
}


int main(){
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	
	int c = read(),t = read();
	while(t --){
		n = read(),m = read();
		for(int i = 1;i <= n; ++i)a[i] = read();
		for(int j = 1;j <= m; ++j)b[j] = read();
		if(c <= 2)BoxA::work();
		else BoxB::work();
	}
	
	return 0;
}

