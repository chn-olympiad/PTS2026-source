#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
queue<pair<int,int> >q;
void init(int c,int t){return;}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	int i,j,l,x,y,z=0,e,a=0,b=0,c=0,d[505]={0};
	bool w[505][505]={0};
	vector<int>s={};
	for(i=0;i<m;i++)w[u[i]][v[i]]=w[v[i]][u[i]]=1;
	k-=2;
	for(i=1;i<=k;i++){
		for(j=i+1;j<=k;j++){
			if(w[i][j])a++;
			else b++;
		}
	}
	for(i=k+1;i<=n;i++)for(j=1;j<=k;j++)if(w[i][j])d[i]++;
	for(i=k+1;i<=n;i++){
		for(j=i+1;j<=n;j++){
			if(!w[i][j]){
				swap(a,b);
				d[i]=k-d[i];
				d[j]=k-d[j];
				w[i][j]^=1;
				w[j][i]^=1;
				q.push({i,j});
			}
		}
	}
	for(i=k+1;i<=n;i++)if(d[i]<k-d[i])s.push_back(i);
	for(i=0;i+2u<s.size();i+=2){
		swap(a,b);
		w[s[i]][s[i+1]]^=1;
		w[s[i+1]][s[i]]^=1;
		d[s[i]]=k-d[s[i]];
		d[s[i+1]]=k-d[s[i+1]];
		q.push({s[i],s[i+1]});
	}
	c=a;
	for(i=k+1;i<=n;i++){
		c+=d[i];
		for(j=i+1;j<=n;j++)if(w[i][j])c++;
	}
	for(i=k+1;i<n;i++){
		for(j=i+1;j<=n;j++){
			e=(k-d[i]+k-d[j]+!w[i][j]+b)-(d[i]+d[j]+w[i][j]+a);
			if(e>z){
				z=e;
				x=i;
				y=j;
			}
		} 
	}
	if(z){
		c+=z;
		q.push({x,y});
	}
	report(c);
	while(q.size()){
		s={q.front().first,q.front().second};
		for(i=1;i<=k;i++)s.push_back(i);
		invert(s);
		q.pop();
	}
	return;
}
