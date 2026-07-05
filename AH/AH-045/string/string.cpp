#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll maxn=200+10;
ll n,k;
bool All_flag;
string s,ans="";
bool check(string a) {
	ll ans=0;
	bool flag=1;
	for (int i=0; i<int(a.size()); i++) {
		string str="";
		for (int k=0; i+k<int(a.size()); k++) {
			str=str+a[i+k];
			if (str<s) ans++; 
			if (str==s) flag=0;
		}
	}
	if (flag) return 0;
 	return ans==k;
}
void dfs(string str, ll len) {
	if (len>15) return ;
	if (All_flag) return ;
	if (check(str)) 
		{ ans=str; All_flag=1; return ; }
	dfs(str+'0', len+1);
	dfs(str+'1', len+1);
}
int main() {
	freopen ("string.in", "r", stdin);
	freopen ("string.out", "w", stdout);
	std::ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll C,T;
	cin>>C>>T;
	while (T--) {
		cin>>n>>k>>s;
		All_flag=0;
		dfs("", 0);
		if (!All_flag) cout<<"Impossible\n";
		else cout<<ans<<"\n";
	}
	return 0;
}
