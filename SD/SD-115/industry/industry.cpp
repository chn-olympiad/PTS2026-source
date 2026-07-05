#include<bits/stdc++.h>
using namespace std;
int x,y,pre[100005],k,s,t,ox,oy,r,c,n,m;
struct node{
	int from,to,next;
}d[200005];
void add(int u,int v){
	d[++k].from=u;
	d[k].to=v;
	d[k].next=pre[u];
	pre[u]=k;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&x,&y);
		add(x,y);
		add(y,x);
	}
	scanf("%d",&m);
	for(int i=1;i<=m;i++){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox==0&&oy==0){
			printf("%d\n",(s+t)%2);
		}
		else{
			printf("%d\n",(s+t)%r);
		}
	}
	return 0;
}
