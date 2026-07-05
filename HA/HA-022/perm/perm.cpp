#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define maxn 30010
int mp[maxn];
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> ans;
	memset(mp,0,sizeof(mp));
	int be=0,val=n-1;
	for(int i=n-1;i>=1;i--){
		int cur=query(i-1,i);
		if(cur==be){
			while(mp[val]) val--;
			ans[i]=val;
			mp[val]=1;
		}
		else{
			be=cur;
			ans[i]=be;
			mp[be]=1;
		}
	}
	ans[0]=0;
	return ans;
}
