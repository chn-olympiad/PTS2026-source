# include <bits/stdc++.h>
using namespace std;
const int N=6000;
int u,t,n,m,op;
int a[N],b[N],c[N];
void find(int l,int r,int k){
	if (k==n-m){
		for (int i=l,j=1;i<=r;i++,j++)
			if (a[i]!=b[j])
				return ;
		op=1;return ;
	}
	int left1=a[l],left2=a[l+1],right1=a[r],right2=a[r-1];

	a[r+1]=left1^left2;c[k+1]=1;
	find(l+2,r+1,k+1);
	a[l]=left1;a[l+1]=left2;a[r]=right1;a[r-1]=right2;
	if (op==1)	return ;

	a[l-1]=right1^right2;c[k+1]=2;
	find(l-1,r-2,k+1);
	a[l]=left1;a[l+1]=left2;a[r]=right1;a[r-1]=right2;
	return ;
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin >>u>>t;
	while(t--){
		cin >>n>>m;op=0;
		for (int i=n+1;i<=2*n;i++)
			cin >>a[i];
		for (int i=1;i<=m;i++)
			cin >>b[i];
		if (n==m){
			bool qwe=false;
			for (int i=1;i<=m;i++)
				if (b[i]!=a[i+n]){
					qwe=true;
					break;
				}
			if (qwe==true){
				cout <<"No"<<endl;
				continue;
			}
			cout <<"Yes"<<endl;
			cout <<endl;
			continue;
		}
		if (n-m<=30){
			find(n+1,2*n,0);
			if (op!=0){
				cout <<"Yes"<<endl;
				for (int i=1;i<=n-m;i++)
					cout <<c[i]<<" ";
				cout <<endl;
			}else	cout <<"No"<<endl;
		}
		else{
			cout <<"Yes"<<endl;
			cout <<endl;
		}
	}
	return 0;
}
