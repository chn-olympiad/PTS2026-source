#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=509;
bool bz[N][N]; int C;
void init(int c,int t)
{
	C=c;
	return ;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			bz[i][j]=0;
	for(int o=0;o<m;o++)
		bz[u[o]][v[o]]=1;
	if(k==2)
	{
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				if(bz[i][j]==0)
				{
					vector<int> s(2);
					s.clear(); bz[i][j]=1;
					s.push_back(i),s.push_back(j);
					invert(s);
				}
	}
	else if(k==3)
	{
		map<vector<int>,bool> mp; 
		mp.clear(); int sum=m;
		do{
			bool flag=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						if(bz[i][j]+bz[i][k]+bz[j][k]<=1)
						{
							flag=1;
							bool u=mp[vector<int>{i,j,k}];
							mp[vector<int>{i,j,k}]=1-u;
							sum=sum+3-2*(bz[i][j]+bz[i][k]+bz[j][k]);
							bz[i][j]=1-bz[i][j];
							bz[i][k]=1-bz[i][k];
							bz[j][k]=1-bz[j][k];
						}
			if(!flag) break;
		}while(1);
		report(sum);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					if(mp[vector<int>{i,j,k}])
						invert(vector<int>{i,j,k});
	} 
	else if(k==4)
	{
		map<vector<int>,bool> mp; 
		mp.clear(); int sum=m;
		do{
			bool flag=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						for(int l=k+1;l<=n;l++)
							if(bz[i][j]+bz[i][k]+bz[j][k]+bz[i][l]+bz[j][l]+bz[k][l]<=2)
							{
								flag=1;
								bool u=mp[vector<int>{i,j,k,l}];
								mp[vector<int>{i,j,k,l}]=1-u;
								sum=sum+6-2*(bz[i][j]+bz[i][k]+bz[j][k]+bz[i][l]+bz[j][l]+bz[k][l]);
								bz[i][j]=1-bz[i][j];
								bz[i][k]=1-bz[i][k];
								bz[j][k]=1-bz[j][k];
								bz[i][l]=1-bz[i][l];
								bz[j][l]=1-bz[j][l];
								bz[k][l]=1-bz[k][l];
							}
			if(!flag) break;
		}while(1);
		report(sum);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					for(int l=k+1;l<=n;l++)
						if(mp[vector<int>{i,j,k,l}])
							invert(vector<int>{i,j,k,l});
	}
	else if(k==5)
	{
		map<vector<int>,bool> mp; 
		mp.clear(); int sum=m;
		do{
			bool flag=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						for(int l=k+1;l<=n;l++)
							for(int o=l+1;o<=n;o++)
								if(bz[i][j]+bz[i][k]+bz[j][k]+bz[i][l]+bz[j][l]+bz[k][l]+bz[i][o]+bz[j][o]+bz[k][o]+bz[l][o]<=4)
								{
									flag=1;
									bool u=mp[vector<int>{i,j,k,l,o}];
									mp[vector<int>{i,j,k,l,o}]=1-u;
									sum=sum+10-2*(bz[i][j]+bz[i][k]+bz[j][k]+bz[i][l]+bz[j][l]+bz[k][l]+bz[i][o]+bz[j][o]+bz[k][o]+bz[l][o]);
									bz[i][j]=1-bz[i][j];
									bz[i][k]=1-bz[i][k];
									bz[j][k]=1-bz[j][k];
									bz[i][l]=1-bz[i][l];
									bz[j][l]=1-bz[j][l];
									bz[k][l]=1-bz[k][l];
									bz[i][o]=1-bz[i][o];
									bz[j][o]=1-bz[j][o];
									bz[k][o]=1-bz[k][o];
									bz[l][o]=1-bz[l][o];
								}
			if(!flag) break;
		}while(1);
		report(sum);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					for(int l=k+1;l<=n;l++)
						for(int o=l+1;o<=n;o++)
							if(mp[vector<int>{i,j,k,l,o}])
								invert(vector<int>{i,j,k,l,o});
	}
	else if(k==6)
	{
		map<vector<int>,bool> mp; 
		mp.clear(); int sum=m;
		do{
			bool flag=0;
			for(int i=1;i<=n;i++)
				for(int j=i+1;j<=n;j++)
					for(int k=j+1;k<=n;k++)
						for(int l=k+1;l<=n;l++)
							for(int o=l+1;o<=n;o++)
								for(int p=o+1;p<=n;p++) 
									if(bz[i][j]+bz[i][k]+bz[j][k]+bz[i][l]+bz[j][l]+bz[k][l]+bz[i][o]+bz[j][o]+bz[k][o]+bz[l][o]+bz[i][p]+bz[j][p]+bz[k][p]+bz[l][p]+bz[o][p]<=7)
									{
										flag=1;
										bool u=mp[vector<int>{i,j,k,l,o,p}];
										mp[vector<int>{i,j,k,l,o,p}]=1-u;
										sum=sum+15-2*(bz[i][j]+bz[i][k]+bz[j][k]+bz[i][l]+bz[j][l]+bz[k][l]+bz[i][o]+bz[j][o]+bz[k][o]+bz[l][o]+bz[i][p]+bz[j][p]+bz[k][p]+bz[l][p]+bz[o][p]);
										bz[i][j]=1-bz[i][j];
										bz[i][k]=1-bz[i][k];
										bz[j][k]=1-bz[j][k];
										bz[i][l]=1-bz[i][l];
										bz[j][l]=1-bz[j][l];
										bz[k][l]=1-bz[k][l];
										bz[i][o]=1-bz[i][o];
										bz[j][o]=1-bz[j][o];
										bz[k][o]=1-bz[k][o];
										bz[l][o]=1-bz[l][o];
										bz[i][p]=1-bz[i][p];
										bz[j][p]=1-bz[j][p];
										bz[k][p]=1-bz[k][p];
										bz[l][p]=1-bz[l][p];
										bz[o][p]=1-bz[o][p];
									}
			if(!flag) break;
		}while(1);
		report(sum);
		for(int i=1;i<=n;i++)
			for(int j=i+1;j<=n;j++)
				for(int k=j+1;k<=n;k++)
					for(int l=k+1;l<=n;l++)
						for(int o=l+1;o<=n;o++)
							for(int p=o+1;p<=n;p++) 
								if(mp[vector<int>{i,j,k,l,o,p}])
									invert(vector<int>{i,j,k,l,o,p});
	}
}
