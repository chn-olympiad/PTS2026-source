#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,T,n,k,a[205];
bool yes;
int v[205];
int ok(int l,int r){
	for(int i=l;i<=r;i++){
		if(v[i]<a[i-l+1])return 1;
		if(v[i]>a[i-l+1])return 0;
		if(i-l+1>=n)return 0;
	}
	return 1;
}
void dfs(int x,int len,int sum){
	if(yes)return;
	if(x>len){
		if(sum==k){
			yes=true;
			for(int i=1;i<=len;i++){
				cout<<v[i];
			}
			cout<<'\n';
		}
		return;
	}
	int jia=0;
	for(int i=1;i<=x;i++)jia+=ok(i,x);
	dfs(x+1,len,sum+jia);
	v[x]=1;jia=0;
	for(int i=1;i<=x;i++)jia+=ok(i,x);
	dfs(x+1,len,sum+jia);
	v[x]=0;
}
bool check1(){
	for(int i=1;i<=n;i++){
		if(a[i]>0)return false;
	}
	return true;
}
bool check2(){
	for(int i=1;i<=n;i++){
		if(a[i]<1)return false;
	}
	return true;
}
void jian(){
	int sum=0,jia=0,len=1;
	while(sum<k){
		if(len<n)jia++;
		sum+=jia;len++;
	}
	if(sum>k){sum-=jia;k-=sum;len-=2;}
	else{len--;k=0;}
	for(int i=1;i<=len;i++)cout<<0;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--){
		cin>>n>>k;
		for(int i=1;i<=n;i++){
			char c;cin>>c;
			a[i]=c-'0';
		}
		if(n==1&&a[1]==0){
			cout<<"Impossible\n";
			continue;
		}
		if(n<=15&&k<=200){
			yes=false;
			int x=sqrt(k);
			for(int len=x;len<=x+10;len++){
				dfs(1,len,0);
			}
			if(!yes)cout<<"Impossible\n";
		}
		else if(check1()){
			while(k){
				jian();
				if(k)cout<<1;
			}
			cout<<'\n';
		}
		else if(check2()){
			if(k+1<n*(n+1)/2){
				cout<<"Impossible\n";
				continue;
			}
			bool yes=false;
			for(int len=1;!yes&&len<=5000;len++){
				for(int i=0;i<=len;i++){
					int j=len-i,sum=0;
					sum+=i*(i+1)/2+i*j;
					if(j>=n){
						sum+=(j-n+1)*(n-1);
						sum+=n*(n-1)/2;
					}
					else sum+=j*(j+1)/2;
					if(sum==k){
						for(int I=1;I<=i;I++)cout<<0;
						for(int I=1;I<=j;I++)cout<<1;
						cout<<'\n';yes=true;break;
					}
				}
			}
			if(!yes)cout<<"Impossible\n";
		}
	}
	return 0;
}
//11:37:15pts