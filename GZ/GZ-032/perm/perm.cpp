//GZ-032 贵阳一中 杨钧涵
#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define ll long long
const int N=3e4+10;
int x[N],x0,x1,cnt;
bool vis[N];
//int query(int a,int b){
//	bool vv[N]={};
//	for(int i=a;i<=b;i++)	vv[x[i]]=1;
//	for(int i=0;i<N;i++)	if(!vv[i]){
//		return i;
//	}
//}
void init(int c, int t) {
	memset(vis,0,sizeof vis);
	x0=x1=0;
    return;
}
vector<int> perm(int n){
	memset(vis,0,sizeof vis);
	x0=x1=cnt=0;
	cnt=0;
	vector<int> q;
	for(int i=1;i<=n;i++)	q.push_back(0);
	int l=0,r=n-1,res=0;
	while(l<=r){
		//cout<<1<<endl;
		int mid=(l+r)>>1;
		if(query(l,mid)>0){
			res=mid;
			r=mid-1;
		}
		else	l=mid+1;
	}
	x0=res;
	vis[x0]=1;
	cnt=1;
	bool flag=0;
	if(query(0,x0)>1){
		l=0,r=x0-1;
		flag=0;
	}
	else{
		l=x0+1,r=n-1;
		flag=1;
	}
	int v1;
	res=0;
	//cout<<query(18,x0)<<endl;
	while(l<=r){
		int mid=(l+r)>>1;
		int ns;
		if(flag)	ns=query(x0,mid);
		else	ns=query(mid,x0);
		//cout<<2<<":"<<l<<" "<<r<<" "<<mid<<" "<<ns<<" "<<res<<" "<<x0<<endl;
		if(ns>1){
			res=mid;
			v1=ns;
			if(flag)	r=mid-1;
			else	l=mid+1;
		}
		else{
			if(flag)	l=mid+1;
			else	r=mid-1;
		}
	}
	x1=res;
	q[x1]=1;
	cnt++;
	vis[x1]=1;
	int nv=2;
	for(int i=min(x0,x1)+1,j=2;i<max(x0,x1) && j<v1;i++,j++){
		q[i]=j;
		vis[i]=1;
		++cnt;
		nv++;
	}
	int nl=min(x0,x1),nr=max(x0,x1);
	//cout<<x0<<" "<<x1<<" "<<nl<<" "<<nr<<endl;
	while(nv<n && cnt<n){
		//cout<<3<<" "<<nv<<" "<<cnt<<" "<<nl<<" "<<nr<<":";
		if(query(0,nr)>nv){
			//cout<<"L"<<endl;
			for(int i=nl-1;i>=0;i--){
				int ns=query(i,nr);
				if(ns>nv){
					vis[i]=1;
					++cnt;
					q[i]=nv;
					for(int j=i+1,k=nv+1;j<=nr && k<ns;j++)
						if(!vis[j]){
							vis[j]=1;
							++cnt;
							q[j]=k;
							k++;
						}
					//cout<<i<<endl;
					nv=ns;
					nl=i;
					break;
				}
			}
		}
		else{
			//cout<<"R"<<endl;
			for(int i=nr+1;i<=n;i++){
				int ns=query(nl,i);
				if(ns>nv){
					vis[i]=1;
					q[i]=nv;
					++cnt;
					for(int j=nl,k=nv+1;j<i && k<ns;j++)
						if(!vis[j]){
							vis[j]=1;
							++cnt;
							q[j]=k;
							k++;
						}
					//cout<<i<<endl;
					nv=ns;
					nr=i;
					break;
				}
			}
		}
	}
    return q;
}
//int main(){
//	freopen("perm2.in","r",stdin);
//	int c,t;
//	cin>>c>>t;
//	while(t--){
//		memset(x,0,sizeof x);
//		int n;
//		cin>>n;
//		for(int i=0;i<n;i++)	cin>>x[i];
//		//for(int i=0;i<n;i++)	if(x[i]==1)	cout<<"!!!1:"<<i<<endl;
//		vector<int> p=perm(n);
//		for(int i=0;i<n;i++)	cout<<p[i]<<" ";
//		cout<<endl;
//	}
//	return 0;
//}



//很好的考场和出题人，使我的T1旋转，无法正常运行交互库，考场老师说是正常的，让我自己试，真乌雨啊 ，所以到底怎么运行呢 
