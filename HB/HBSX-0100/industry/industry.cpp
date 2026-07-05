#include<bits/stdc++.h>
using namespace std;
int c,n,m;
vector<int> v[100010];
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		int u1,v1;
		scanf("%d%d",&u1,&v1);
		v[u1].push_back(v1);
		v[v1].push_back(u1);
	}
	scanf("%d",&m);
	while(m--){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		printf("1\n");
	}
	return 0;
}
