#include<bits/stdc++.h>
using namespace std;
const int N=200010;
int c,n,a,b,cnt,q;
int rt,s,t,o1,o2,r,ans;
int h[N],d[N],f[20][N];
struct AB{
	int x,y,n;
}l[N*2];
int solve(int a,int b){
	if(a==b)return 1;
	if(a==rt||b==rt){
		if(r>1)return 1;
		else return 0;
	}
	if(r>2)return 1;
	return 0;
} 
void in(int x,int y){
	l[++cnt].x=x,l[cnt].y=y;
	l[cnt].n=h[x],h[x]=cnt;
}
void dfs(int a,int p){
	int b;
	d[a]=d[p]+1,f[0][a]=p;
	for(int i=h[a];i;i=l[i].n){
		b=l[i].y;
		if(b==p)continue;
		dfs(b,a);
	}
}
int lca(int a,int b){
	if(d[a]<d[b])swap(a,b);
	for(int i=17;i>=0;i--){
		if(d[f[i][a]]>=d[b])a=f[i][a];
	}
	if(a==b)return a;
	for(int i=17;i>=0;i--){
		if(f[i][a]!=f[i][b])a=f[i][a],b=f[i][b];
	}
	return f[0][a];
}
int dis(int a,int b){
	int c=lca(a,b);
	return d[a]+d[b]-2*d[c]+1;
}
int main(){
//	system("fc industry.out industry.ans");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		scanf("%d%d",&a,&b);
		in(a,b),in(b,a);
	}
	scanf("%d",&q);
	if(c==1){
		if(l[1].x==l[3].y||l[1].x==l[3].x)rt=l[1].x;
		else rt=l[1].y;
		while(q--){
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			if(s==t){
				printf("1\n");
				continue;
			}
			ans=0;
			if(o1){
				if(o2){
					if(s!=rt)swap(s,t);
					if(s==rt){
						ans+=solve(s,t)+solve(t,t)+solve(s,s)+solve(t,s);
					}else{
						ans+=solve(s,t)+solve(rt,t)+solve(t,t);
						ans+=solve(rt,s)+solve(t,s)+solve(s,s); 
						ans+=solve(s,rt)+solve(rt,rt)+solve(t,rt);
					}
				}else{
					if(s==rt||t==rt){
						ans+=solve(s,t)+solve(t,t);
					}else{
						ans+=solve(s,t)+solve(rt,t)+solve(t,t);
					} 
				}
			}else{
				if(o2){
					if(s==rt||t==rt){
						ans+=solve(s,t)+solve(s,s);
					}else{
						ans+=solve(s,t)+solve(s,rt)+solve(s,s);
					}
				}else{
					ans+=solve(s,t);
				}
			}
			printf("%d\n",ans);
		}
	}else{
		dfs(1,0);
		for(int i=1;i<=17;i++){
			for(int j=1;j<=n;j++){
				f[i][j]=f[i-1][f[i-1][j]];
			}
		}
		while(q--){
			scanf("%d%d%d%d%d",&s,&t,&o1,&o2,&r);
			if(s==t){
				printf("1\n");
				continue;
			}
			if(o1){
				if(o2)printf("%d\n",dis(s,t));
				else printf("1\n");
			}else{
				if(o2)printf("1\n");
				else printf("0\n"); 
			}
		}
	}
	return 0;
} 
