#include<bits/stdc++.h>
using namespace std;
int a[260],b[260];
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,t;
	while(t--){
		int n,m;
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++)
			scanf("%d",&a[i]);
		for(int i=1;i<=m;i++)
			scanf("%d",&b[i]);
		int lena=n,lenb=m;
		int cmp=0,num=0;
		while(lena>lenb){
			num++;
			if(num>lena-lenb){
				cmp=1;
				break;
			}
			lena--;
		} 
		for(int i=1;i<=lena;i++)
			if(a[i]!=b[i]){
				cmp=1;
				break;
			}
		if(cmp==0) printf("Yes\n\n");
		else printf("No\n");
	}
	return 0;
}
