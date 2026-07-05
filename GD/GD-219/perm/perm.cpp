#include<bits/stdc++.h>
#include "perm.h"

using namespace std;

vector<int> ans, st(40006);

int query(int l, int r);

vector<int> perm(int n){
	int an[n];
	for (int i=0; i<n; i++) an[i]=-1;
	ans.clear();
	st.clear();
	int ll=0, rr=0;
	for (int i=0; i<n; i++) {
		if (query(i, i) == 1) {
			an[i] = 0;
			st[0] = 1;
			ll = i;
			rr = i;
		}
	}
	
	int point=1, tl=ll, tr=rr;
	while ((tl>0) || (tr<n-1)){
		if (tl>0){
			tl--;
			int t = query(tl, rr);
			if (t != point){
				an[tl] = point;
				st[point] = 1;
				point = t;
				ll = tl;
				tr = rr;
			}
		}
		if (tr<n-1){
			tr++;
			int t = query(ll, tr);
			if (t != point){
				an[tr] = point;
				st[point] = 1;
				point = t;
				rr = tr;
				tl = ll;
			}
		}
	}
	
	int a=0, b=0;
	while (a<n){
		while (st[a]) a++;
		while (an[b]!=-1) b++;
	an[b++] = a++;
	}

	ans = vector<int> (an, an+n);
//	for (int i=0; i<n; i++) cout << ans[i] << ' ';
//		cout << endl;
	
	return ans;
}

void init(int c, int t){
	return; 
}



