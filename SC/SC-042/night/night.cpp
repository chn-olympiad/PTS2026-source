#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn=250;
int n,m,a[maxn+5],b[maxn+5],tmp[maxn+5],pre[maxn+5];
void work(int*A,int op,int n){
	if(op==1){
		int res=A[1]^A[2];
		for(int i=1;i+2<=n;i++)A[i]=A[i+2];
		A[n-1]=res;
	}else{
		int res=A[n-1]^A[n];
		for(int i=n-1;i>=1;i--)A[i]=A[i-1];
		A[1]=res;
	}
}
int calc(int*A,int n,vector<int>Q){
	for(int i=1;i<=n;i++)pre[i]=pre[i-1]^A[i];
	for(int len=1;len<n;len++)if(len%3){
		if(len%3==1){
			for(int l=1,r=len;r<=n;l++,r++)if(r%3==0)if((pre[r]^pre[l-1])==b[1]){
				cout<<"Yes\n";
				for(int x:Q)cout<<x<<" ";
				int cnt=(n-r)/3;
//					//3k+2 3k+1 3k
				//构造方案时,考虑2 1 2,变成3k+2 3k+1 3(k-1)
				for(int i=1;i<=cnt;i++)cout<<"2 1 2 ";
				
				//3k+2 3k+1 0
				//若3k+2==2, 1 即可
				//否则1 1 2,变成3(k-1)+2 3k+1 0
				cnt=(l-1)/3;for(int i=1;i<=cnt;i++)cout<<"1 1 2 ";
				cout<<"1 ";
				
				//然后就是 3k+1 1 ,1 1 2 持续操作即可
				cnt=len/3;for(int i=1;i<=cnt;i++)cout<<"1 1 2 ";
				cout<<"\n";
				return 1;
			}
		}
		if(len%3==2){
			for(int l=1,r=len;r<=n;l++,r++)if(r%3==0)if((pre[r]^pre[l-1])==b[1]){
				cout<<"Yes\n";
				for(int x:Q)cout<<x<<" ";
				int cnt=(n-r)/3;
//					//3k+1 3k+2 3k
				//构造方案时,考虑2 1 2,变成3k+1 3k+2 3(k-1)
				for(int i=1;i<=cnt;i++)cout<<"2 1 2 ";
				
				//3k+1 3k+2 0
				//若3k+1==1,不变
				//否则1 1 2,变成3(k-1)+1 3k+2 0
				cnt=(l-1)/3;for(int i=1;i<=cnt;i++)cout<<"1 1 2 ";
				//然后就是 1 3k+2 0 ,
				//3k+2=2,直接2操作
				//否则 2 2 1
				cnt=len/3;for(int i=1;i<=cnt;i++)cout<<"2 2 1 ";
				cout<<"2 ";
				cout<<"\n";
				return 1;
			}
		}
		//考虑3k前缀和剩余后缀
		//此时视为上面操作取反
		if(len%3==1){
			for(int l=1,r=len;r<=n;l++,r++)if((l-1)%3==0)if((pre[r]^pre[l-1])==b[2]){
				cout<<"Yes\n";
				for(int x:Q)cout<<x<<" ";
				int cnt=(l-1)/3;
				for(int i=1;i<=cnt;i++)cout<<"1 2 1 ";
				cnt=(n-r)/3;for(int i=1;i<=cnt;i++)cout<<"2 2 1 ";
				cnt=len/3;for(int i=1;i<=cnt;i++)cout<<"1 1 2 ";
				cout<<"2 ";
				cout<<"\n";
				return 1;
			}
		}
		if(len%3==2){
			for(int l=1,r=len;r<=n;l++,r++)if((l-1)%3==0)if((pre[r]^pre[l-1])==b[2]){
				cout<<"Yes\n";
				for(int x:Q)cout<<x<<" ";
				int cnt=(l-1)/3;
				for(int i=1;i<=cnt;i++)cout<<"1 2 1 ";
				
				cnt=(n-r)/3;for(int i=1;i<=cnt;i++)cout<<"2 2 1 ";
				
				cnt=len/3;for(int i=1;i<=cnt;i++)cout<<"1 1 2 ";
				cout<<"1 ";
				cout<<"\n";
				return 1;
			}
		}
	}
	return 0;
}
void solve(){
	cin>>n>>m;
//	for(int i=1;i<=n;i++)a[i]=1ll<<i-1;
//	vector <int> Q;
//	for(int S=0;S<(1<<(n-2));S++){
//		for(int i=1;i<=n;i++)tmp[i]=a[i];
//		for(int i=0;i<n-2;i++)work(tmp,(S>>i&1)+1,n-i);
//		if(__builtin_popcount(tmp[1])==2)Q.emplace_back(tmp[1]);
//	}
//	sort(Q.begin(),Q.end());
//	Q.erase(unique(Q.begin(),Q.end()),Q.end());
//	for(int x:Q){
//		for(int j=1;j<=n;j++)if((x>>j-1)&1)cout<<j<<",";cout<<"\n";
//	}
//	exit(0);
	int sum=0;
	for(int i=1;i<=n;i++)cin>>a[i],sum^=a[i];
	for(int i=1;i<=m;i++)cin>>b[i],sum^=b[i];
	if(sum)return cout<<"No\n",void();
	for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
	if(n==m){
		for(int i=1;i<=n;i++)if(a[i]!=b[i])return cout<<"No\n",void();
		cout<<"Yes\n";
		cout<<"\n";
		return;
	}
	if(n<=16&&m<=16){
		for(int S=0;S<(1<<(n-m));S++){
			for(int i=1;i<=n;i++)tmp[i]=a[i];
			for(int i=0;i<n-m;i++)work(tmp,(S>>i&1)+1,n-i);
			int P=1;for(int i=1;i<=m;i++)P&=(tmp[i]==b[i]);
			if(P){
				cout<<"Yes\n";
				for(int i=0;i<(n-m);i++)cout<<(S>>i&1)+1<<" ";
				cout<<"\n";
				return;
			}
		}
		cout<<"No\n";
	}else if(m==1){
		int sum=0;
		for(int i=1;i<=n;i++)sum^=a[i];
		if(sum==b[1]){
			cout<<"Yes\n";
			for(int i=0;i<n-m;i++)cout<<"1 ";
			cout<<"\n";
		}else cout<<"No\n";
	}else if(m==2){
		for(int i=1;i<=n;i++)tmp[i]=a[i];
		if(n%3){
			//如果不是3的倍数,暴力变成3的倍数即可
			if(n%3==1){
				for(int i=1;i<=n;i++)a[i]=tmp[i];
				work(a,1,n);if(calc(a,n-1,{1}))return;
				for(int i=1;i<=n;i++)a[i]=tmp[i];
				work(a,2,n);if(calc(a,n-1,{2}))return;
			}else{
				for(int i=1;i<=n;i++)a[i]=tmp[i];
				work(a,1,n);work(a,1,n-1);if(calc(a,n-2,{1,1}))return;
				for(int i=1;i<=n;i++)a[i]=tmp[i];
				work(a,1,n);work(a,2,n-1);if(calc(a,n-2,{1,2}))return;
				for(int i=1;i<=n;i++)a[i]=tmp[i];
				work(a,2,n);work(a,1,n-1);if(calc(a,n-2,{2,1}))return;
				for(int i=1;i<=n;i++)a[i]=tmp[i];
				work(a,2,n);work(a,2,n-1);if(calc(a,n-2,{2,2}))return;
			}
			cout<<"No\n";
		}else{
			if(calc(a,n,{}))return;
			cout<<"No\n";
		}
		//观察发现,当n为3倍数时,不可组合出长度为3倍数的子集
		//可组合出为3x结尾的区间,或者是长为3x的前还有剩下部分的后缀
	}
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int test_id,test;
	cin>>test_id>>test;
	while(test--)solve();
	return 0;
}

//night.exe<night3.in>3.out
//checker.exe night3.in 3.out