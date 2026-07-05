#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
/*
通过了 perm1,perm2,n=9 
*/

int b[500010];
int c[500010];
int L[500010],R[500010];

void init(int c, int t) {
    return;
}

vector<int> perm(int n) {
    for (int i=0;i<n;i++){
		b[i] = -1;
		L[i] = 0,R[i] = n-1;
		c[i] = 0;
	}

	int l = 0,r = n-2,Z = 0,lst = n;

	while(l<=r){
		int Q = query(l,r);
		if(Q==0){
			Z = r+1;
			b[Z] = 0;
			break;
		}
		//0~Q-1 都在l~r 之间
		R[Q-1] = min(R[Q-1],r);
		if(Q<lst) b[r+1] = Q;
		--r;
		lst = Q;
	}

	l = 1,r = n-1,lst = n;
	while(l<=r){
		if(l<=Z&&r>=Z){
			int Q = query(l,r);
			//0~Q-1 都在 l~r 之间
			L[Q-1] = max(L[Q-1],l);
			if(Q<lst) b[l-1] = Q;
			++l;
			lst = Q;
		}
		else break;
	}
	for (int i=n-2;i>=0;i--){
		L[i] = max(L[i],L[i+1]);
		R[i] = min(R[i],R[i+1]);
	}
	set<int> st;
	for (int i=0;i<n;i++){
		if(b[i]>=0) c[b[i]] = 1;
		else st.insert(i);
	}
	for (int i=0;i<n;i++){
		if(c[i]==0){
//			cout << L[i] << " " << R[i] << "!\n";
			//找个地方放进去
			int k = *st.lower_bound(L[i]);
			b[k] = i;
			st.erase(k);
		}
	}
	vector<int> ans;
	for (int i=0;i<n;i++) ans.push_back(b[i]);
    return ans;
}

