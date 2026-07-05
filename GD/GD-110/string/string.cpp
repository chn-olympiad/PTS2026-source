#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1010101;
ll op,t,n,k,a[N],c[N],d[N],tot,minn,ans[N];
bool check(){
	ll res=0,p=0;
	for(int i=1;i<=tot;i++){
		for(int j=i;j<=min(tot,i+n-1);j++){
			if(d[j]<a[j-i+1]){
				p=1;
				res+=tot-j+1;
				break;
			}
			if(d[j]>a[j-i+1])break;
			if(j-i+1!=n)res++;
		}
		if(res>k)return 0;
	}
	if(res==k)return 1;
	else return 0;
}
void dfs(ll x){
	if(x+n>15)return;
	for(int i=0;i<=x;i++){
		for(int j=1;j<=i;j++)d[++tot]=c[j];
		for(int j=1;j<=n;j++)d[++tot]=a[j];
		for(int j=i+1;j<=x;j++)d[++tot]=c[j];
		if(check()==1){
			if(tot<minn){
				minn=tot;
				for(int j=1;j<=minn;j++)ans[j]=d[j];
			}
		}
		tot=0;
	}
	c[x+1]=0;
	dfs(x+1);
	c[x+1]=1;
	dfs(x+1);
	c[x+1]=0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>op>>t;
	while(t--){
		string s;
		ll sp=0;
		minn=1e9;
		cin>>n>>k;
		cin>>s;
		s=' '+s;
		for(int i=1;i<=n;i++){
			a[i]=s[i]-'0';
			if(a[i])sp=1;
		}
		if(n<=15&&sp){
			dfs(0);
			if(minn==1e9)cout<<"Impossible";
			else for(int i=1;i<=minn;i++)cout<<ans[i],ans[i]=0;
			cout<<"\n";
		}
		else{
			ll sum=0,anst=0;
			if(n*(n+1)/2>=k)cout<<"Impossible\n";
			else{
				ll len=(k+(n-2)*(n-1)/2)/(n-1);
				for(int i=len;i>=max(len-10,0ll);i--){
					ll num=k-((n-1)*i-(n-2)*(n-1)/2),s=0;
					tot=0,sum=0;
					for(int j=20;j>=1;j--){
						while(num-j*(j+1)/2>=0){
							num-=j*(j+1)/2;
							d[++tot]=j;
							sum+=j;
						}
					}
					if(i+sum+tot<minn){
						minn=i+sum+tot;
						ans[1]=i;
						anst=tot+1;
						for(int j=2;j<=tot+1;j++)ans[j]=d[j-1];
					}
				}
				for(int i=1;i<=anst;i++){
					for(int j=1;j<=ans[i];j++)cout<<0;
					if(i!=anst)cout<<1;
				}
				cout<<"\n";
			} 
		} 
	}
	return 0;
} 
