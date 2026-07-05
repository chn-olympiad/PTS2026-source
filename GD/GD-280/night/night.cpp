#include<bits/stdc++.h>
using namespace std;
int a[259],b[259],cc[2009];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t,n,m;
	cin>>c>>t;
	if(c==1||c==2){
		while(t--){
			scanf("%d%d",&n,&m);
			int hd=751,tl=750+n;
			for(int i=1;i<=n;i++){
				scanf("%d",&a[i]);
				cc[i+750]=a[i];
			}
			for(int i=1;i<=m;i++){
				scanf("%d",&b[i]);
			}
			int fl=0;
			for(int i=0;i<(1<<(n-m));i++){
				for(int i=1;i<=n;i++){
					cc[i+750]=a[i];
				}
				hd=751,tl=750+n;
				for(int j=0;j<n-m;j++){
					if((i>>j)&1){
						tl++;
						cc[tl]=cc[hd]^cc[hd+1];
						hd+=2;
					}else{
						hd--;
						cc[hd]=cc[tl]^cc[tl-1];
						tl-=2;
					}
					//for(int j=1;j<=tl-hd+1;j++){
					//	printf("%d ",cc[hd-1+j]);
					//}
					//printf("* ");
				}
				bool bb=0;
				for(int j=1;j<=m;j++){
					//printf("%d ",cc[hd-1+j]);
					if(cc[hd-1+j]!=b[j]){
						bb=1;
					}
				}
				//putchar('\n');
				if(!bb){
					puts("Yes");
					for(int j=0;j<n-m;j++){
						if((i>>j)&1){
							putchar('1');
						}else{
							putchar('2');
						}
					putchar(' ');
					}
					putchar('\n');
					fl=1;
					break;
				}
			}
			if(!fl)puts("No");
		}
	}else if(c==3){
		while(t--){
			scanf("%d%d",&n,&m);
			int k=0;
			for(int i=1;i<=n;i++){
				scanf("%d",&a[i]);
				k^=a[i];
			}
			for(int i=1;i<=m;i++){
				scanf("%d",&b[i]);
			}
			if(k==b[1]){
				puts("Yes");
				for(int j=0;j<n-m;j++){
					putchar('1');
					putchar(' ');
				}
				putchar('\n');
			}
		}
	}
	return 0;
}
