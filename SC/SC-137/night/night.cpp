#include<bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define pli pair<ll,int>
#define pil pair<int,ll>
#define fi first
#define se second
#define ptc putchar
using namespace std;
const int N=255;
int c,t;
int n,m;
int a[N],b[N];
int l[N];
int len;
int ans[N];
bool flag=0;
void dfs(int now){
	if(flag){
		return;
	}
	if(now==n-m+1){
		for(int i=1;i<=m;i++){
			if(l[i]!=b[i]){
				return;
			}
			if(i==m){
				flag=1;
			}
		}
		return;
	}
	if(flag){
		return;
	}
	int p[N];
	for(int i=1;i<=n-now+1;i++){
		p[i]=l[i];
	}
	l[1]=p[n-now]^p[n-now+1];
	for(int i=2;i<=n-now;i++){
		l[i]=p[i-1];
	}
	ans[++len]=2;
	dfs(now+1);
	if(flag){
		return;
	}
	--len;
	l[n-now]=p[1]^p[2];
	for(int i=1;i<n-now;i++){
		l[i]=p[i+2];
	}
	ans[++len]=1;
	dfs(now+1);
	if(flag){
		return;
	}
	--len;
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%d%d",&c,&t);
	if(c==1||c==2){
		while(t--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++){
				scanf("%d",a+i);
				l[i]=a[i];
			}
			for(int i=1;i<=m;i++){
				scanf("%d",b+i);
			}
			flag=0;
			len=0;
			dfs(1);
			if(flag){
				puts("Yes");
				for(int i=1;i<=len;i++){
					printf("%d ",ans[i]);
				}
				ptc('\n');
			}
			else{
				puts("No");
			}
		}
		return 0;
	}
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",a+i);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",b+i);
		}
		if(n==m){
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					puts("No");
				}
				if(i==n){
					puts("Yes");
					ptc('\n');
				}
			}
		}
		else{
			int xor1=0,xor2=0; 
			for(int i=1;i<=n;i++){
				xor1^=a[i];
			}
			for(int i=1;i<=m;i++){
				xor2^=b[i];
			}
			if(xor1!=xor2){
				puts("No");
			}
			else{
				puts("Yes");
				for(int i=1;i<=n-m;i++){
					printf("1 ");
				}
				ptc('\n');
			}
		}
	}
	return 0;
}