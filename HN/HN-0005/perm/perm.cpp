#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
namespace qwq{
	int a[30005],b[30005],n,pos,ans[30005],p[30005];
	queue<int>q;
	int qry(int l,int r){
		if(l==1&&r==n)
			return n;
		if(l>r)
			return 0;
		return query(l-1,r-1);
	}
	vector<int>perm(int N){
		n=N,pos=0;
		for(int i=0;i<=n+1;i++)
			ans[i]=-1,a[i]=b[i]=p[i]=0;
		while(!q.empty())
			q.pop();
		for(int i=n;i>=0;i--){
			a[i]=qry(1,i);
			if(!a[i]){
				ans[pos=i+1]=0;
				break;
			}
		}
		for(int i=1;i<=pos;i++)
			b[i]=qry(i,n);
		for(int i=1;i<pos;i++)
			if(b[i]!=b[i+1])
				ans[i]=b[i+1];
		for(int i=pos+1;i<=n;i++)
			if(a[i]!=a[i-1])
				ans[i]=a[i-1];
		for(int i=1;i<=n;i++)
			if(~ans[i])
				p[ans[i]]=i;
		for(int i=1,l=pos,r=pos;i<n;i++){
			if(p[i]){
				if(p[i]<l){
					for(int j=p[i]+1;j<l;j++)
						q.emplace(j);
					l=p[i];
				}
				if(r<p[i]){
					for(int j=r+1;j<p[i];j++)
						q.emplace(j);
					r=p[i];
				}
			}
			else
				ans[q.front()]=i,q.pop();
		}
		vector<int>ret;
		for(int i=1;i<=n;i++)
			ret.emplace_back(ans[i]);
		return ret;
	}
}
void init(int c,int t){
}
vector<int>perm(int n){
	return qwq::perm(n);
}