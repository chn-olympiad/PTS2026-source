#include <iostream>
#include <cstdio>
using namespace std;
int c,T,n,m,k;
char s[210],t[210];
bool fl;
void dfs(int d) {
	if(d>m) {
		int cnt=0;
		bool con=false;
		for(int l=1;l<=m;++l) for(int r=l;r<=m;++r) {
			int lim=min(r,l+n-1),ty=0;
			for(int i=l;i<=lim;++i) {
				if(t[i]<s[i-l+1]) {
					ty=-1;
					break;
				}
				if(t[i]>s[i-l+1]) {
					ty=1;
					break;
				}
			}
			if(ty==-1) ++cnt;
			if(ty==0) {
				if(r-l+1==n) con=true;
				if(r-l+1<n) ++cnt;
			}
		}
		if(con&&cnt==k) {
			t[d]=0;
			puts(t+1);
			fl=true;
		}
		return;
	}
	t[d]='0';
	dfs(d+1);
	if(fl) return;
	t[d]='1';
	dfs(d+1);
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--) {
		scanf("%d%d%s",&n,&k,s+1);
		fl=false;
		for(m=n;m<=15;++m) {
			dfs(1);
			if(fl) break;
		}
		if(!fl) puts("Impossible");
	}
	return 0;
}
