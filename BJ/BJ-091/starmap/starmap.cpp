#include "starmap.h"
#include <bits/stdc++.h>
int T,now=0;
void init(int c,int t) {T=t; return;}
std::vector<int> random(int n,int len) {
	int a[502],l,r; std::vector<int> res; a[0]=0;
	for (int i=1;i<=len;i++) {
		l=a[i-1]+1,r=n-len+i;
		a[i]=1ll*rand()*rand()%(r-l+1)+l;
	}
	for (int i=1;i<=len;i++) res.push_back(a[i]);
	return res;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v) {
	srand(time(0));
	int res=m,tot=0; std::vector<std::vector<int> > inv; std::vector<int> s;
	std::unordered_map<int,bool> e[502];
	for (int i=1;i<=n;i++) e[i].clear();
	for (int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	double up=6.0/T-0.05; 
	while (clock()<(now+1)*up*CLOCKS_PER_SEC) {
		if (tot==p) break;
		s=random(n,k); int cnt=0;
		for (int i=0;i<k;i++)
			for (int j=i+1;j<k;j++) cnt+=e[s[i]][s[j]];
		if (k*(k-1)/2-cnt>cnt) {
			inv.push_back(s); tot++;
			for (int i=0;i<k;i++) {
				for (int j=i+1;j<k;j++) {
					if (e[s[i]][s[j]]) e[s[i]][s[j]]=e[s[j]][s[i]]=0;
					else e[s[i]][s[j]]=e[s[j]][s[i]]=1;
				}
			}
			res-=cnt; res+=(k*(k-1)/2-cnt);
		}
	}
	report(res); int siz=inv.size();
	for (int i=0;i<siz;i++) invert(inv[i]); now++;
}