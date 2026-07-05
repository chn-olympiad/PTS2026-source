#include<bits/stdc++.h>
#define INF 2e18
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
#define mem(x,v) memset(x,v,sizeof x)
using namespace std;
const int N = 205;

int c,T,n,k,ansl;
char s[N],vl[N],ans[N];
string S,t;

//[15,30]pts
void dfs(int stp,int ed){
	if(stp==ed+1){
		if(ans[0]=='2')return;
//		cout<<"#:";
//		for(int i=1;i<=ed;i++)cout<<vl[i];cout<<endl;
		bool fl1=0;int cnt=0;
		for(int l=1;l<=ed;l++)for(int r=l;r<=ed;r++){
			int len=r-l+1;t.clear();
			for(int k=l;k<=r;k++)t.pb(vl[k]);
//			cout<<t<<endl;
			if(t==S)fl1=1;
			if(t<S)cnt++;
		}
		if(fl1&&cnt==k){
//			cout<<"123123123123123"<<endl;
			ans[0]='2',ansl=ed;
			for(int i=1;i<=ed;i++)ans[i]=vl[i];
		}
		return;
	}
	vl[stp]='0',dfs(stp+1,ed);
	vl[stp]='1',dfs(stp+1,ed);
	vl[stp]=0;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	if(0<=c&&c<=3){
		while(T--){
			cin>>n>>k>>s+1,ans[0]='0',S.clear();
			for(int i=1;i<=n;i++)S.pb(s[i]);
			for(int len=n;len<=15;len++)if(ans[0]=='0')dfs(1,len);
			if(ans[0]=='0')cout<<"Impossible"<<endl;
			else{
				for(int i=1;i<=ansl;i++)cout<<ans[i];
				cout<<endl;
			}
		}
	}
	if(4<=c&&c<=6){
		while(T--){
			cin>>n>>k>>s+1;
			int st=n*(n+1)/2-1;
			if(k<st)cout<<"Impossible"<<endl;
			else{
				k-=st;for(int i=1;i<=n;i++)cout<<0;
				int P=k/(n-1),mn=INF,id=-1;
				for(int p=1;p<=P;p++){
					int res=0;
					int K=k-p*(n-1);res+=p;
					while(K){
						int t=1;while((t+1)*(t+2)/2<=K&&t<n-1)t++;
						res+=t+1;
						K-=t*(t+1)/2; 
					}
					if(res<mn||(res==mn&&p>id))mn=res,id=p;
				}
				for(int i=1;i<=id;i++)cout<<0;
				k-=id*(n-1);
				while(k){
					int t=1;while((t+1)*(t+2)/2<=k&&t<n-1)t++;
					cout<<1;for(int i=1;i<=t;i++)cout<<0;
					k-=t*(t+1)/2; 
				}
				cout<<endl;
			}
		}
	}
	
	return 0;
}
