#include<bits/stdc++.h>
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define Rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=2e5+10;

int n,m;
int a[N];
string s;
inline int calc(string now) {
	int res=0;
	int k=now.size();
	rep(len,1,k) {
		rep(l,0,k-len) {
			string t=now.substr(l,len);
			res+=(t<s);
		}
	}
	return res;
}
void solve() {
	cin>>n>>m;
	cin>>s;
	int now=calc(s);
	if (now>m) {
		cout<<"Impossible"<<endl;
		return ;
	}
	if (now==m) {
		cout<<s<<endl;
		return ;
	}
	
	return ;
}
namespace Baoli {
	inline bool check(int len) {
		rep(S,0,(1<<len)-1) {
			bool can=0; 
			string t="";
			rep(j,0,len-1) t+=char('0'+((S>>j)&1));
			rep(i,0,len-n) can|=(t.substr(i,n)==s);
			if (can and calc(t)==m) {
				cout<<t<<endl;
				return true;
			}
		}
		return false;
	}
	void solve() {
		cin>>n>>m;
		cin>>s;
		if (calc(s)>m) {
			cout<<"Impossible"<<endl;
			return ;
		}
		if (calc(s)==m) {
			cout<<s<<endl;
			return ;
		}
		bool tag=0;
		rep(len,n+1,15) if (check(len)) {
			tag=1;
			break;
		}
		if (!tag) cout<<"Impossible"<<endl;
		return ;
	}
}
signed main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int c,_;cin>>c>>_;
	if (c<=3) {
		while (_--) Baoli::solve();
		return (0-0);
	}
	while (_--) solve();
	return (0-0);
}
/*
首先考虑发掘一下这个东西的性质。

你考虑以给你的这个串作为起始串进行添加字符。

你可以先判无解，首先这个串的 n-1 个前缀的字典序显然小于原串。

不兑，你先考虑给了你一个串，如何判断子串有多少个字典序小于它的串。

这个可以简单地 O(n^3) 求出。

现在想一下给前后加字符会多出多少个字典序更小的串
*/