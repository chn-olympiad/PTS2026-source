#include<bits/stdc++.h>
using namespace std;
int c,t,n,m,a[505],b[255],ans[255],vva[255],l,r,ly[1005],yl;
void check(){
	yl=1;
	for(int i=1;i<=m;i++){
		if(b[i]!=ly[i+l-1]){
			yl=0;
			break;
		}
	}
	if(yl)for(int i=1;i<=n-m;i++)vva[i]=ans[i];
	return;
}
void dfs(int x){
	if(x==n-m+1){
		check();
		return;
	}
	ans[x]=1;
	int op1=ly[l],op2=ly[l+1];
	ly[++r]=ly[l]^ly[l+1];
	l+=2;
	dfs(x+1);
	ly[r]=0;
	r--;
	l-=2;
	ly[l]=op1,ly[l+1]=op2;
	if(yl)return;
	ans[x]=2;
	op1=ly[r],op2=ly[r-1];
	ly[--l]=ly[r]^ly[r-1];
	r-=2;
	dfs(x+1);
	ly[l]=0;
	l++;
	r+=2;
	ly[r]=op1,ly[r-1]=op2;
	return;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>m;
		l=250;
		r=l+n-1;
		for(int i=1;i<=n;i++)cin>>a[i],ly[i+l-1]=a[i];
		for(int i=1;i<=m;i++)cin>>b[i];
		if(c>=1&&c<=2){
			yl=0;
			for(int i=1;i<=n-m;i++)ans[i]=0,vva[i]=0;
			dfs(1);
			if(yl){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<vva[i]<<" ";
				cout<<"\n";
			}else cout<<"No\n";
		}else if(c==3||m==1){
			int cz=0;
			for(int i=1;i<=n;i++)cz^=a[i];
			if(cz!=b[1])cout<<"No\n";
			else{
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}
		}else{
			for(int i=1;i<=n;i++)a[i+n]=a[i];
			for(int i=1,zz;i<=n;i++){
				zz=1;
				yl=1;
				for(int j=1;j<=m;j++)ly[j]=b[j];
				for(int j=1;j<=m;j++){
					while(zz<=n&&((b[j]^a[i+zz])!=0))b[j]^=a[i+zz],zz++;
					b[j]^=a[i+zz],zz++;
					if(b[j]!=0||(zz>n&&j<m)){
						yl=0;
						break;
					}
				}
				for(int j=1;j<=m;j++)b[j]=ly[j];
				if(yl)break;
			}
			if(yl){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;i++)cout<<"1 ";
				cout<<"\n";
			}else cout<<"No\n";
		}
	}
	return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3 
*/
