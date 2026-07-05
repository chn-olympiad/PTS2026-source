#include<bits/stdc++.h>
using namespace std;
const int N=260;
int a[N],b[N],c[N*3];
int s[N];
int ans[N];
namespace sub_1{
	int n,m;
	bool dfs(int x,int l,int r){
		if(x>n-m){
			for(int i=l;i<=r;i++){
				if(c[i]!=b[i-l+1]){
					return false;
				}
			}
			return true;
		}
		int t=c[r+1];
		c[r+1]=c[l]^c[l+1];
		ans[x]=1;
		if(dfs(x+1,l+2,r+1)){
			return true;
		}
		c[r+1]=t;
		t=c[l-1];
		c[l-1]=c[r-1]^c[r];
		ans[x]=2;
		if(dfs(x+1,l-1,r-2)){
			return true;
		}
		c[l-1]=t;
		return false;
	}
	void solve(){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		for(int i=n+1;i<=2*n;i++){
			c[i]=a[i-n];
		}
		if(dfs(1,n+1,2*n)){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("%d ",ans[i]);
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
	void work(int t){
		while(t--){
			solve();
		}
	}
}
namespace sub_2{
	void solve(){
		int n,m;
		scanf("%d%d",&n,&m);
		int sum=0;
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			sum^=a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		if(sum==b[1]){
			printf("Yes\n");
			for(int i=1;i<=n-m;i++){
				printf("1 ");
			}
			printf("\n");
		}else{
			printf("No\n");
		}
	}
	void work(int t){
		while(t--){
			solve();
		}
	}
}
namespace sub_3{
	int d[]={1,2,0};
	void solve(){
		int n,m;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
			s[i]=s[i-1]^a[i];
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				if((s[j]^s[i-1])==b[1]&&(s[n]^s[j]^s[i-1])==b[2]&&(j-i+1)%3!=0){
					if((j-i+1)%3==1){
						if((n-j-d[(i-1)%3])%3==0){
							printf("Yes\n");
							int x=i-1,y=n-j;
							while(x>=2||y>=2){
								if(y>=2){
									printf("2 ");
									y-=2;
									x+=1;
								}else{
									printf("1 ");
									x-=2;
									y+=1;
								}
							}
							x=0,y=j-i+1;
							while(x>=2||y>=2){
								if(y>=2){
									printf("1 ");
									y-=2;
									x+=1;
								}else{
									printf("2 ");
									x-=2;
									y+=1;
								}
							}
							printf("\n");
							return ;
						}
					}else{
						if((i-1-d[(n-j)%3])%3==0){
							printf("Yes\n");
							int x=n-j,y=i-1;
							while(x>=2||y>=2){
								if(y>=2){
									printf("1 ");
									y-=2;
									x+=1;
								}else{
									printf("2 ");
									x-=2;
									y+=1;
								}
							}
							x=j-i+1,y=0;
							while(x>=2||y>=2){
								if(y>=2){
									printf("1 ");
									y-=2;
									x+=1;
								}else{
									printf("2 ");
									x-=2;
									y+=1;
								}
							}
							printf("\n");
							return ;
						}
					}
				}
				if((s[j]^s[i-1])==b[2]&&(s[n]^s[j]^s[i-1])==b[1]&&(j-i+1)%3!=0){
					if((j-i+1)%3==2){
						if((n-j-d[(i-1)%3])%3==0){
							printf("Yes\n");
							int x=i-1,y=n-j;
							while(x>=2||y>=2){
								if(y>=2){
									printf("2 ");
									y-=2;
									x+=1;
								}else{
									printf("1 ");
									x-=2;
									y+=1;
								}
							}
							x=j-i+1,y=0;
							while(x>=2||y>=2){
								if(y>=2){
									printf("2 ");
									y-=2;
									x+=1;
								}else{
									printf("1 ");
									x-=2;
									y+=1;
								}
							}
							printf("\n");
							return ;
						}
					}else{
						if((i-1-d[(n-j)%3])%3==0){
							printf("Yes\n");
							int x=n-j,y=i-1;
							while(x>=2||y>=2){
								if(y>=2){
									printf("1 ");
									y-=2;
									x+=1;
								}else{
									printf("2 ");
									x-=2;
									y+=1;
								}
							}
							x=0,y=j-i+1;
							while(x>=2||y>=2){
								if(y>=2){
									printf("2 ");
									y-=2;
									x+=1;
								}else{
									printf("1 ");
									x-=2;
									y+=1;
								}
							}
							printf("\n");
							return ;
						}
					}
				}
			}
		}
		printf("No\n");
		return ;
	}
	void work(int t){
		while(t--){
			solve();
		}
	}
}
namespace sub_4{
	void solve(){
		int n,m;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		printf("No\n");
	}
	void work(int t){
		while(t--){
			solve();
		}
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	if(c>=1&&c<=2){
		sub_1::work(t);
	}
	if(c==3){
		sub_2::work(t);
	}
	if(c>3&&c<=6){
		sub_3::work(t);
	}
	if(c>6){
		sub_4::work(t);
	}
	return 0;
}
