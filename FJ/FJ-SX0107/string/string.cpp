#include <bits/stdc++.h>
using namespace std;
int c,t,n,k,tp;
char a[100000],b[100005];
int cd(int f){
	for(int i=f;i<f+n;i++)if(a[i-f+1]!=b[i])return 0;
	return 1;
}
int che(int f,int l){//0101
	for(int i=f,j=1;i<=l;i++,j++){
		
		if((int)b[i]>(int)a[j])return 0;
		if((int)b[i]<(int)a[j])return 1;
		if(j>n)return 0;
	}
	if(l-f+1>=n)return 0;
	return 1;
}
int jc(int mb){
	int gs=0;
	for(int i=1;i<=mb;i++){
		for(int j=i;j<=mb;j++){
			gs+=che(i,j);
			//if(che(i,j)==1&&mb==4&&b[1]=='0'&&b[2]=='1'&&b[3]=='0'&&b[4]=='1')cout<<i<<" "<<j<<'\n';
			if(gs>k)return 0;
		}
	}
	if(gs!=k)return 0;
	return 1;
}
void dfs(int wz,int mb){
	if(tp==1)return ;
	if(wz==mb+1){
		int pd=0;
		for(int i=1;i<=mb-n+1;i++)if(cd(i)==1)pd=1;
		if(pd==0)return ;
//		for(int i=1;i<=mb;i++)cout<<b[i];
//		cout<<'\n';
		if(jc(mb)==1){
			for(int i=1;i<=mb;i++)cout<<b[i];
			cout<<'\n';
			tp=1;
		}
		return ;
	}
	b[wz]='0';
	dfs(wz+1,mb);
	b[wz]='1';
	dfs(wz+1,mb);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	if(c<=3){
		while(t--){
			tp=0;
			cin>>n>>k;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=n;i<=15;i++)dfs(1,i);
			if(tp==0)cout<<"Impossible\n";
		}
		return 0;
	}
	while(t--){
			tp=0;
			cin>>n>>k;
			for(int i=1;i<=n;i++)cin>>a[i];
			for(int i=n;i<=n+400;i++)dfs(1,i);
			if(tp==0)cout<<"Impossible\n";
		}
	return 0;
}
/*
1 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
