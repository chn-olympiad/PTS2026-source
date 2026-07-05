#include<bits/stdc++.h>

using namespace std;

int read() {
	int x=0,f=1;
	char c=0;
	while(!isdigit(c)) {
		if(c=='-') f=-1;
		c=getchar();
	} while(isdigit(c)) {
		x=(x<<1)+(x<<3)+(c-'0');
		c=getchar();
	} return x*f;
}

const int maxn=200+10;

int type,T;
int n,m,ans;
string str,eds;

bool cmp(string s,string t) {
	int ls=s.size(),lt=t.size();
	for(int i=0;i<min(ls,lt);i++) {
		if(s[i]!=t[i]) return s[i]<t[i];
	}
	return ls<lt;
}

bool chk(string s) {
	bool hav=false; int cnt=0;
	int len=s.size();
	if(len<n) return false;
	for(int i=0;i<len;i++) {
		if(i+n-1>=len) break;
		for(int j=0;j<n;j++) {
			if(s[i+j]!=str[j]) break;
			if(j==n-1) hav=true;
		}
	}
//	cout<<"hav."<<hav<<"\n";
	if(!hav) return false;
	for(int l=0;l<len;l++) {
		for(int r=l;r<len;r++) {
			if(cnt>m) return false;
			if(cmp(s.substr(l,r-l+1),str)) cnt++;
			else break;
		}
	} 
//	cout<<cnt<<"\n";
	return (cnt==m && hav);
}

void dfs(int stp,string s) {
	if(stp>min(ans,15)) return;
	if(chk(s)) {
		if(stp<ans) ans=stp,eds=s;
	}
	dfs(stp+1,s+'0'),dfs(stp+1,s+'1');
}

int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	type=read(),T=read();
	while(T--) {
		n=read(),m=read();
		eds="Impossible"; ans=1e7;
		cin>>str; 
		dfs(0,"");
		cout<<eds<<"\n";
	}
	return 0;
}