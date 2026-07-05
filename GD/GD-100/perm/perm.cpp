#include<bits/stdc++.h>
#include "perm.h"
#define MAXN 1005
using namespace std;
int a[MAXN][MAXN],ans[MAXN],b[MAXN],c[MAXN],tans,m;
void init(int c,int t){
	return;
} 
void f(int x){
	if(x==m+1){
		bool flag=1;
		//cout<<"!!!\n";
		//for(int i=1;i<=m;i++)cout<<ans[i]<<" ";
		//cout<<"\n";
		for(int i=0;i<m;i++)c[i]=0;
		for(int i=1;i<=m;i++){
			if(!flag)break;
			for(int j=i;j<=m;j++){
				for(int k=i;k<=j;k++){
					c[ans[k]]=1;
				}
				int fans;
				for(int k=0;k<=m;k++){
					if(!c[k]){
						fans=k;
						break;
					}
				}
				//cout<<i<<' '<<j<<' '<<fans<<' '<<a[i][j]<<"\n";
				if(fans!=a[i][j]){
					flag=0;
					break;
				}
				for(int k=i;k<=j;k++){
					c[ans[k]]=0;
				}
			}
		}
		if(flag)tans=1;
		return;
	}
	if(tans)return;
	for(int i=0;i<m;i++){
		if(!b[i]){
			ans[x]=i;
			b[i]=1;
			f(x+1);
			if(tans)return;
			b[i]=0;
		}
	}
}
std::vector<int> perm(int n){
	//freopen("ans.out","w",stdout);
	//for(int i=1;i<=n;i++)b[i]=0,c[i-1]=0;
	for(int i=1;i<=n;i++){
		for(int j=i;j<=n;j++){
			a[i][j]=query(i-1,j-1);
		}
	}
	/*for(int i=1;i<=n;i++){
		if(a[1][i-1]==0&&a[i+1][n]==0){
			ans[i]=0;b[i]=1;c[0]=1;
			//cout<<"0!!!"<<i<<"\n";
			break;
		}
	}
	for(int i=1;i<n;i++){
		for(int j=1;j<=n;j++){
		//	cout<<i<<' '<<j<<' '<<a[1][j-1]<<' '<<a[j+1][n]<<' '<<b[j]<<"\n";
			if(((a[1][j-1]==0&&a[j+1][n]==i)||(a[1][j-1]==i&&a[j+1][n]==0))&&(!b[j])){
				ans[j]=i;
				c[i]=1;
				b[j]=1;
				break;
			}
		}
	}
	int cnt=1;
	for(int i=0;i<n;i++){
		if(!c[i]){
			while(b[cnt])cnt++;
			ans[cnt]=i;b[cnt]=1;c[i]=1;
		}
	}*/
	tans=0;
	for(int i=0;i<n;i++)b[i]=0;
	m=n;
	f(1);
	vector<int>v;
	for(int i=1;i<=n;i++)v.push_back(ans[i])/*,cout<<ans[i]<<' '*/;
	//cout<<"\n";
	return v;
}
