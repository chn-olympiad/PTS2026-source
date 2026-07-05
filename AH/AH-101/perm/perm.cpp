#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t){
    return;
}

std::vector<int> perm(int n){
	bool flag[30005] = {0};
	std::vector <int> la;
	long long st = 0, ll, jj, a[30005] = {0}, ans[30005];
	memset(ans, -1, sizeof(ans));
	for(int i = 1; i < n / 2; i++)
		a[i] = query(i, n - 1);
	for(int i = n / 2; i < n - 1; i++)
		a[i] = query(0, i);
	ans[0] = a[1];
	ans[n - 1] = a[n - 2];
	for(int i = 2; i < n / 2; i++)
		if(a[i] != a[i - 1] && a[i] != -1)
			ans[i - 1] = a[i];
	for(int i = n - 3; i >= n / 2; i--)
		if(a[i] != a[i + 1] && a[i] != -1)
			ans[i + 1] = a[i];
	st = 0;
	while(ans[st] && st < n)
		st++;
	jj = st + 1;
	while(jj < n){
		while(jj < n && !ans[jj])
			jj++;
		for(int i = st; i < jj; i++){
			ll = ans[st - 1];
			while(!flag[ll] && ll >= 0)
				ll--;
			ans[i] = ll;
			flag[ll] = 1;
		}
		st = jj;
		jj++;
	}
	for(int i = 0; i < n; i++)
		la.push_back(ans[i]);
	return la;
}
