#include<bits/stdc++.h>
using namespace std;
int a[205],q[205],n,k;
/*int f(int x,bool sf){
	if(x>=16){
		//u();
		return 0;
	}
	if(sf==16-x&&sf==false){
		q[x]=2;
		f(16,sf);
	}
	q[x]=0;
	f(x+1,sf);
	q[x]=1;
	f(x+1,sf);
	if(sf==false){
		q[x]=2;
		f(x+n,true);
	}
}*/
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int csbh,t;
	scanf("%d%d",&csbh,&t);
	/*if(1<=csnh&&csbh<=3){
		int sr;
		while(t--){
			scanf("%d%d",&n,&k);
			h=0;
			for(int i=1;i<=n;i++){
				scanf("%1d",&sr);
				h=h<<1|sr;
			}
			for(int i=0;i<=(1<<15)-1;i++){
				bool k=true;
				for(int j=0;j<=14-n;j++){
					if(i&(h<<j)==h<<j){
						k=false;
					}
				}
				if(k)continue;
				for(int i=
			}
		}
		return 0;
	}*/
	//if(4<=csbh&&csbh<=6){
		long long xy;
		int w;
		bool gg;
		while(t--){
			scanf("%d%d",&n,&k);
			for(int i=1;i<=n;i++){
				scanf("%1d",&w);
			}
			if(n*(n+1)/2>k){
				printf("Impossible");
				cout<<endl;
				continue;
			}
				long long k1=1ll*k,n1=1ll*n,xh;
				xy=k1/(n1-1)+(n1-2)/2;
				a[0]=0;
				if(xy>=n1){
					xh=(2*xy-n1+2)*(n1-1)/2;
				}else{
					xh=xy*(xy+1)/2;
				}
				while(xh<=k1){
					xy++;
					if(xy>=n1){
						xh=(2*xy-n1+2)*(n1-1)/2;
					}else{
						xh=xy*(xy+1)/2;
					}
				}
				xy--;
				if(xy>=n1){
					xh=(2*xy-n1+2)*(n1-1)/2;
				}else{
					xh=xy*(xy+1)/2;
				}
				a[++a[0]]=xy;
				k1-=xh;
				xy=1;
				xh=1;
				gg=true;
				while(gg){
					gg=false;
					while(xh<=k1){
						xy++;
						if(xy>=n1){
							xh=(2*xy-n1+2)*(n1-1)/2;
						}else{
							xh=xy*(xy+1)/2;
						}
						gg=true;
					}
					xy--;
					if(xy>=n1){
						xh=(2*xy-n1+2)*(n1-1)/2;
					}else{
						xh=xy*(xy+1)/2;
					}
					a[++a[0]]=xy;
					k1-=xh;
					xy=1;
					xh=1;
				}
			for(int j=1;j<=a[1];j++){
				printf("0");
			}
			for(int i=2;i<a[0];i++){
				printf("1");
				for(int j=1;j<=a[i];j++){
					printf("0");
				}
			}
			cout<<endl;
		}
		return 0;
	//}
	/*if(7<=csbh&&csbh<=9){
		int w,n1,k1,gg;
		while(t--){
			scanf("%d%d",&n,&k);
			for(int i=1;i<=n;i++){
				scanf("%1d",&w);
			}
			n1=k-n*(n+1)/2+1;
			if(n1<0){
				printf("Impossible");
				cout<<endl;
				continue;
			}
			k1=(n1-1)/n+1;
			gg=k1*n-n1;
			if(gg>k1){
				printf("Impossible");
				cout<<endl;
				continue;
			}
			for(int i=1;i<=n+gg;i++){
				printf("1");
			}
			for(int i=1;i<=k1;i++){
				printf("0");
			}
			cout<<endl;
		}
	}*/
	/*while(t--){
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++){
			scanf("%1d",&k);
			
		}
	}*/
	return 0;
}
