#include<bits/stdc++.h>
#define int long long
using namespace std;
namespace Fast{
	inline int fr(){
		int x = 0,f = 1;
		char c = getchar();
		while (c < '0' || c > '9'){
			if (c == '-') f = -1;
			c = getchar();
		}
		while (c >= '0' && c <= '9'){
			x = (x << 1) + (x << 3) + (c ^ 48);
			c = getchar();
		}
		return x * f;
	}
}

using namespace Fast;
int c,t;
void slove(){
	int n = fr(),k = fr();
	string s;
	cin>>s;
	int l = 0;
	for (int i = 0;i < n;i++){
		string st = "";
		for (int j = i;j < n;j++){
			st += s[j];
			//cout<<st<<' '<<s<<' '<<(st < s)<<'\n';
			if (st < s) l++;
		}
	}
	if (l > k){
		cout<<"Impossible\n";
		return ;
	}
	if (1 <= c && c <= 3){
		int sum = 0,K = k;
		for (int i = 0;i < n;i++){
			sum = (sum << 1LL) + (s[i] - '0');
		}
		for (int len = n;len <= 15;len++){
			int maxn = (1LL << len);
			for (int i = 0;i < maxn;i++){
				bool f = false;
				for (int j = 0,k = j + n - 1;k <= len;j++,k++){
					int x = (1LL << (k + 1));
					int y = ((i % x) >> j);
					if (y == sum){
						f = true;
						break;
					}
				}
				if (!f) continue;
				string t = "";
				int z = i,L = 0,cnt = 0;
				while (z){
					t += (char)(z % 2 + '0');
					z >>= 1;
					cnt++;
				}
				for (int j = cnt + 1;j <= len;j++) t += '0';
				reverse(t.begin(),t.end());
				for (int j = 0;j < len;j++){
					string st = "";
					for (int k = j;k < len;k++){
						st += t[k];
						//cout<<st<<' '<<s<<' '<<(st < s)<<'\n';
						if (st < s) L++;
					}
				}
				if (L == K){
					cout<<t<<'\n';
					return ;
				}
			}
		}
		cout<<"Impossible\n";
		return ;
	}
	else if (4 <= c && c <= 6){
		cout<<s;
		k -= l;
		int cnt = 0;
		for (int i = 1;(i + 1) * (n - 1) <= k;i++){
			cout<<'0';
			cnt++;
		}
		k -= (n - 1) * cnt;
		int K = k;
		string t = "1";
		l = 0;
		while (k){
			//cout<<"k = "<<k<<'\n';
			l++;
			if (k >= l){
				t += '0';
				k -= l;
			}
			else{
				l = 0;
				t += '1';
			}
		}
		string st = "0";
		K -= (n - 1);
		l = 0;
		if (K > 0) st += "1";
		while (K){
			l++;
			if (K >= l){
				st += '0';
				K -= l;
			}
			else{
				l = 0;
				st += '1';
			}
		}
		int a = t.size(),b = st.size();
		if (a < b) cout<<t<<'\n';
		else cout<<st<<'\n';
		return ;
	}
	else if (c <= 9){
		int x = 0,y = 0;
		for (int i = 1; ;i++){
			x++;
			y += x;
			if (y > k){
				break;
			}
		}
		int qwq = y - k;
		//cout<<x<<' '<<qwq<<'\n';
		int pos = x - qwq;
		for (int i = 1;i + n <= pos;i++){
			cout<<"0";
		}
		cout<<s;
		for (int i = 1;i < qwq;i++){
			cout<<"0";
		}
		cout<<'\n';
		return ;
	}
	cout<<"Impossible\n";
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c = fr(),t = fr();
	while (t--) slove();
	return 0;
}
