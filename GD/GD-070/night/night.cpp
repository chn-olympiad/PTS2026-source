#include <bits/stdc++.h>
using namespace std;
int cc,tt,n,m,a[1010],b[1010],ans[1010],l,r,q[2010];
int dfs(int k){//cout<<k<<endl;
	if(n-m<k){
		int tag=1;
		for(int i=1;i<=m;i++){
			if(q[l+i-1]!=b[i]) tag=0;
			//cout<<q[l+i-1];
			
		}//cout<<endl;
		if(tag){
			return true ;
		}
		return false ;
	}
	int x=q[l];l++;
	int y=q[l];l++;
	q[++r]=x^y;
	ans[k]=1;
	if(dfs(k+1)) return true;
	r--;
	q[--l]=y;q[--l]=x;
	x=q[r];r--;
	y=q[r];r--;
	q[--l]=x^y;
	ans[k]=2;
	if(dfs(k+1)) return true;
	l++;
	q[++r]=y;q[++r]=x;
	return false ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>cc>>tt;
	while(tt--){
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		if(n<=16){
			l=1000;r=l-1;
			for(int i=1;i<=n;i++) q[++r]=a[i];
			if(dfs(1)){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("%d ",ans[i]);
				printf("\n");
			}else printf("No\n");
			continue ;
		}
		if(m==1){
			int tmp=0;
			for(int i=1;i<=n;i++) tmp^=a[i];
			if(tmp==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;i++) printf("1 ");
				printf("\n");
			}
			continue ;
		}
		if(m==2){
			for(int i=1;i<=n;i++){
				
			}
		}
	}
	return 0;
}

