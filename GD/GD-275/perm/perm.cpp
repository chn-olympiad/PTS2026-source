#include "perm.h"
int c;
void init(int C,int t){
	c=C;
	return ;
}
const int N=3e4+5;
int a[N];
#include<iostream>
#include<vector>
using namespace std;
//bool vis[N];int Ans[N],n,Sum;
//int query(int l,int r){Sum++;
//	l++;r++;for(int i=0;i<=n;i++)vis[i]=0;
//	for(int i=l;i<=r;i++)vis[Ans[i]]=1;
//	for(int i=0;i<=n;i++)if(!vis[i])return i;
//}
int w[N],st[N],tp;
vector<int>perm(int n){
	vector<int>ans;
	while(!ans.empty())ans.pop_back();
	if(c==9||c==10){
		a[1]=0;int lst=1;
		for(int i=2;i<=n;i++){
			int v=query(0,i-1);
			st[++tp]=i;
			if(v!=lst){
				for(int i=lst;i<v;i++)a[st[tp--]]=i;
				lst=v;
			}
		}
		for(int i=1;i<=n;i++)ans.push_back(a[i]);
		return ans;
	}
	if(c==11||c==12){
		for(int i=1;i<=n;i++){
			int v=query(0,i-1);
			if(v!=0){
				a[i]=0;a[i+1]=v;
				for(int j=i+1;j<n;j++)a[j+1]=query(0,j-1);
				int pos=i;v=0;
				for(int j=i-1;j>=1;j--){
					while(pos<n&&a[pos+1]==v+1)pos++,v++;
					a[j]=++v;
				}
				break;
			}
		}
		for(int i=1;i<=n;i++)ans.push_back(a[i]);
		return ans;
	}
	for(int i=1;i<=n;i++)w[i]=1061109567;
	int l=1,r=n;
	while(l<=r){
		int mid=(l+r)/2,v=query(1-1,mid-1);
		w[mid]=v;
		if(v==0)l=mid+1;
		else r=mid-1;
	}
	int sum=0;r=l;a[l]=0;
	while(l>1||r<n){
//		cout<<l<<" "<<r<<"\n";
		int value=w[r],v;
		if(value==1061109567)value=query(1-1,r-1);
		if(value!=sum+1){
			while(l>1){
				l--;v=query(l-1,r-1);
				st[++tp]=l;
				if(v!=sum+1)break;
			}
			for(int i=sum+1;i<v;i++)a[st[tp--]]=i;sum=v-1;
		}else{
			while(r<n){
				r++;v=query(l-1,r-1);
				st[++tp]=r;
				if(v!=sum+1)break;
			}
			for(int i=sum+1;i<v;i++)a[st[tp--]]=i;sum=v-1;
		}
	}
	for(int i=1;i<=n;i++)ans.push_back(a[i]);
	return ans;
}
//
//int main(){
//	freopen("perm.in","r",stdin);
//	freopen("perm.out","w",stdout);
//	int c,t;
//	cin>>c>>t;
//	init(c,t);
//	while(t--){
//		cin>>n;Sum=0;
//		for(int i=1;i<=n;i++)cin>>Ans[i];
//		vector<int>ans=perm(n);
////		for(int i=1;i<=n;i++)cout<<ans[i-1]<<" ";cout<<"\n";cout<<Sum<<"\n";
//		bool flag=0;
//		for(int i=1;i<=n;i++){
//			for(int j=i;j<=n;j++){
//				int sum1=0,sum2=0;
//				for(int k=0;k<=n;k++)vis[k]=0;
//				for(int k=i;k<=j;k++)vis[Ans[k]]=1;
//				for(int k=0;k<=n;k++)if(!vis[k]){sum1=k;break;}
//				for(int k=0;k<=n;k++)vis[k]=0;
//				for(int k=i;k<=j;k++)vis[ans[k-1]]=1;
//				for(int k=0;k<=n;k++)if(!vis[k]){sum2=k;break;}
//				if(sum1!=sum2){cout<<"Warning: "<<i<<" "<<j<<" "<<sum1<<" "<<sum2<<"\n";flag=1;break;}
//			}
//			if(flag)break;
//		}
//		if(!flag){
//			if(Sum>2*n)cout<<"Warning!too much\n";
//			else cout<<"correct\n";
//		}
//	}
//	return 0;
//}
