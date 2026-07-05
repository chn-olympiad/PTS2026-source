#include "perm.h"
#include <bits/stdc++.h>
void init(int c,int t) {return ;}
int query(int l,int r);
std::vector<int> perm(int n) {
	srand(time(0));
	std::vector<int> res; int p[30005],L[30005],R[30005];
	if (n<=10) {
		int mex[15][15]; bool hav[15];
		for (int i=0;i<n;i++) p[i]=i;
		for (int l=0;l<n;l++)
			for (int r=l;r<n;r++) mex[l][r]=query(l,r);
		do {
			bool flg=1;
			for (int l=0;l<n;l++) {
				for (int r=l;r<n;r++) {
					int now;
					for (int i=0;i<n;i++) hav[i]=0;
					for (int i=l;i<=r;i++) hav[p[i]]=1;
					for (int i=0;i<=n;i++)
						if (!hav[i]) {now=i;break;}
					if (now!=mex[l][r]) {flg=0;break;}
				}
			}
			if (flg) {
				res.clear();
				for (int i=0;i<n;i++) res.push_back(p[i]);
				break;
			}
		}while (std::next_permutation(p,p+n));
	}
	else {
		int l=rand()%n,r=l;
		for (int i=0;i<n;i++) L[i]=0,R[i]=n-1,p[i]=-1;
		while (!(l==0&&r==n-1)) {
			int mex=query(l,r);
			for (int i=0;i<mex;i++) L[i]=std::max(L[i],l),R[i]=std::min(R[i],r);
			if (l==0) r++;
			else if (r==n-1) l--;
			else {
				int typ=rand()%2;
				if (typ) r++;
				else l--;
			}
		}
		for (int i=0;i<n;i++) {
			for (int j=L[i];j<=R[i];j++)
				if (p[j]==-1) {p[j]=i;break;}
		}
		for (int i=0;i<n;i++) res.push_back(p[i]);
	}
	return res;	
}