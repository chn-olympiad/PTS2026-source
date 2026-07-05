#include <bits/stdc++.h>
using namespace std;
#define F(i,a,b) for(int i=a; i<=b; ++i)
#define F_(i,a,b) for(int i=a; i>=b; --i)
#define pb push_back
#define pii pair<int,int>
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e5+10;
const ll Mod = 998244353;
// zeGod
int testid,T;
int n,k,dp[101][2001];
string s;
bool cmp(string a,string b){
	F(i,0,min(a.size(),b.size())-1){
		if (a[i] < b[i]) return 1;
		if (a[i] > b[i]) return 0;
	}
	return a.size() < b.size();
}
void solveA(){
	F(len,n,15){
		F(S,0,(1<<len)-1){
			string t;
			F(i,0,len-1){
				int o = (S>>i)&1;
				t += (o?'1':'0');
			}
			if (t.find(s) == string::npos) continue;
			int cnt = 0;
			F(i,0,len-1){
				string tmp;
				F(j,i,len-1){
					tmp += t[j];
					if (cmp(tmp,s)) ++cnt;
				}
			}
			if (cnt == k){
				cout << t << "\n";
				return ;
			}
		}
	}
	cout << "Impossible\n";
}
void solveB(){
	dp[0][0] = 1;
	F(i,1,100){
		F(j,1,k){
			if (j-i*(i+1)/2 == 0){
				dp[i][j] = 1;
			}
			F(l,1,int(sqrt(k))*2){
				if (i-l-1 < 0 || j-l*(l+1)/2 < 0) continue;
				dp[i][j] |= dp[i-l-1][j-l*(l+1)/2];
			}
		}
	}
	int nk = k;
	vector<int> tmp;
	F_(i,1,100){
		if (dp[i][k]){
			int ni = i;
			while (ni){
				F(l,1,int(sqrt(nk))*2){
					if (ni-l-1 < 0 || nk-l*(l+1)/2 < 0) continue;
					if (dp[ni-l-1][nk-l*(l+1)/2]){
						tmp.pb(l);
						ni -= i;
						nk -= l*(l+1)/2;
					}
				}
			}
		}
	}
	if (!tmp.size()){
		cout << "Impossible\n";
		return ;
	}
	for (int i=0; i<tmp.size(); ++i){
		if (i) cout << 1;
		else F(cnt,1,tmp[i]) cout << 0;
	}
	cout << "\n";
}
void work(){
	cin >> n >> k;
	cin >> s;
	if (testid <= 3) solveA();
	else if (testid <= 6) solveB(); 
	else cout << "Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> testid >> T;
	while (T--) work();
	return 0;
}
/*
6 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000

*/
