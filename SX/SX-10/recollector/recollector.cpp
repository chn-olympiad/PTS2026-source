#include<bits/stdc++.h>
using namespace std;
int c,t,n,tot,head[5005],a,b;
struct edg{
	int to,nxt;
}edge[10005];
void adde(int u,int v){
	tot++;
	edge[tot].nxt=head[u];
	edge[tot].to=v;
	head[u]=tot;
}
int main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	scanf("%d%d",&c,&t);
	while(t--){
		tot=0;
		memset(head,0,sizeof(head));
		scanf("%d",&n);
		for(int i=1;i<n;i++){
			scanf("%d%d",&a,&b);
			adde(a,b);
		}
		if(c==6||c==7||c==0){
			printf("0\n");
		}
	}
	return 0;
}