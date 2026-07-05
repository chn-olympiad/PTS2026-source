#include<bits/stdc++.h>
#define ll long long
#define endl '\n'
#define pb(x) push_back(x)
using namespace std;
mt19937_64 rd(time(0));
const ll N=3005;
ll n,T,c,you[N],g[N],ff[N],a[N];
char s[N];
void dfs(ll x){
	if(x==1){
		cout<<1<<0;return;
	}
	if(!x)return;
	ll p=you[x];
	cout<<1;
	for(int i=1;i<=p;i++)cout<<0;
	dfs(x-p*(p+1)/2);
}
void solve1(){
	while(T--){
		ll k,ans=0;cin>>n>>k;
		for(int i=1;i<=n;i++)cin>>s[i];
		for(int i=1;i<n;i++)ans+=i;
		ans+=n-1;k-=ans;ll anss=100000000,id=0;
		if(k<0)cout<<"Impossible";
		else{
			g[1]=2;
			for(int i=2;i<=3000;i++){
				g[i]=1000000000;
				for(int j=1;j<=i&&j<n;j++){
					if(j*(j+1)/2>i)break;
					ll zhe=g[i-j*(j+1)/2]+1+j;
					g[i]=min(g[i],zhe);
					if(zhe==g[i])you[i]=j;
				}
			}
			for(int i=0;i<=k/(n-1);i++){
				ll x=k-i*(n-1);
				if(i+g[x]<anss)anss=i+g[x],id=i;
			}
			for(int i=1;i<=n;i++)cout<<0;
			for(int i=1;i<=id;i++)cout<<0;
			dfs(k-id*(n-1));
		}
		cout<<endl;
	}
}
void solve2(){
	while(T--){
		ll k,ans=0;cin>>n>>k;
		for(int i=1;i<=n;i++)cin>>s[i];
		for(int i=1;i<n;i++)ans+=i;
		ans+=n-1;k-=ans;
		if(k<0)cout<<"Impossible";
		else if(k%(n-1))cout<<"Impossible";
		else{
			for(int i=1;i<=k/(n-1);i++)cout<<1;
			for(int i=1;i<=n;i++)cout<<1;
		}
		cout<<endl;
	}
}
void solve3(){
	while(T--){
		ll k;
		cin>>n>>k;ll len=15;ll sum=0,rr=0,ans=0;
		for(int i=1;i<=n;i++)cin>>s[i],ff[i]=0;
		for(int i=0;i<(1<<15);i++){
			for(int j=0;j<15;j++)a[j+1]=(i>>j)&1;
			ll bo=0,l=0;
			for(int j=1;j<=15;j++){
				bo=0;ll r=j+n-1;
				if(r>15)break;
				for(int k=j;k<=r;k++)if((s[k-j+1]-'0')!=a[k])bo=1;
				if(!bo){l=j;break;}
			}
			if(!l)continue;
			sum=0;
			for(int j=1;j<=15;j++){
				if(a[j]==(s[1]-'0'))ff[j]=2;//dengyu,qianzhui
				else if(a[j]<(s[1]-'0'))ff[j]=1;//xiaoyu
				else ff[j]=0;//dayu
				if(ff[j]==1)sum++;
				else if(ff[j]&&n!=1)sum++;
				for(int k=1;k<j;k++){
					if(j-k+1<=n){
						if(ff[k]==2){
							if(a[j]==(s[j-k+1]-'0'))ff[k]=2;
							else if(a[j]>(s[j-k+1]-'0'))ff[k]=0;
							else ff[k]=1;
						}
					}
					else if(ff[k]==2)ff[k]=0;
					if(ff[k]==1)sum++;
					else if(ff[k]&&j-k+1!=n)sum++;
				}
				if(j>len)break;
				if(sum>=k){
					if(sum==k&&l+n-1<=j){
						if(j<=len)ans=i,rr=j,len=j;
					}
					break;
				}
			}
		}
		if(!rr)cout<<"Impossible";
		else{
			for(int j=0;j<15;j++)a[j+1]=(ans>>j)&1;
			for(int i=1;i<=rr;i++)cout<<a[i];
		}
		cout<<endl;
		//cout<<1;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>T;
	if(c==4||c==5||c==6)solve1();
	if(c==7||c==8||c==9)solve2();
	if(c<=3)solve3();
	return 0;
}
/*
0 3

3 9
101

4 17
1100
4 20
1100

*/

