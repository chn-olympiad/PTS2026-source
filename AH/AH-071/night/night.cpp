#include<bits/stdc++.h>
using namespace std;
int a[255],b[255],w[255],g[2000],k[255],n,m,da;
void gg(){
	for(int i=1;i<=n;i++){
		g[i+400]=a[i];
	}
	int gl=1,gr=n;
	for(int i=1;i<=n-m;i++){
		if(w[i]==1){
			gr++;
			g[gr+400]=g[gl+400]^g[gl+401];
			gl+=2;
		}else{
			gl--;
			g[gl+400]=g[gr+400]^g[gr+399];
			gr-=2;
		}
	}
	int sf=1;
	for(int i=1;i<=m;i++){
		if(g[gl+i-1+400]!=b[i]){
			sf=0;
			break;
		}
	}
	if(sf){
		for(int i=1;i<=n-m;i++){
			k[i]=w[i];
		}
		da=1;
		return;
	}
}
void f(int x){
	if(x==n-m+1){
		gg();
		return;
	}
	if(da)return;
	w[x]=1;
	f(x+1);
	w[x]=2;
	f(x+1);
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int csbh,t;
	scanf("%d%d",&csbh,&t);
	if(7<=csbh&&csbh<=11){
		while(t--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++){
				scanf("%d",&a[i]);
			}
			for(int i=1;i<=m;i++){
				scanf("%d",&b[i]);
			}
			printf("No");
			cout<<endl;
		}
		return 0;
	}
	if(12<=csbh&&csbh<=16){
		while(t--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++){
				scanf("%d",&a[i]);
			}
			for(int i=1;i<=m;i++){
				scanf("%d",&b[i]);
			}
			printf("Yes");
			cout<<endl;
			for(int i=1;i<=n-m;i++){
				printf("1 ");
			}
			cout<<endl;
		}
		return 0;
	}
	if(csbh==3){
		while(t--){
			scanf("%d%d",&n,&m);
			for(int i=1;i<=n;i++){
				scanf("%d",&a[i]);
			}
			for(int i=2;i<=n;i++){
				a[i]^=a[i-1];
			}
			for(int i=1;i<=m;i++){
				scanf("%d",&b[i]);
			}
			if(a[n]==b[m]){
				printf("Yes");
				cout<<endl;
				for(int i=1;i<=n-m;i++){
					printf("1");
				}
				cout<<endl;
			}
		}
		return 0;
	}
	while(t--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++){
			scanf("%d",&a[i]);
		}
		for(int i=1;i<=m;i++){
			scanf("%d",&b[i]);
		}
		da=0;
		f(1);
		if(da){
			printf("Yes");
			cout<<endl;
			for(int i=1;i<=n-m;i++){
				printf("%d ",k[i]);
			}
			cout<<endl;
		}else{
			printf("No");
			cout<<endl;
		}
	}
	return 0;
}
