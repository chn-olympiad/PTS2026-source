#include<bits/stdc++.h>
using namespace std;
int C,T,n,k,w,f,t,z,o;
char s[205],a[205];
void dfs(int d,int x){
	if(o==1) return;
	if(d>x){
		f=z=0;
		for(int i=1;i+n-1<=x;i++){
			t=0;
			for(int j=1;j<=n;j++)
				if(s[j]!=a[i+j-1]){t=1;break;}
			if(!t){f=1;break;}
		}
		if(!f) return;
		for(int i=1;i<=x;i++)
			for(int j=1;j<x-i+2;j++){
				t=0;
				for(int u=j,v=1;v<=min(i,n);u++,v++){
					if(a[u]<s[v]){t=1;break;}
					if(a[u]>s[v]){t=2;break;}
				}
				if(!t){
					if(i>=n) t=2;
					else t=1;
				}
				if(t==1) z++;
			}
		if(z==k){
			for(int i=1;i<=x;i++) cout<<a[i];
			putchar('\n'),o=1;
		}
		return;
	}
	a[d]='1',dfs(d+1,x);
	a[d]='0',dfs(d+1,x);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--){
		cin>>n>>k>>s+1,w=n+1,o=0;
		for(int i=n+1;i<=k;i++){
			t=(1+i)*i/2;
			if(t>=k){w=i;break;}
		}
		for(int i=w;i<16;i++){
			dfs(1,i);
			if(o) break;
		}
		if(!o) puts("Impossible");
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
