#include "perm.h"
using namespace std;

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n) {
	vector <int> a;
	bool vis[30005];
	for (int i=1;i<=n;i++) vis[i]=0;
	int s1[30005],s2[30005];
	for (int i=1;i<n-1;i++){
		s1[i]=query(0,i);
		s2[i]=query(i,n-1);
	}
	a[0]=s2[1];vis[a[0]]=1;
	for (int i=1;i<n-1;i++){
		a[i]=max(s1[i-1],s2[i+1]);
		while(!vis[a[i]]) ++a[i];
		vis[a[i]]=1;
	}a[n-1]=s1[n-1];
	return a;
}
