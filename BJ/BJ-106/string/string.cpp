#include <iostream>
#include <cstdio>
using namespace std;
int c,t,n,k;
string s;
bool isshu=0;
char p[30];
void dfs(int x) {
	bool can=0;
	for (int i=0;i<x;i++) {
		bool ccc=1;
		for (int j=i;j<i+(int)s.length();j++)
			if (p[j]!=s[j-i])
				ccc=0;
		can|=ccc;
	}
	if (can) {
		int kkk=0;
		for (int l=0;l<x;l++) {
			string ss="";
			ss+=p[l];
			if (ss<s) kkk++;
			for (int r=l+1;r<x;r++) {
				ss+=p[r];
				if (ss<s) kkk++;
			}
		}
		if (kkk==k) {
			for (int i=0;i<x;i++) cout << p[i];
			isshu=1;
			return;
		}
	}
	if (x==15) return;
	p[x]='0';
	dfs(x+1);
	if (isshu) return;
	p[x]='1';
	dfs(x+1);
}
int main(void) {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	cin >> c >> t;
	for (;t--;) {
		cin >> n >> k;
		cin >> s;
		isshu=0;
		dfs(0);
		if (!isshu) cout << "Impossible";
		cout << endl;
	}
	return 0;
}
