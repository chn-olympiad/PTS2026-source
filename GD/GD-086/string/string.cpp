#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int id,t,n,k;
int a[300],d[300],f[3000],p[3000];
int check(int *b,int len){
	int res=0;
//	cout<<len<<" len\n";
	for(int i=1;i<=len;i++){
//		cout<<b[i]<<" ";
		for(int j=i;j<=min(len,i+n-1);j++){
			if(b[j]<a[j-i+1]){
				res+=len-j+1;
				break;
			}
			if(b[j]==a[j-i+1]&&j-i+1!=n)
				res++;
		}
		if(res>k)
			return res;
	}
//	cout<<"   end\n";
	return res;
}
inline int ga(int x){
	if(x>=n)
		return (x+x-n+2)*(x-(x-n+2)+1)/2;
	else
		return x*(x+1)/2;
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++){
		char c;
		cin>>c;
		a[i]=c-'0';
	}
	if(id<=3){
		for(int i=n;i<=15;i++){
			for(int l=0;l<=i-n;l++){
				int r=i-n-l;
				for(int S=0;S<1<<l;S++){
					for(int S1=0;S1<1<<r;S1++){
						int cnt=0;
						for(int j=0;j<l;j++)
							d[++cnt]=((S>>j)&1);
						for(int j=1;j<=n;j++)
							d[++cnt]=a[j];
						for(int j=0;j<r;j++)
							d[++cnt]=((S1>>j)&1);
						if(check(d,cnt)==k){
							for(int j=1;j<=cnt;j++)
								cout<<d[j];
							cout<<"\n";
							return ;
						}
					}
				}
				
			}
		}
		cout<<"Impossible\n";
		return ;
	}
	if(id<=6){
		if(n*(n+1)/2-1>k){
			cout<<"Impossible\n";
			return ;
		}
		fill(f,f+2200,10000);
		fill(p,p+2200,0);
		f[0]=0;
		for(int i=1;i<=5;i++){
			for(int j=1;j<n;j++){
				int o=j*(j+1)/2;
//				cout<<o<<"\n";
				for(int S=o;S<=2200;S++)
					if(f[S]>f[S-o]+1+j)
						f[S]=f[S-o]+1+j,p[S]=j;
			}
		}
//		for(int i=1;i<=2000;i++)
//			cout<<i<<" "<<f[i]<<" "<<p[i]<<"\n";
		int mi=1000000,id=n;
		for(int i=n;;i++){
			if(ga(i)>k)
				break;
			if(ga(i)==k){
				for(int j=1;j<=i;j++)
					cout<<0;
				cout<<"\n";
				return ;
			}
			int OO=i+1+f[k-ga(i)];
	//		cout<<i<<" "<<OO<<"\n";
			if(OO<mi)
				mi=OO,id=i;
		}
		for(int j=1;j<=id;j++)
			cout<<0;
		cout<<1;
		k-=ga(id);
		while(k!=0){
			for(int i=1;i<=p[k];i++)
				cout<<0;
			k-=ga(p[k]);
			if(k)
				cout<<1;
		}
		cout<<"\n";
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false),cin.tie(NULL);
	cin>>id>>t;
	while(t--)
		solve();
	return 0;
}

