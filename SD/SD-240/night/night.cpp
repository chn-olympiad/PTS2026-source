#include<bits/stdc++.h>
using namespace std;
int a[5005],b[5005];
struct node{
	int l,r,a;
}c[5005];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,t;
	cin>>C>>t;
//	cout<<C<<" "<<t<<endl;
	while(t--){
		int n,m;
		cin>>n>>m;
		for(int i=1;i<=n;i++)scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)scanf("%d",&b[i]);
//		cout<<n<<" "<<m<<endl;
//		for(int i=1;i<=n;i++)cout<<a[i]<<" ";
//		cout<<endl;
//		for(int i=1;i<=m;i++)cout<<b[i]<<" ";
		if(m==1){
			for(int i=2;i<=n;i++)a[1]^=a[i];
			if(a[1]==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)printf("1 ");
				printf("\n");
			}
			else printf("No\n");
			continue;
		}
		int d=0;
		if(n==m){
			int w=1;
			for(int i=1;i<=n;i++){
				if(a[i]!=b[i]){
					w=0;
					break;
				}
			}
			if(w)printf("Yes\n\n");
			else printf("No\n");
			continue;
		}
		for(int s=0;s<(1<<(n-m));s++){
			int tp=1,tail=n,num=n,flag=1;
			for(int i=1;i<=n;i++)c[i].l=i-1,c[i].r=i+1,c[i].a=a[i];
			for(int i=0;i<n-m;i++){
				if((1<<i)&s){
					int k=c[tail].a^c[c[tail].l].a;
					tail=c[c[tail].l].l;
					num++;
					c[num].r=tp;
					c[num].a=k;
					c[tp].l=num;
					tp=num;
				}
				else{
					int k=c[tp].a^c[c[tp].r].a;
					tp=c[c[tp].r].r;
					num++;
					c[num].l=tail;
					c[num].a=k;
					c[tail].r=num;
					tail=num;
				}
			}
			int z=1;
			while(tp!=tail){
				if(c[tp].a!=b[z]){
					flag=0;
					break;
				}
				z++;
				tp=c[tp].r;
			}
			if(c[tp].a!=b[z])flag=0;
			if(flag){
				printf("Yes\n");
				d=1;
				for(int i=0;i<n-m;i++){
					if((1<<i)&s)printf("2 ");
					else printf("1 ");
				}
				printf("\n");
				break;
			}
		}
		if(!d)printf("No\n");
	}
	return 0;
}

