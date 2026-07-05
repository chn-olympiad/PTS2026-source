#include <bits/stdc++.h>
#define int long long
using namespace std;
int c, t, n, k;
string s;
signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	cin >> c >> t;
	if (c <= 3){
		while (t--){
			cin >> n >> k >> s;
			string ans="";
			for (int len=s.size(); len<=15; len++){
				for (int i=0; i<(1<<len); i++){
					string ss="";
					int x=i;
					for (int j=1; j<=len; j++){
						ss = (char)(x%2+'0') + ss;
						x /= 2;
					}
					int f=0;
					for (int i=0; i<len-s.size()+1; i++)
						if (s == ss.substr(i, s.size()))
							f = 1;
					if (!f)
						continue;
					int cnt=0;
					for (int l=1; l<=len; l++)
						for (int r=l; r<=len; r++)
							if (ss.substr(l-1, r-l+1) < s)
								++cnt;
					if (cnt == k && (!ans.size() || ans.size() > len))
						ans = ss;
				}
			}
			if (ans == "")
				cout << "Impossible\n";
			else
				cout << ans << '\n';
		}
	}
	else if (c <= 6){
		while (t--){
			cin >> n >> k >> s;
			string ans="";
			k -= n * (n + 1) / 2 - 1;
			if (k < 0){
				cout << "Impossible\n";
				continue;
			}
			if (n == 1 && k){
				cout << "Impossible\n";
				continue;
			}
			for (int i=1; i<=k; i++){
				int nk=k-(n-1)*i;
				if (nk < 0)
					break;
				string w="";
				for (int j=1; j<=n+i; j++)
					w = w + "0";
				for (int j=n; j>=1; j--){
					while (nk >= j * (j + 1) / 2 - (j == n)){
						nk -= j * (j + 1) / 2 - (j == n);
						w = w + "1";
						for (int t=1; t<=j; t++)
							w = w + "0";
					}
				}
				if (!ans.size() || ans.size() > w.size())
					ans = w;
			}
			if (ans.size())
				cout << ans << '\n';
			else
				cout << "Impossible\n";
		}
	}
}