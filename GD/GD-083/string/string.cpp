#include<bits/stdc++.h>
using namespace std;
#define lowbit(x) ((x)&(-x))
string t;
//int hbit(int x){
//	for(int i=14;~i;i--)
//		if(x&(1<<i))return i;
//	return 0;
//}
#define pii pair<int,int>
#define fi first
#define se second
#define mp make_pair
#define intz(x,y) memset((x),(y),sizeof(x))
const int N=3005;
int f[N],sum[N];
pii pre[N];
void solve(){
	int n,k,s=0,mx=1e9,id=0;cin>>n>>k>>t;
	for(int i=0;i<n;i++)
		s+=(1<<i)*(t[i]-'0');
	if(!s){
		for(int i=1;i<=max(n,k);i++)
			for(int j=1;j<n;j++)
				sum[i]+=max(0,i-j+1);
		intz(f,0x3f);
		for(int i=n;i<=max(n,k);i++)
			if(sum[i]<=k)f[sum[i]]=i,pre[sum[i]]=mp(0,i);
		for(int i=sum[n];i<k;i++)
			for(int j=1;j<=k;j++)
				if(i+sum[j]<=k&&f[i+sum[j]]>f[i]+j+1)
					f[i+sum[j]]=f[i]+j+1,
					pre[i+sum[j]]=mp(i,j);
		int u=k;
//		cout<<f[k]<<'\n';
		if(f[k]==0x3f3f3f3f)return cout<<"Impossible\n",void();
		while(u){
			for(int _=pre[u].se;_;_--)cout<<0;
			u=pre[u].fi;cout<<1;
		}
		cout<<'\n';
		return;
	}
	for(int i=0;i<(1<<15);i++){
		for(int l=0;l<15;l++)
			for(int r=l;r<15;r++){
				int sum=0;
				if(r-l+1>mx)continue;
				bool fl=0;
				for(int j=r;j>=l;j--)
					for(int k=j;k>=l;k--)if(j-k+1<=n){
						if(((s>>j-k)&1)>((i>>k)&1)){
							sum+=k-l+1;break;
						}else if(((s>>j-k)&1)<((i>>k)&1))break;
						fl|=(j-k+1==n);
						if(j-k+1<n)sum++;
					}
//				if(i==5&&l==0&&r==3)cerr<<n<<' '<<sum<<' '<<fl<<'\n';
				if(sum==k&&fl)mx=r-l+1,id=(i>>l);
			}
	}
	if(mx==1e9)cout<<"Impossible\n";
	else{
		for(int i=mx-1;~i;i--)
			cout<<((id>>i)&1);
		cout<<'\n';
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin>>c>>t;
	while(t--)solve();
	return 0;
}
/*
0 5 
1 1 
1 
*/
