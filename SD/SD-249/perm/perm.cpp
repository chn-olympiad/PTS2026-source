#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int MAXN = 3e4 + 10; 

//vector <int> ans;
int a[MAXN], pre[MAXN], suf[MAXN];
int pos[MAXN], l[MAXN], r[MAXN];
int b[MAXN], N;


bool bok[MAXN];

set <int> s;

vector<int> perm(int n){
	N = n;
	for(int i = 0; i <= n+1; i++)
		bok[i] = false,
		pos[i] = a[i] = -1, l[i] = 1, r[i] = n,
		pre[i] = suf[i] = -1;
	s.clear();
	for(int i = 1; i <= n; i++)
		s.insert(i);
	suf[1] = pre[n] = n;
	int p0 = -1;
	if((pre[1] = query(0,0)) == 0){
		int L = 1, R = n, mid;
		
		while(L <= R){
			mid = (L+R) >> 1;
			if((pre[mid] = query(1-1, mid-1)) == 0)
				L = mid+1;
			else R = mid-1;
		}
		
		if(mid-1 >= 1 && pre[mid-1] == -1) pre[mid-1] = query(1-1, mid-1-1);
		if(mid-1 >= 1 && pre[mid-1] != 0) p0 = mid-1;
		else {
			if(pre[mid] == -1) pre[mid] = query(1-1, mid-1);
			if(pre[mid] != 0) p0 = mid;
			else {
				if(mid+1 <= n && pre[mid+1] == -1) pre[mid+1] = query(1-1, mid+1-1);
				if(mid+1 <= n && pre[mid+1] != 0) p0 = mid+1;
			}
		}
//		cout << mid << endl;
		
		for(int i = 1; i < p0; i++)
			pre[i] = 0;
		for(int i = p0; i < n; i++){
			if(pre[i] == -1)
				pre[i] = query(1-1, i-1);
		}
//		cout << p0 << endl;
//		p0 = n; 
		for(int i = n; i > p0; i--)
			suf[i] = 0;
		for(int i = p0; i > 1; i--)
			suf[i] = query(i-1, n-1);
		for(int i = 2; i <= n; i++){
			if(pre[i] != pre[i-1]){
				pos[pre[i-1]] = i;
				l[pre[i-1]] = r[pre[i-1]] = i;
				for(int j = pre[i-1]+1; j <= pre[i]-1; j++)
					l[j] = max(l[j], 1), r[j] = min(r[j], i);
			}
		}
		for(int i = n-1; i >= 1; i--){
			if(suf[i] != suf[i+1]){
				pos[suf[i+1]] = i;
				l[suf[i+1]] = r[suf[i+1]] = i;
				for(int j = suf[i+1]+1; j <= suf[i]-1; j++)
					l[j] = max(l[j], i), r[j] = min(r[j], n);
			}
		}
		for(int i = 0; i < n; i++){
			auto tmp = lower_bound(s.begin(), s.end(), l[i]);
			int id = *tmp;
			s.erase(id);
			a[id] = i;
			pos[i] = id;
		}
	}else {
		for(int i = 2; i < n; i++)
			pre[i] = query(1-1, i-1);
		for(int i = 2; i <= n; i++){
			if(pre[i] != pre[i-1]){
				pos[pre[i-1]] = i;
				l[pre[i-1]] = r[pre[i-1]] = i;
				for(int j = pre[i-1]+1; j <= pre[i]-1; j++)
					l[j] = max(l[j], 1), r[j] = min(r[j], i);
			}
		}
		for(int i = 0; i < n; i++){
			auto tmp = lower_bound(s.begin(), s.end(), l[i]);
			int id = *tmp;
			s.erase(id);
			a[id] = i;
			pos[i] = id;
		}
	}
	
//	for(int i = 1; i <= n; i++)
//		cout << a[i] << ' ';
//	cout << endl;
	
	vector <int> ans;
	for(int i = 1; i <= n; i++)
		ans.push_back(a[i]);
	return ans;
}

void init(int c, int t){
	
	return ;
}
