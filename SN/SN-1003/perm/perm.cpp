#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
struct node{
	int l,r;
};
int C;
int a[600010];
int p[4]={0,100,4950,30000};
int vis[600010];
int v[600010];
int sum=0;
std::vector<node> s[600010];
void init(int c,int t){
	if(1<=c&&c<=3) C=1;
	if(4<=c&&c<=8) C=2;
	if(c>=9) C=3;
	return;
}
std::vector<int> perm(int n){
	srand(time(0));
	int q=p[C];
	if(C==1) q=n*(n+1)/2;
	for(int i=0;i<n;i++){
		s[i].clear();
		s[i].push_back((node){0,n-1});
		vis[i]=0;
	}
	int l=0,r=-1;
	while(q--){
		if(C==1){
			r++;
			if(r==n){
				l++;
				r=l;
			}
			if(l==n) break; 
		}
		else{
			l=rand()%n,r=rand()%n;
		}
		if(l>r) swap(l,r);
		int x=query(l,r);
		for(int i=0;i<s[x].size();i++){
			int L=s[x][i].l,R=s[x][i].r;
			if(L==-1&&R==-1) continue;
			if(L>=l){
				if(R<=r) s[x][i]=(node){-1,-1};
				else s[x][i]=(node){r+1,R};
			}
			else if(L<l){
				if(l<=R&&R<=r) s[x][i]=(node){L,l-1};
				else if(R>r) s[x][i]=(node){L,l-1},s[x].push_back((node){r+1,R});
			}
		}
		for(int m=x-1;m>=0;m--){
			for(int i=0;i<=s[m].size();i++){
				int L=s[m][i].l,R=s[m][i].r;
				if(L==-1&&R==-1) continue;
				if(R<l||L>r) s[m][i]=(node){-1,-1};
				else if(L>=l&&R>r) s[m][i]=(node){L,r};
				else if(L<l&&R>r) s[m][i]=(node){l,r};
				else if(L<l&&R<=r) s[m][i]=(node){l,R};
				else if(l<=L&&R<=r) s[m][i]=(node){L,R};
			}
		}
	}
	for(int i=0;i<n;i++){
		int flag=0;
		for(int j=0;j<s[i].size();j++){
			int L=s[i][j].l,R=s[i][j].r;
			if(L==-1&&R==-1) continue;
			for(int k=L;k<=R;k++){
				if(!vis[k]){
					a[k]=i;
					flag=1;
					vis[k]=1;
					break;
				}
			}
			if(flag) break;
		}
	}
	std::vector<int> ans;
	for(int i=0;i<n;i++){
		ans.push_back(a[i]);
	}
	return ans;
}
/*
惹到大手子了（
测两遍样例就出了神秘问题 
代码一样的啊 
*/
