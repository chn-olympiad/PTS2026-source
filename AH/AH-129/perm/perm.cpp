#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
vector<int> a;
int C,T,n,tr[4*30010],vis[30010],q[110][110];
void init(int c,int t){
	C=c,T=t;
}
int query(int l,int r);
std::vector<int> perm(int n) {
	memset(vis,0,sizeof(vis));
	a.clear();
	if(C>=9&&C<=10){
		int now=1,ti=0,lst=1,fro=1;
		a[0]=vis[0]=0;
		for(int i=1;i<n;i++){
			int x=query(0,i);
			if(x==now){
				a[i]=now;
				ti=1;
				vis[now]=1;
				now++;
			}
			else if(ti==1){
				for(int j=fro;j<i;j++){
					while(vis[lst]&&lst<x)lst++;
					if(lst==x)break;
					if(a[j]==0)a[j]=lst,vis[lst]=1;
				}
				now=x,ti=0;
			}
		}
		for(int j=1;j<n;j++){
			while(vis[lst]&&lst<n)lst++;
			if(a[j]==0)a[j]=lst,vis[lst]=1;
		}
		return a;
	}
	else if(C>=1&&C<=8){
		memset(q,0,sizeof(q));
		int z=0;
		for(int i=0;i<n;i++){
			for(int j=0;j<n;j++){
				q[i][j]=query(i,j);
			}
		}
		for(int i=0;i<n;i++){
			if(q[i][i]!=0){
				a[i]=0;
				vis[0]=1;
				z=i;
				break;
			}
		}
		for(int i=0;i<n;i++){
			if(i==z)continue;
			if(i<z){
				int lst=q[i][z];
				for(int j=z+1;j<n;j++){
					int x=q[i][j];
					if(lst!=x){
						a[j]=lst;
						vis[lst]=1;
					}
					lst=x;
				}
			}
			else{
				int lst=q[z][i];
				for(int j=z-1;j>=0;j--){
					int x=q[j][i];
					if(lst!=x&&vis[lst]==0){
						a[j]=lst;
						vis[lst]=1;
					}
					lst=x;
				}
			}
		}
		int cl=1;
		for(int i=0;i<n;i++){
			while(vis[cl])cl++;
			if(a[i]==0&&i!=z)a[i]=cl,vis[cl]=1;
		}
		return a;
	}
	else return {0};
}
