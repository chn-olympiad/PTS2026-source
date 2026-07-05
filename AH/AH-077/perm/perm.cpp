#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,T;
const int maxn=1e5+10;
int a[maxn];
int g[25][25];
int o[15];
queue<int> q;
vector<int> p;
void init(int c, int t) 
{
	C=c,T=t;
    return;
}
void fsh(int n)
{
	p.clear();
	p.resize(n);
	while(!q.empty()) q.pop();
	memset(a,0,sizeof(a));
	
}
bool check(int n)
{
	for(int i=0;i<n;i++)
		for(int j=i+1;j<n;j++)
		{
			int st=0,t[20]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
			for(int k=i;k<=j;k++) 
				t[o[k]]++;
			for(int i=0;;i++)if(!t[i]){st=i;break;}
			if(st!=g[i][j]) return 0;
		}
	return 1;
}
vector<int> perm(int n) 
{
	fsh(n);
	if(C>=1 && C<=7)
	{
		for(int i=0;i<n;i++)
			for(int j=i+1;j<n;j++)
			{
				g[i][j]=query(i,j);
				//cout<<g[i][j]<<' ';if(j==n-1) cout<<endl;
			}
		for(int i=0;i<n;i++) o[i]=i;
		do{
			 if(check(n)) break;
		}while(next_permutation(o,o+n));
		for(int i=0;i<n;i++) p[i]=o[i];
		return p;
	}
	int l=0,r=0;
	//from 0 to n-10
	for(int i=n-2;i>=0;i--)
	{
		a[i]=query(0,i);
		if(a[i]==0){l=r=i+1;break;}
	}
	p[l]=0,a[n-1]=n;
		p[l]=0;
		int nl=l,nr=l,lst=1;
		while((nl>=0 && nr<=n-1) && !(nl==0 && nr==n-1))
		{
			//if(nl==0 || nr==n-1) break;
			if(nl==0) lst++,nr++,p[nr]=lst-1;
			else{
				int x=query(nl-1,nr);
				if(x>lst) lst++,nl--,p[nl]=lst-1;
				else lst++,nr++,p[nr]=lst-1;
			}
		}
		return p;
	/*for(int i=0;i<=n-2;i++) cout<<a[i]<<' ';
	cout<<'\n';for(int i=0;i<n;i++) cout<<b[i]<<' ';
	cout<<endl;*/
	//get the i each other through judge 
	//I could stand that... if you imagine where am I and you must think I am in the endless hell
	return p;
}
