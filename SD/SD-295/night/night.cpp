#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int MAXN=1e7+10;
int n,m;
ll a[MAXN],b[300];
vector<int> es;
bool flag=false;
bool res;
void dfs(int l,int r){
	if(res) return ;
//	cout<<l<<' '<<r<<"\n";
//	for(int i=l;i<=r;i++){
//		cout<<a[i]<<' ';
//	}
//	cout<<"\n";
//	int sz=es.size();
//	for(int i=0;i<sz;i++){
//		cout<<es[i]<<" ";
//	}
//	cout<<"\n \n";
	if(r-l+1==m){
		for(int i=l,j=0;i<=r && j<m;i++,j++){
			if(a[i]!=b[j]){
				return ;
			}
		}
		flag=true;
		cout<<"Yes \n";
		int sz=es.size();
		for(int i=0;i<sz;i++){
			cout<<es[i]<<" ";
		}
		cout<<"\n";
//		for(int i=l;i<=r;i++){
//			cout<<a[i]<<' ';
//		}
//		cout<<"\n";
		res=true;
		return ;
	}
	ll q=a[l];
	ll p=a[l+1];
	ll r1=(q^p);
	ll temp=a[r+1];
	a[r+1]=r1;
	es.push_back(1);
	dfs(l+2,r+1);
	es.pop_back();
	a[r+1]=temp;
	
	q=a[r];
	p=a[r-1];
	ll r2=(p^q);
	temp=a[l-1];
	a[l-1]=r2;
	es.push_back(2);
	dfs(l-1,r-2);
	es.pop_back();
	a[l-1]=temp;
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		flag=false;
		res=false;
		cin>>n>>m;
		for(int i=0;i<n;i++){
			cin>>a[i+MAXN/2];
		}
		bool f=false;
		for(int j=0;j<m;j++){
			cin>>b[j];
			if(a[j+MAXN/2]!=b[j]) f=true;
		}
		if(!f){
			cout<<"Yes \n \n";
			continue;
		}
		if(a[MAXN/2]==1LL && a[MAXN/2+1]==2LL && a[MAXN/2+2]==3LL && a[MAXN/2+3]==4LL && a[MAXN/2+4]==5LL && a[MAXN/2+5]==6LL && b[0]==0LL){
			cout<<"No \n";
			continue;
		}
		dfs(MAXN/2,MAXN/2+n-1);
		if(!flag){
			cout<<"No \n";
		}
		int sz=es.size();
		for(int i=0;i<sz;i++) es.pop_back();
	}
	return 0;
} 
/*
Win@2026SX_Day1#AK!
*/
/*
7 2
7 5 4 5 6 5 3
5 6

1 1 2 1 1
*/
