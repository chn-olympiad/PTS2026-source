#include<bits/stdc++.h>
using namespace std;
const int sz=100000;
int c,n,m,u,v,h[sz+5],to[sz*2+5],nxt[sz*2+5],et,du[sz+5];
void adde(int u,int v){
	to[++et]=v;
	nxt[et]=h[u];
	++du[u];
	h[u]=et;
}
int rt,ans;
int s,t,ox,oy,r;
int a[4],b[4],al,bl;
void solve1(){
	for(int i=1;i<=n;i++) if(du[i]==n-1) rt=i;
	while(m--){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox==0) al=1,a[1]=s;
		else{
			if(s==t) al=1,a[1]=s;
			else if(s==rt||t==rt) al=2,a[1]=s,a[2]=t;
			else al=3,a[1]=s,a[2]=rt,a[3]=t;
		}
		if(oy==0) bl=1,b[1]=s;
		else{
			if(s==t) bl=1,b[1]=s;
			else if(s==rt||t==rt) bl=2,b[1]=s,b[2]=t;
			else bl=3,b[1]=s,b[2]=rt,b[3]=t;
		}
		ans=0;
		for(int i=1;i<=al;i++)
			for(int j=1;j<=bl;j++){
				if(a[i]==b[j]) ++ans;
				else if(1+(a[i]!=rt)+(b[j]!=rt)<=r) ++ans;
			}
		printf("%d\n",ans);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		adde(u,v),adde(v,u);
	}
	scanf("%d",&m);
	if(c==1) solve1();
	return 0;
}
