#include "perm.h"
#include<iostream>
const int N=30010;
bool vis[N],vis2[N];
int a[110][110],c[N],b[110][110];
int stoneman(int l,int r,int n){
	for(int i=0;i<n;i++)vis2[i]=0;
	for(int i=l;i<=r;i++){
		vis2[c[i]]=1;
	}
	for(int i=0;i<n;i++){
		if(!vis2[i])return i;
	}
	return n;
}
bool flag=0;
void dfs(int u,int n){
	if(u==n+1){
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				b[i][j]=stoneman(i,j,n);
				if(b[i][j]!=a[i][j])return;
			}
		}
		flag=1;
		return;
	}
	for(int i=0;i<n;i++){
		if(!vis[i]){
			vis[i]=1;
			c[u]=i;
			dfs(u+1,n);
			if(flag)return;
			vis[i]=0;
		}
	}
	return;
}
int askk[N],t[N];
bool v1[N];
void init(int c,int t){
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	return;
}
std::vector<int> perm(int n){
	std::vector<int> ret;
	if(n<=10){
		for(int i=1;i<=n;i++){
			for(int j=i;j<=n;j++){
				a[i][j]=query(i-1,j-1);
			}
		}
		dfs(1,n);
		for(int i=1;i<=n;i++){ret.push_back(c[i]);vis[i]=0}
		flag=0
		return ret;
	}
	v1[0]=1;
	for(int i=1;i<=n;i++){
		askk[i]=query(0,i-1);
	}
	int num=1,tot=2;
	for(int i=2;i<=n;i++){
		if(askk[i]!=askk[i-1]){
			if(askk[i]==askk[i-1]+1){
				while(v1[num])num++;
				t[i]=num;
				num++;
			}else{
				int oo=askk[i]-askk[i-1]-1;
				int num2=askk[i]-1;
				while(oo--){
					while(t[tot]!=0)tot++;
					t[tot]=num2;
					v1[num2]=1;
					num2--;
				}
				t[i]=num2;
				v1[num2]=1;
			}
		}
	}
	for(int i=1;i<=n;i++){
		ret.push_back(t[i]);
	}
	for(int i=0;i<=n;i++){
		v1[i]=0;
		t[i]=0;
	}
	return ret;
}