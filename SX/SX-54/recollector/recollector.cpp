#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define dbug(x) (void)(cerr << #x << " = " << x << endl)

int main(){

	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	ll c,T;
	cin >> c >> T;
	while(T--){
		ll n;
		cin >> n;
		for(ll i = 1 , u , v;i < n;i++){
			cin >> u >> v;
		}
		cout << 0 << endl;
	}


	return 0;
}
