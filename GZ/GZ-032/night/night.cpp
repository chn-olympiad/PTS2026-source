//GZ-032 ¹óÑôÒ»ÖÐ Ñî¾ûº­
#include<bits/stdc++.h>
using namespace std;
const int N=1000;
int c,T;
int n,m,a[N],b[N],pr[N],top,wei;
bool flag;
void dfs(int x){
	//cout<<x<<":"<<top<<" "<<wei<<endl;
	if(x==n-m+1){
		bool t=1;
		for(int i=top,j=1;j<=m,i<=wei;i++,j++){
			if(a[i]!=b[j]){
				t=0;
				break;
			}
		}
		if(t){
			flag=1;
			//cout<<top<<" "<<wei<<endl;
			//for(int i=top;i<=wei;i++)	cout<<a[i]<<" ";
			//cout<<endl;
			cout<<"Yes"<<endl;
			for(int i=1;i<x;i++)	cout<<pr[i]<<" ";
			cout<<endl;
		}
		return ;
	}
	pr[x]=1;
	int s=a[top]^a[top+1];
	int v1=a[top],v2=a[top+1];
	top+=2;
	wei++;
	a[wei]=s;
	//cout<<x<<"-->"<<x+1<<":"<<top<<" "<<wei<<endl;
	dfs(x+1);
	if(flag)	return ;
	pr[x]=2;
	wei--;
	top-=2;
	a[top]=v1,a[top+1]=v2;
	s=a[wei]^a[wei-1];
	v1=a[wei],v2=a[wei-1];
	wei-=2;
	top--;
	a[top]=s;
	//cout<<x<<"-->"<<x+1<<":"<<top<<" "<<wei<<endl;
	dfs(x+1);
	top++;
	wei+=2;
	a[wei]=v1;
	a[wei-1]=v2;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>c>>T;
	while(T--){
		flag=0;
		cin>>n>>m;
		top=n+1,wei=n+n;
		for(int i=top;i<=wei;i++)
			cin>>a[i];
		for(int i=1;i<=m;i++)	cin>>b[i];
		dfs(1);
		if(!flag)	cout<<"No"<<endl;
	}
    return 0;
}

