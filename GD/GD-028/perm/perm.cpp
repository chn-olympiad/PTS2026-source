#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
unsigned p[30009],L[30009],R[30009],l[30009],r[30009];
bool gt[30009];
queue<unsigned>q,q2;
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    for(int i = 1; i <= n; i ++){
    	L[i] = R[i] = 0;
    	p[i] = 0;
    	gt[i] = false;
    	l[i] = 1;
    	r[i] = n;
	}
	gt[0] = false;
	l[0] = 1,r[0] = n;
	while(!q.empty())
		q.pop();
	while(!q2.empty())
		q2.pop();
	L[n] = R[1] = n;
	int x = 0;
	for(unsigned i = n - 1; i >= 1; i --){
		L[i] = query(0,i - 1);
		if(L[i] < L[i + 1]){
			p[i + 1] = L[i];
			gt[L[i]] = true;
			for(unsigned j = L[i] + 1; j < L[i + 1]; j ++){
				r[j] = i;
			}
			if(L[i] == 0){
				x = i + 1;
				break;
			}
		}
	}
	for(unsigned i = 2; i < x; i ++){
		R[i] = query(i - 1,n - 1);
		if(R[i] < R[i - 1]){
			p[i - 1] = R[i];
			gt[R[i]] = true;
			for(unsigned j = R[i] + 1;j < R[i - 1]; j ++){
				l[j] = i;
			}
		}
	}
	for(unsigned i = x + 1; i <= n; i ++){
		if(p[i] == 0)
			q.push(i);
	}
	for(unsigned i = x - 1; i > 0; i --){
		if(p[i] == 0)
			q2.push(i);
	}
	for(unsigned i = 0; i < n; i ++){
		if(gt[i])
			continue;
		if(q.empty() || q.front() > r[i])
			p[q2.front()] = i,q2.pop();
		else
			p[q.front()] = i,q.pop();
	}
	vector<int>ans(0);
	for(unsigned i = 1; i <= n; i ++){
		ans.emplace_back(p[i]);
	}
	return ans;
}
