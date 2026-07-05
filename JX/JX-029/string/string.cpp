#include<bits/stdc++.h>

using namespace std;

int c,t,n,k,ints;
string s;

string to_str(int siz,int num) {
	string str = "";
	for(int i=1;i<=siz;++i) {
		if(num&1) str = '1' + str;
		else str = '0' + str;
		num>>=1;
	}
	return str;
}

int check(int siz,int num) {
	int flg=0,val,ans=0;
	for(int i=0;i<siz;++i) {
		for(int j=i+1;j<=siz;++j) {
			val = (num%(1<<j))>>i;
			if(j-i==s.size() && ints==val) flg=1;
			else if((j-i<=s.size() && (val<<(s.size()-(j-i)))<=ints) || (j-i>s.size() && val<(ints<<(j-i-s.size())))) ++ans;
		}
	}
	return flg*ans;
}

void solve1() {
	for(int i=1;i<=15;++i) {
		for(int j=0;j<(1<<i);++j) {
			if(check(i,j)==k) {
				cout << to_str(i,j) << '\n';
				return;
			}
		}
	}
	cout << "Impossible\n";
}

const int K = 3005;
int dp[K],g[K],l[K];

void solve2() {
	k-=(2+s.size())*(s.size()-1)/2;
	if(k<0) {
		cout << "Impossible\n";
		return;
	}
	memset(dp,63,sizeof(dp));memset(g,0,sizeof(g));memset(l,0,sizeof(l));
	dp[0]=0;
	for(int i=1;i<=k;++i) {
		for(int j=1,tot=2;j<=i&&tot<s.size();j+=tot++) {
			if(dp[i-j]+tot<dp[i]) g[i]=tot,dp[i]=dp[i-j]+tot,l[i]=i-j;
		}
		if((i+1>=s.size()) && dp[i-s.size()+1]+1<dp[i]) dp[i]=dp[i-s.size()+1]+1,g[i]=s.size(),l[i]=i-s.size()+1;
	}
	string ans=s;
	for(int i=k;i>0;i=l[i]) {
		if(g[i]<s.size()) {
			ans+='1';
			for(int j=1;j<g[i];++j) ans+='0';
		}else ans='0'+ans;
	}
	cout << ans << '\n';
}

int dp_[K][K][2];

void solve() {
	cin >> n >> k >> s;
	ints = 0;
	for(auto& c:s) {
		if(c=='1') ints = ints*2+1;
		else ints = ints*2;
	}
	if(c<=3) solve1();
	else if(c<=6) solve2();
//	else if(c<=9) solve3();
//	else if(c<=12) solve4();
}

int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);

	cin >> c >> t;
	while(t--) solve();

	return 0;
}