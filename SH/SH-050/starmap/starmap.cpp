#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	int cnt[505],sum=0;
	memset(cnt,0,sizeof(cnt));
    for(int x:u) cnt[x]++;
    for(int x:v) cnt[x]++;
    for(int i=1;i<=n;i++)
		sum+=min((n-1-cnt[i])%(k-1),(k-1)-(n-1-cnt[i])%(k-1));
	report(n*(n-1)/2-sum/2);
	return;
}
