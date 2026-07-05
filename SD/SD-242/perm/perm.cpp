#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c,int t){
	return;
}
int query(int l,int r);
#define N 30005
int l[N],r[N];
int pl[N],pr[N];
int p[N];
vector<int> perm(int n){
	vector<int> a(n);
	for(int i = 0; i < n; i++){
		a[i] = -1;
		p[i] = -1;
		l[i] = 0;
		r[i] = n - 1;
		pl[i] = 0;
		pr[i] = n - 1;
	}
	int minn = n;
	for(int i = 1; i < n; i++){
		int x = query(i,n - 1);
		if(x < minn){
			a[i - 1] = x;
			p[x] = i - 1;
			l[i - 1] = r[i - 1] = x;
			if(minn != n){
				for(int j = x + 1; j < minn; j++){
					pl[j] = i;
				}			
			}
			minn = x;
		}else{
			l[i - 1] = max(l[i],minn + 1);
		}
		if(x == 0){
			break;
		}
	}
	minn = n;
	for(int i = n - 2; i >= 0; i--){
		if(a[i + 1] == 0){
			if(minn > 0){
				for(int j = 1; j < minn; j++){
					pr[j] = i;
				}
			}
			break;
		}
		int x = query(0,i);
		if(x < minn){
			a[i + 1] = x;
			p[x] = i + 1;
			l[i + 1] = r[i + 1] = x;
			if(minn != n){
				for(int j = x + 1; j < minn; j++){
					pr[j] = i;
				}			
			}
			minn = x;
		}else{
			l[i + 1] = max(l[i],minn + 1);
		}
		if(x == 0){
		    break;
		}
	}
	for(int i = 0; i < n; i++){
		if(p[i] == -1 && (pl[i] > 0 || pr[i] < n - 1) && pl[i] <= pr[i]){
			for(int j = pl[i]; j <= pr[i]; j++){
				if(a[j] == -1 && l[j] <= i && r[j] >= i){
					a[j] = i;
					p[i] = j;
					l[j] = i;
					r[j] = i;
					break;
				}
			}
		}
	}
	for(int i = 0; i < n; i++){
		if(a[i] == -1){
			while(p[r[i]] != -1){
				--r[i];
			}
			a[i] = r[i];
			p[r[i]] = i;
		}
	}
	return a;
}
