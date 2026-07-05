#include "perm.h"
#include<iostream>
#include<algorithm>
#include<vector>

#define ll long long

using namespace std;

const int N=3e4+10;

int C,T;

int wz[N];

struct ppx{
	int num,lex;
}xd[N];

void init(int c,int t){
	C=c,T=t;
    return ;
}

bool cmp(ppx x,ppx y){
	if(x.lex==y.lex) return x.num<y.num;
	return x.lex<y.lex;
}

vector<int> ke[1010],vt;

int ff[N],fflag,mw[N],un[1010][1010];

ll ma[N],cn[1010][1010];

void dfs(int i,int n){
	if(fflag) return ;
	if(i==n){
		for(int i=0;i<n;i++){
			vt[i]=mw[i];
		}
		fflag=1;
		return ;
	}
	for(auto x:ke[i]){
		if(un[i][x]||cn[i][x]!=ma[x]) continue;
		if(!ff[x]){
			ff[x]=1;
			mw[i]=x;
			dfs(i+1,n);
			ff[x]=0;
		}
	}
}

vector<int> perm(int n){
	vt.clear();
	for(int i=0;i<n;i++){
		vt.push_back(-1);
		xd[i]={i,0};
		wz[i]=0;
		ke[i].clear();
		ma[i]=0;
		for(int j=0;j<n;j++) un[i][j]=0,cn[i][j]=0;
	}
	vt[n-1]=query(0,n-2);
	vt[0]=query(1,n-1);
	if(C>=11&&C<=12){
		int l=1,r=n-2;
		while(l<=r){
			if(l==r){
				vt[l]=0;
				break;
			}
			vt[l]=query(l+1,r);
			vt[r]=query(l,r-1);
			l++;r--;
		}
		return vt;
	}else if((C>=9&&C<=10)||vt[0]==0){
		int lst=1;
		xd[0]={0,0};
		for(int r=1;r<n-1;r++){
			int x=query(0,r);
			if(x>lst){
				xd[lst]={lst,-1};
				wz[lst]=r;
				for(int i=lst+1;i<x;i++){
					if(xd[i].lex==0){
						xd[i]={i,r};
					}
				}
				lst=x;
			}
		}
		sort(xd,xd+n,cmp);
		int cnt=0,zc[N]={},xw=1;
		for(int i=0;i<n;i++){
			if(xd[i].num==0||xd[i].num==vt[n-1]){
				continue;
			}
			if(xd[i].lex==0){
				zc[++cnt]=xd[i].num;
				continue;
			}
			if(xd[i].lex==-1){
				vt[wz[xd[i].num]]=xd[i].num;
				continue;
			}
			while(vt[xw]!=-1) xw++;
			vt[xw]=xd[i].num;
		}
		for(int i=1;i<=cnt;i++){
			while(vt[xw]!=-1) xw++;
			vt[xw]=zc[i];
		}
		return vt;
	}
	int f[1010][1010]={},vis[1010][1010]={};
	for(int i=0;i<n;i++){
		for(int j=i;j<n;j++){
			f[i][j]=query(i,j);
			for(int k=0;k<f[i][j];k++){
				for(int h=i;h<=j;h++){
					if(!vis[h][k]){
						ke[h].push_back(k);
						cn[h][k]+=1;
						ma[k]=max(ma[k],cn[h][k]);
					}
				}
			}
			for(int h=i;h<=j;h++){
				un[h][f[i][j]]=1;
			}
		}
	}
	for(int i=0;i<n;i++) ff[i]=0;
	fflag=0;
	dfs(0,n);
	return vt;
}

/*
11 1
8
7 5 3 0 1 2 4 6
我常常追忆过去
儒略历114514年，大美江湖，一片异象。正在打斗地主的人们后面忘了...这些蚂蚁都是来自魔兽世界的后面忘了... 
*/
