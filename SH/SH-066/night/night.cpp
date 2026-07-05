#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=259;
ll c,t,n,m,a[N],b[N],x[N],tag[N],gett,orr[N],dp[N][N];
void check(){
	ll l=n+1,r=n*2;
	for(ll i=1;i<=n-m;i++){
		if(tag[i]==1){
			x[r+1]=(x[l]^x[l+1]);
			l+=2;
			r+=1;
		}
		else{
			x[l-1]=(x[r]^x[r-1]);
			l-=1;
			r-=2;
		}
	}
	bool flag=1;
	//cout<<"check"<<endl;
	//cout<<l<<" "<<r<<endl;
	//for(ll i=l;i<=r;i++) cout<<x[l+i-1]<<" ";
	//cout<<endl;
	for(ll i=1;i<=m;i++){
		if(x[l+i-1]!=b[i]){
			flag=0;
			break;
		}
	}
	if(flag){
		gett=1;
		cout<<"Yes"<<endl;
		for(ll i=1;i<=n-m;i++) cout<<tag[i]<<" ";
		cout<<endl;
	}
}
void dfs(ll id){
	if(gett==1) return;
	if(id==n-m+1){
		for(ll i=1;i<=n;i++) x[i+n]=a[i];
		//for(ll i=1;i<=n-m;i++) cout<<tag[i]<<" ";
		//cout<<endl;
		check();
		return;
	}
	tag[id]=1;
	dfs(id+1);
	tag[id]=2;
	dfs(id+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	scanf("%lld %lld",&c,&t);
	for(ll tt=1;tt<=t;tt++){
		scanf("%lld %lld",&n,&m);
		for(ll i=1;i<=n;i++) scanf("%lld",&a[i]);
		for(ll i=1;i<=m;i++) scanf("%lld",&b[i]);
		if(n==m){
			bool flag1=1;
			for(ll i=1;i<=n;i++){
				if(a[i]!=b[i]){
					flag1=0;
					break;
				}
			}
			if(flag1){
				cout<<"Yes"<<endl;
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		else if(1<=c&&c<=2){
			gett=0;
			dfs(1);
			if(gett==0) cout<<"No"<<endl;
		}
		else if(m==1){
			ll sum=0;
			for(ll i=1;i<=n;i++) sum=sum^a[i];
			if(sum==b[1]){
				cout<<"Yes"<<endl;
				for(ll i=1;i<=n-1;i++){
					cout<<"1 ";
				}
				cout<<endl;
			}
			else{
				cout<<"No"<<endl;
			}
		}
		else if(m==2){
			ll sum=0;
			for(ll i=1;i<=n;i++) sum=sum^a[i];
			for(ll i=1;i<=n;i++) orr[i]=(orr[i-1]^a[i]);
			bool find_ok=0;
			for(ll i=1;i<=n;i++){
				if(find_ok==1) break;
				for(ll j=i;j<=n;j++){
					if(find_ok==1) break;
					ll res1=(orr[j]^orr[i-1]);
					ll res2=(sum^res1);
					ll left=i-1;
					ll right=n-j;
					ll mid=j-i+1;
					if(res1==b[1]&&res2==b[2]){
						find_ok=1;
						cout<<"Yes"<<endl;
						cout<<endl;
					}
					else if(res1==b[2]&&res2==b[1]){
						find_ok=1;
						cout<<"Yes"<<endl;
						cout<<endl;
					}
				}
			}
			if(find_ok==0) cout<<"No"<<endl;
		}
		else if(c==0||7<=c&&c<=11){
			for(ll i=1;i<=n;i++)
				for(ll j=1;j<=m;j++)
					dp[i][j]=0;
			for(ll i=1;i<=n;i++) orr[i]=(orr[i-1]^a[i]);
			for(ll i=4;i<=n;i++) dp[i][3]=1;
			for(ll i=4;i<=n;i++)
				for(ll j=4;j<=m;j++){
					for(ll k=4;k<=i;k++){
						if(dp[k-1][j-1]&&((orr[i]^orr[k-1])==b[j])) dp[i][j]=1;
					}
					cout<<i<<" "<<j<<" "<<dp[i][j]<<endl;
				}
			if(dp[n][m]==1){
				cout<<"Yes"<<endl;
				cout<<endl;
			}
			else cout<<"No"<<endl;
		}
		else cout<<"No"<<endl;
	}
	return 0;
}
