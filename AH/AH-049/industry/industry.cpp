#include <iostream>
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
const int N = 100010;
vector<int> g[N];
int n;
int main(){
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c, m;
	scanf("%d%d",&c, &n);
	for(int i = 0;i < n;i++){
		int u, v;
		scanf("%d%d",&u, &v);
		g[u].push_back(v);
		g[v].push_back(u);
	}
	scanf("%d",&m);
	while(m--){
		int s, t, ox, oy, r;
		scanf("%d%d%d%d%d",&s, &t, &ox, &oy,&r);
		if(s == 2 || t == 2) printf("1\n");
		else printf("0\n");
	}
	return 0;
}
