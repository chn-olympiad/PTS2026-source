#include<iostream>
#include<vector>
#include"perm.h"
using namespace std;
const int N=3e4+10;
void init(int c,int t){
	return;
}
vector<int> perm(int n){
	int i,a[N]={0},q[N],q1=n+1,cnt=1,t[N]={0};
	t[0]=1;
	vector<int> v;
	for(i=2;i<=n;i++){
		q[i]=query(i-1,n-1);
		if(q1>q[i])a[i-1]=q[i],t[q[i]]=1,q1=q[i];
		if(q[i]==0)break;
	}
	i--;
	int mb=0,w=i;
	bool f=0;
	while(!f){
		f=1;
		for(int j=w-1;j>=1;j--){
			if(a[j]==mb+1)w=j,mb++,f=0;
		}
		int qr=query(w-1,i-1);
		if(qr>mb+1){
			int cnt=qr-mb-1;
			for(int j=w;j<i;j++){
				if(cnt==0)break;
				if(a[j]==0){
					a[j]=mb+cnt;
					t[a[j]]=1;
					cnt--;
				}
			}		
		}
//		cout<<f<<'\n';
		mb=qr-1;	
	}
	mb++;	
	for(int j=i+1;j<=n;j++){
		int qk=query(w-1,j-1);		
		if(qk>mb){
			int cnt=0,k=j;
			while(qk>mb+cnt){
				if(a[k]!=0 || k==i){
					k--;
					continue;
				}
				a[k]=mb+cnt;
				t[a[k]]=1;
				cnt++;
				k--;
			}
			mb=qk;
		}
	}
	int k=n-1;
	for(int j=1;j<=n;j++){
		if(j==i)continue;
		if(a[j]!=0)continue;
		while(t[k])k--;
		a[j]=k;
		k--;
	} 
	for(i=1;i<=n;i++)v.push_back(a[i]);
	return v;
}
