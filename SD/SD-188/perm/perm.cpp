#include <bits/stdc++.h>
#include "perm.h"
#define pb push_back
using namespace std;

const int N = 3e4 + 5;

int C,n,zeo,a[N],cnt[15],per[15],lim[15][15];

void init(int c,int t){C = c;}

int query(int l,int r);

vector<int> perm(int NN){
	n = NN,zeo = 0;
//	if (1 <= C && C <= 3){
		memset(lim,0,sizeof(lim));
		for (int r = n - 2;~r;--r){
			int cur = query(0,r);
			if (!cur){zeo = r + 1;break;}
		}lim[zeo][zeo] = 1;
		for (int l = 0;l <= zeo;++l){
			for (int r = zeo;r < n;++r) lim[l][r] = query(l,r);
		}for (int i = 0;i < n;++i) per[i] = i + 1;
		vector<int> cur;
		do{
			if (per[zeo]) continue;
			for (int i = 0;i < n;++i) a[i] = per[i];
			bool fleg = 1;
			for (int l = 0;l <= zeo;++l){
				int mex = 0;
				for (int i = 0;i < n;++i) cnt[i] = 0;
				for (int r = zeo;r < n;++r){
					cnt[a[r]] = 1;
					while (cnt[mex]) ++mex;
					if (mex != lim[l][r]){fleg = 0;break;}
				}if (!fleg) break;
			}if (fleg){
				cur.clear();
				for (int i = 0;i < n;++i) cur.pb(a[i]);
				return cur;
			}
		}while (next_permutation(per,per + n)); 
//	}
}
