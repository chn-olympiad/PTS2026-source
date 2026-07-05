#include "perm.h"
#include<vector>
#include<algorithm>
#include<iostream>
using namespace std;
const int N=3e4+5;
int query(int l,int r);
//int query(int l,int r){
//	cout<<l<<" "<<r<<endl;
//	int x;
//	cin>>x;
//	return x;
//}
void init(int c,int t){
	return;
}
bool vis[N];
struct st{
	int l,r,d;
	bool operator<(st b)const{
		return d<b.d;
	}
}s[N];
vector<int> perm(int n){
	vector<int> ans;
	for(int i=1;i<=n;i++)ans.push_back(-1),vis[i-1]=false;
	int id=0,las=-1,m=0;
	for(int i=0;i<n;i++){
		if(i==n-1){
			id=n-1;
			ans[n-1]=0;
			break;
		}
		int x=query(i+1,n-1);
		if(x!=las)ans[i]=x;
		las=x;
		if(x==0){
			id=i;
			break;
		}
	}
	las=-1;
	for(int i=n-1;i>id;i--){
		int x=query(0,i-1);
		if(x!=las)ans[i]=x;
		las=x;
	}
	for(int i=0;i<n;i++){
		if(ans[i]!=-1)vis[ans[i]]=true;
	}
	las=-1;
	for(int i=0;i<n;i++){
		if(ans[i]==-1)continue;
		if(i==0){
			las=0;
			continue;
		}
		s[++m]=(st){las+1,i-1,max(ans[las],ans[i])};
		las=i;
	}
	sort(s+1,s+1+m);
	for(int i=1,j=0;i<=m;i++){
		for(int k=s[i].l;k<=s[i].r;k++){
			while(j<n && vis[j])j++;
			vis[j]=true;
			ans[k]=j;
		}
	}
	return ans;
}
//int main(){
//	vector<int> ve=perm(6);
//	for(int i=0;i<(int)ve.size();i++)cout<<ve[i]<<" ";
//}
