#include <iostream>
#include <cstdio>
#include <algorithm>
#include <cmath>
#include <deque>
using namespace std;
typedef long long ll;
ll n,m;
ll a[255],b[255];

bool check(ll X){
	deque<ll> dq;
	for(int i = 1;i <= n;i++){
		dq.push_front(a[i]);
	}
	for(int j = 0;j < n - m;j++){
		if((X >> j) & 1){
			ll x = dq.front();
			dq.pop_front();
			ll y = dq.front();
			dq.pop_front();
			dq.push_back(x ^ y);
		}else{
			ll x = dq.back();
			dq.pop_back();
			ll y = dq.back();
			dq.pop_back();
			dq.push_front(x ^ y);
		}
	}
	for(int i = 1;i <= m;i++){
		ll x = dq.front();
		dq.pop_front();
		if(x != b[i]){
			return 0;
		}
	}
	return 1;
}

void work(){
	cin >> n >> m;
	for(int i = 1;i <= n;i++){
		cin >> a[i];
	}
	for(int i = 1;i <= m;i++){
		cin >> b[i];
	}
	for(int i = 0;i < (1 << (n - m));i++){
		if(check(i)){
			cout << "Yes\n";
			for(int j = 0;j < n - m;j++){
				cout << ((i >> j) & 1) << " ";
			}
			cout << "\n";
			return ;
		}
	}
	cout << "No\n";
	return ;
}

int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	ll id,T;
	cin >> id >> T;
	if(id == 3){
		while(T--){
			ll n,m;
			cin >> n >> m;
			ll cnt = 0,CNT = 0;
			for(int i = 1;i <= n;i++){
				ll x;
				cin >> x;
				cnt ^= x;
			}
			for(int i = 1;i <= m;i++){
				ll x;
				cin >> x;
				CNT ^= x;
			}
			if(cnt != CNT){
				cout << "No\n";
			}else{
				cout << "Yes\n";
				for(int i = 1;i <= n - m;i++){
					cout << "1 ";
				}
				cout << "\n";
			}
		}
		return ;
	}
	while(T--) work();
	return 0;
}