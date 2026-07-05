//30pts
#include<bits/stdc++.h>
using namespace std;
const int N=205,K=3005;
int c,t,n,k,mlen,f[K],ans[N],tot;
bool a[N],b[N];
bool cmp(int l,int r){
	for(int i=l,j=1;i<=r&&j<=n;++i,++j)
		if(a[j]!=b[i])
			return b[i]<a[j];
	return r-l+1<n;
}
bool dfs(int cur){
	if(cur>n){
		bool flag=0;
		for(int i=1;i<=cur-n;++i){
			bool same=1;
			for(int j=1;j<=n;++j)
				if(a[j]!=b[i+j-1]){
					same=0;
					break;
				}
			if(same){
				flag=1;
				break;
			}
		}
//		for(int i=1;i<cur;++i)
//			cout<<b[i];
		if(flag){
			int res=0;
			for(int l=1;l<cur;++l)
				for(int r=l;r<cur;++r)
					if(cmp(l,r))	++res;
			if(res==k){
				mlen=cur-1;
				for(int i=1;i<cur;++i)
					cout<<b[i];
				cout<<'\n';
				return 1;
			}
		}
	}
	if(cur>min(15,mlen))	return 0;
	b[cur]=0;
	if(dfs(cur+1))	return 1;
	b[cur]=1;
	return dfs(cur+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	for(cin>>c>>t;t--;){
		cin>>n>>k;
		char tmp;
		for(int i=1;i<=n;++i){
			cin>>tmp;
			a[i]=tmp-'0';
		}
		if(c<=3){
			mlen=16;
			if(!dfs(1))	
				cout<<"Impossible\n";
		}
		else{ 
			for(int i=1;i<=3000;++i)
				f[i]=f[i-1]+min(i,n-1);
			if(c<=6){
				tot=0;
				for(int i=3000;i&&k;)
					if(k>=f[i]){
						k-=f[i];
						ans[++tot]=i;
					}
				else --i;
	//			cout<<k<<' '<<ans[1]<<'\n';
				if(k||ans[1]<n)
					cout<<"Impossible\n";
				else
					for(int i=1;i<=tot;++i){
						while(ans[i]--)	cout<<0;
						cout<<"\n1"[i<tot];
					}
			}
		}
	}
	return 0;
}