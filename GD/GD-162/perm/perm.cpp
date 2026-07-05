#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
//#define int long long
const int N=3e4+7;
int ans[N],pre[N],nxt[N];
int n,m,k,q,cnt,sum,tot,opt,x,y,z,w,l,r,mid,c,t;
void init(int c,int t){
	//cout<<c<<" "<<t<<"\n";
	opt=c;
    return;
}
//vector<int>ans(n);//,pre(N),nxt(N);
void del(int pos){
	nxt[pre[pos]]=nxt[pos],pre[nxt[pos]]=pre[pos];
}
vector<int> perm(int n){
//	cout<<opt<<" ";
	for(int i=0;i<=n+1;i++)pre[i]=i-1,nxt[i]=i+1;
//	del(2);
	if(opt>=9&&opt<=10){
		int nr=1;ans[1]=0,del(nr);
		for(int i=1;i<n;){
			int cnt=query(0,nr);
			while(cnt<=i)nr++,cnt=query(0,nr);
			nr++,ans[nr]=i,del(nr),i++;int pos=nxt[0];
			while(i<cnt)ans[pos]=i,del(pos),pos=nxt[pos],i++;
//			for(int j=1;j<=n;j++)cout<<ans[j]<<" ";
//			cout<<"\n";
		}
	}
	else{
		int l=0,r=n-1,nl,nr;
		while(l<=r){
			int mid=(l+r)>>1;
			if(query(0,mid))r=mid-1;
			else l=mid+1;
		}
		nl=nr=r+2,ans[nl]=0,del(nl);
		if(opt>=11&&opt<=12){
			for(int i=1;i<n;i++){
				if(nr<n&&query(nl-1,nr)>i)ans[++nr]=i,del(nr);
				else ans[--nl]=i,del(nl);
			}
		}
		else{
			for(int i=1;i<n;){
				int cnt=query(0,nr-1);
				if(cnt>i){
					int l=0,r=nl-2;
					while(l<=r){
						int mid=(l+r)>>1;
						if(query(mid,nr-1)>i)l=mid+1;
						else r=mid-1;
					}
					nl=l,ans[nl]=i,del(nl);
				}
				else{
					int l=nr,r=n-1;
					while(l<=r){
						int mid=(l+r)>>1;
						if(query(nl-1,mid)>i)r=mid-1;
						else l=mid+1;
					}
					nr=r+2,ans[nr]=i,del(nr);
				}
				i++,cnt=query(nl-1,nr-1);int pos=nxt[pre[nl]];
				while(cnt>i)ans[pos]=i,del(pos),i++,pos=nxt[pos];
		//		for(int i=1;i<=n;i++)cout<<ans[i]<<" ";
		//		cout<<"\n";
			}	
		}	
	}
	vector<int>res(n);
	for(int i=0;i<n;i++)res[i]=ans[i+1];
	return res;
}
/*
0 1
6
4 2 3 5 0 1
*/
