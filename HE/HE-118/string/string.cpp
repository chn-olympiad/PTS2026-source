#include<bits/stdc++.h>
using namespace std;
const int N = 3005;
int n,k;
string s;
int c,t;
void solve(){
	cin >> n >> k;
	cin >> s;
	if(s == "0"){
		puts("Impossible");
		return;
	}
	int len = s.size();
	if(c >= 4 && c <= 6){
		int u = len * (len + 1) / 2 - 1;
		if(u > k){
			puts("Impossible");
			return;
		}
		if(u == k)cout << s << endl;
		else{
			int ans = (k - u) / (len - 1);
			if(ans * (len - 1) != k - u){
				puts("Impossible");
			}
			else{
				cout << s;
				for(int i = 1;i <= ans;i ++){
					cout << 0;
				}
				puts("");
			}
		}
		return;
	}
	puts("Impossible");
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> t;
	while(t --){
		solve();
	}
}
