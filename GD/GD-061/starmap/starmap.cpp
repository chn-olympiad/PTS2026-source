#include "starmap.h"
#include<bits/stdc++.h>
#define FL(i,a,b) for(int i=(a);i<=(b);i++)
#define FR(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define ld long double
#define PII pair<int,int>
using namespace std;
const int MAXN = 5e2 + 10;

int N,K,P;
int Sum,Cnt;
vector<vector<int> >Ans;
bool t[MAXN];
bool us[MAXN][MAXN];

void init(int ID,int Num){
	return ;
}

void dfs(int d,int siz){
	if(siz==K){
		vector<int>now;
		FL(i,1,N)
			if(t[i]) now.push_back(i);
		int num=0;
		for(int i=0;i<(int)now.size();i++)
			for(int j=i+1;j<(int)now.size();j++)
				num+=us[now[i]][now[j]];
		if(Cnt<=P&&siz*(siz-1)/2-num>num){
			Cnt++,Sum+=(((siz*(siz-1)/2)-num)-num);
			Ans.push_back(now);
			for(int i=0;i<(int)now.size();i++)
				for(int j=i+1;j<(int)now.size();j++)
					us[now[i]][now[j]]^=1,us[now[j]][now[i]]^=1;
		}
		return ;
	}
	if(d>N) return ;
	t[d]=1,dfs(d+1,siz+1);
	t[d]=0,dfs(d+1,siz);
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	FL(i,1,n) FL(j,1,n) us[i][j]=0;
	FL(i,0,m-1) us[u[i]][v[i]]=us[v[i]][u[i]]=1;
	if(k==2){
		report(n*(n-1)/2);
		FL(i,1,n) FL(j,i+1,n) if(!us[i][j]) invert(vector<int>{i,j});
		return ; 
	}
	if(k==3){
		vector<vector<int> >ans;
		ans.clear();
		int cnt=0,num=m;
		FL(i,1,n){
			FL(j,i+1,n){
				FL(k,j+1,n){
					if(cnt==p) break;
					if((us[i][j]+us[j][k]+us[k][i])==0)
						cnt++,ans.push_back(vector<int>{i,j,k}),us[i][j]=us[j][i]=us[j][k]=us[k][j]=us[k][i]=us[i][k]=1,num+=3;
				}
				if(cnt==p) break;
			}
			if(cnt==p) break;
		}
		FL(i,1,n){
			FL(j,i+1,n){
				FL(k,j+1,n){
					if(cnt==p) break;
					if((us[i][j]+us[j][k]+us[k][i])==1)
						cnt++,ans.push_back(vector<int>{i,j,k}),us[i][j]^=1,us[j][i]^=1,us[j][k]^=1,us[k][j]^=1,us[k][i]^=1,us[i][k]^=1,num++;
				}
				if(cnt==p) break;
			}
			if(cnt==p) break;
		}
		report(num);
		for(vector<int> i:ans) invert(i);
		return ;
	}
	// FL(i,1,n) FL(j,1,n) val[i][j]=us[i][j];
	N=n,K=k,P=p,Ans.clear(),Sum=m,Cnt=0;
	dfs(1,0);
	report(Sum);
	for(vector<int> i:Ans) invert(i);
	return ;
}
