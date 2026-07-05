#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=200+5;
int C,n,K,a[MAXN];
inline int calc(vector<int>&now){
	int sz=now.size(),ans=0,ok=0;
	for(int l=0;l<sz-n+1;l++){
		bool flg=1;for(int i=1;i<=n;i++)flg&=(now[l+i-1]==a[i]);
		if(flg){ok=1;break;}
	}
	if(!ok)return 0;
	for(int l=0;l<sz;l++){
		for(int r=l;r<sz;r++){
			if(now[r]<a[r-l+1]){
				ans+=(sz-r);break;
			}else if(now[r]>a[r-l+1]){
				break;
			}else ans+=((r-l+1)<n);
		}
	}
	return ans;
}
inline void solve(){
	cin>>n>>K;int c0=0,c1=0;
	for(int i=1;i<=n;i++){
		char x;cin>>x;a[i]=(x-'0');
		if(a[i]==0)c0++;else c1++;
	}
	if(C<=3){
		for(int len=n;len<=15;len++){
			for(int S=0;S<(1<<len);S++){
				vector<int>now;
				for(int i=0;i<len;i++)now.push_back(S>>i&1);
				if(calc(now)==K){
					for(int i:now)cout<<i;cout<<"\n";
					return ;
				}
			}
		}
		cout<<"Impossible\n";
		return ;
	}
	if(C<=6){
		if(K<n*(n+1)/2-1){
			cout<<"Impossible\n";
			return ;
		}
		vector<int>vec;
		int lst=0,tim=0;
		while(1){
			while(tim+min(lst+1,n-1)<=K){
				tim+=min(lst+1,n-1),lst++;
				vec.push_back(0);
			}
			if(tim==K)break;
			else vec.push_back(1),lst=0;
		}
		reverse(vec.begin(),vec.end());
		for(int x:vec)cout<<x;cout<<"\n";
		return ;
	}
	if(C<=9){
		
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	int T;cin>>C>>T;while(T--)solve();
}
