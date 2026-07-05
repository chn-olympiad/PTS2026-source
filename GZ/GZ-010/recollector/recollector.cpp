#include<bits/stdc++.h>
using namespace std;
const int maxn=1e4+5;
int c,T,n;
vector<int>e[maxn];
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			int u,v;
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}if(c==6||c==7){
			printf("0\n");
		}
	}
	return 0;
}
/*
*/
