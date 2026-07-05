#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define dbug(x) (void)(cerr << #x << " = " << x << endl)

ll c , T , n , k;
string s;

inline ll calc(ll l , ll r){
	return r - l + 1;
}
inline bool moka(string t){
	// STEP 1 : check if s in t
	// can use KMP to improve
	if(t.find(s) == string::npos) return 0;

	// STEP 2 : check the number if equal k
	ll len = t.size() , res = 0;
	for(ll i = 0;i < len;i++){
		if(t[i] > s[0]) continue;
		ll pos = i-1;
		for(ll j = 0;j <= n - 1 ;j++){
			if(t[i + j] < s[j]){
				pos = len - 1;
				break;
			}
			if(t[i + j] > s[j] || j == n - 1) break;
			if(t[i + j] == s[j]) pos = i + j;
		}
		res += calc(i , pos);
	}
	if(res != k) return 0;
	return 1;
}
inline void makeMoka(){
	string res = "";
	for(ll len = n;len <= 15;len++){
		for(ll i = 0;i < (1 << len);i++){
			res = "";
			for(ll j = 1;j <= len;j++){
				if(1 << (j - 1) & i) res.push_back('1');
				else res.push_back('0');
			}
			if(moka(res)){
				cout << res << endl;
				return ;
			}
		}
	}
	cout << "Impossible" << endl;
}

inline ll aZcalc(ll len){
	ll res = 0;
	for(ll i = 1;i < n;i++){
		res += max(0LL , len - i + 1);
	}
	return res;
}
inline ll target(ll todo){
	ll res = todo;
	while(aZcalc(res) > todo && res > 0) res--;
	if(aZcalc(res) > todo) return -1;
	return res;
}
ll dp[2086] , last[2086];
inline void aZoutput(){
	ll temp = target(k);
	if(temp < n){
		cout << "Impossible" << endl;
		return ;
	}
	for(ll i = 0;i <= k;i++) dp[i] = INT_MAX , last[i] = -1;
	dp[0] = 0;
	for(ll i = 1;i <= temp;i++){
		for(ll j = aZcalc(i) ; j <= k;j++){
			if(dp[j] > dp[j - aZcalc(i)] + i + 1){
				dp[j] = dp[j - aZcalc(i)] + i + 1;
				last[j] = j - aZcalc(i);
			}
		}
	}
	if(dp[k] == INT_MAX){
		cout << "Impossible" << endl;
		return ;
	}
	while(last[k] != -1){
		for(ll i = dp[last[k]];i < dp[k] - 1;i++){
			cout << 0;
		}
		k = last[k];
		if(last[k] != -1) cout << 1;
	}
	cout << endl;
}

int main(){

	freopen("string.in" , "r" , stdin);
	freopen("string.out" , "w" , stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	cin >> c >> T;
	while(T--){
		cin >> n >> k >> s;
		if(c <= 3) makeMoka();
		else aZoutput();
	}



	return 0;
}
