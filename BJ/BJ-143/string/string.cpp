#include<bits/stdc++.h>
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<endl
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;
void work1(int n,int k,vi a){
	//reverse(a.begin()+1,a.end());
	//for(int i=1;i<=n;i++)cerr<<a[i]<<" \n"[i==n];
	int ae=0;
	for(int i=1;i<=n;i++)ae|=(1<<(i-1))*a[i];
	//dbe(ae);
	auto bh=[&](int x,int len){
		for(int i=0;i+n<=len;i++){
			int y=(x>>i&((1<<n)-1));
			if(ae==y)return true;
		}
		return false;
	};
	auto xiao=[&](int x,int len){
		//dbg(x),dbg(len),dbe(n);
		for(int i=0;i<len;i++){
			if(i+1>n)return false;
			if((x>>i&1)>a[i+1])return false;
			//dbg(x),dbg(i),dbg(x>>i&1),dbe(a[i+1]);
			if((x>>i&1)<a[i+1])return true;
		}
		return len<n;
	};
	for(int len=n;len<=15;len++){
		//dbe(len);
		for(int i=0;i<(1<<len);i++){
			//dbg(i),dbe(bh(i,len));
			if(!bh(i,len))continue;
			int cnt=0;
			for(int l=0;l<len;l++){
				for(int r=l;r<len;r++){
					cnt+=xiao((i>>l&((1<<(r-l+1))-1)),r-l+1);
				}
			}
			//dbe(cnt);
			if(cnt==k){
				for(int j=0;j<len;j++){
					cout<<(i>>j&1);
				}
				cout<<endl;
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void work2(int n,int k){
	if(n*(n+1)/2-1>k){
		cout<<"Impossible\n";
		return;
	}
	if(n*(n+1)/2-1==k){
		for(int i=1;i<=n;i++)cout<<0;
		cout<<endl;
		return;
	}
	vi dp(k+1,1e9),fm(k+1,1e9);
	dp[0]=0;
	for(int i=1;i<n-1;i++){
		int v=i*(i+1)/2,w=i+1;
		for(int j=v;j<=k;j++){
			if(dp[j-v]+w<dp[j])dp[j]=dp[j-v]+w,fm[j]=i;
		}
	}
	int ans=1e9,wz=-1;
	for(int p1=n;;p1++){
		int o=k-(p1*(p1+1)/2-(p1-n+1)*(p1-n+2)/2);
		if(o<0)break;
		//dbg(p1),dbg(o),dbe(dp[o]);
		if(p1+dp[o]<ans)ans=p1+dp[o],wz=p1;
	}
	//dbg(ans),dbe(wz);
	for(int i=1;i<=wz;i++)cout<<0;
	int o=k-(wz*(wz+1)/2-(wz-n+1)*(wz-n+2)/2);
	//dbe(o);
	while(o!=0){
		cout<<1;
		for(int i=1;i<=fm[o];i++)cout<<0;
		o-=fm[o]*(fm[o]+1)/2;
	}
	cout<<endl;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int C,T;
	cin>>C>>T;
	while(T--){
		int n,k;
		cin>>n>>k;
		vi a(n+1);
		for(int i=1;i<=n;i++){
			char c;cin>>c;
			a[i]=c-'0';
		}
		if(1<=C&&C<=3){
			work1(n,k,a);
			continue;
		}
		if(4<=C&&C<=6){
			work2(n,k);
			continue;
		}
	}
	
	return 0;
}