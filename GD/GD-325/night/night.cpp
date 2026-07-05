#include<bits/stdc++.h>
using namespace std;
const long long base1=13111,base2=233,mod=998244353;
long long qpow(long long a,long long b){
	long long res=1;
	while(b){
		if(b&1)res*=a,res%=mod;
		a*=a,a%=mod;
		b>>=1;
	}
	return res;
}
long long c,T,n,m,a[255],b[255],p[755],pw1[255],pw2[255],inv1[255],inv2[255],cz[255],cnt,mb1,mb2,cnt1[35],cnt2[35],p2[35];
void dfs(long long dep,long long l,long long r,long long hsh1,long long hsh2){
	for(long long i=l;i<=r;i++)cout<<p[i]<<" \n"[i==r];
	if(dep==n-m+1){
//		cout<<hsh1<<" "<<hsh2<<" "<<mb1<<" "<<mb2<<'\n';
		if(hsh1==mb1&&hsh2==mb2&&cnt==0){
			cnt++;
			cout<<"Yes"<<'\n';
			for(long long i=1;i<=n-m;i++)cout<<cz[i]<<" \n"[i==n-m];
			if(n==m)cout<<'\n';
		}
		return ;
	}
	if(cnt)return ;
	cz[dep]=1;
	long long pre1=p[r+1],pre2=p[l],pre3=p[l+1];
	p[r+1]=p[l]^p[l+1];
	dfs(dep+1,l+2,r+1,((hsh1-p[l]*pw1[r-l]%mod+mod-p[l+1]*pw1[r-l-1]%mod+mod)%mod*base1%mod+p[r+1])%mod,((hsh2-p[l]*pw2[r-l]%mod+mod-p[l+1]*pw2[r-l-1]%mod+mod)%mod*base2%mod+p[r+1])%mod);
	p[r+1]=pre1,p[l]=pre2,p[l+1]=pre3;
	pre1=p[l-1],pre2=p[r],pre3=p[r-1];
	cz[dep]=2;
	p[l-1]=p[r]^p[r-1];
	dfs(dep+1,l-1,r-2,((hsh1-p[r]-p[r-1]*base1%mod+mod)*inv1[2]%mod+p[l-1]*pw1[r-l-1]%mod)%mod,((hsh2-p[r]-p[r-1]*base2%mod+mod)*inv2[2]%mod+p[l-1]*pw2[r-l-1]%mod)%mod);
	p[l-1]=pre1,p[r]=pre2,p[r-1]=pre3;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>T;
	pw1[0]=1,pw2[0]=1,p2[0]=1;
	for(long long i=1;i<=31;i++)p2[i]=p2[i-1]*2;
	for(long long i=1;i<=250;i++)pw1[i]=pw1[i-1]*base1%mod,inv1[i]=qpow(pw1[i],mod-2);
	for(long long i=1;i<=250;i++)pw2[i]=pw2[i-1]*base2%mod,inv2[i]=qpow(pw2[i],mod-2);
	if(c<=2){
		while(T--){
			cin>>n>>m;
			cnt=0;
			long long mmb1=0,mmb2=0;
			mb1=0,mb2=0;
			for(long long i=1;i<=n;i++)cin>>a[i],mmb1=mmb1*base1%mod+a[i],mmb1%=mod,mmb2=mmb2*base2%mod+a[i],mmb2%=mod,p[i+n-1]=a[i];
			for(long long i=1;i<=m;i++)cin>>b[i],mb1=mb1*base1%mod+b[i],mb1%=mod,mb2=mb2*base2%mod+b[i],mb2%=mod;
			dfs(1,n,2*n-1,mmb1,mmb2);
			if(cnt==0){
				cout<<"No"<<'\n';
			}
		}
		return 0;
	}
	if(c==3){
		while(T--){
			cin>>n>>m;
			long long op=0;
			for(long long i=1;i<=n;i++)cin>>a[i],op^=a[i];//,mmb1=mmb1*base1%mod+a[i],mmb1%=mod,mmb2=mmb2*base2%mod+a[i],mmb2%=mod;
			for(long long i=1;i<=m;i++)cin>>b[i];//,mb1=mb1*base1%mod+b[i],mb1%=mod,mb2=mb2*base2%mod+b[i],mb2%=mod;
			if(op==b[1]){
				cout<<"Yes"<<'\n';
				for(long long i=1;i<=n-m;i++)cout<<1<<" \n"[i==n-m];
				if(n==m)cout<<'\n';
			}
			else cout<<"No"<<'\n';
		}
		return 0;
	}
	if(c>=7&&c<=11){
		while(T--){
			cin>>n>>m;
			for(long long i=1;i<=n;i++)cin>>a[i],p[i+n-1]=a[i];
			for(long long i=1;i<=m;i++)cin>>b[i];
			long long l=n,r=2*n-1;
			for(long long i=1;i<=n-m;i++){
				if(p[r]==1||p[r-1]==1)p[r+1]=p[l]^p[l+1],cz[i]=1,r++,l+=2;
				else p[l-1]=p[r]^p[r-1],l--,r-=2,cz[i]=2;
			}
			bool flag=true;
			for(long long i=1;i<=m;i++)flag&=p[i+l-1]==b[i];
			if(flag){
				cout<<"Yes"<<'\n';
				if(n==m)cout<<'\n';
				for(long long i=1;i<=n-m;i++){
					cout<<cz[i]<<" \n"[i==n-m];
				}
			}
			else cout<<"No"<<'\n';
		}
		return 0;
	}
	if(c>=5&&c<=21){
		while(T--){
			cin>>n>>m;
			for(long long i=1;i<=n;i++)cin>>a[i];
			for(long long i=1;i<=m;i++)cin>>b[i];
			cout<<"Yes"<<'\n';
			if(n==m)cout<<'\n';
			for(long long i=1;i<=n-m;i++){
				cout<<i%2+1<<" \n"[i==n-m];
			}
		}
		return 0;
	}
	if(c>3){
		while(T--){
			cin>>n>>m;
			for(long long i=1;i<=n;i++)cin>>a[i];
			for(long long i=1;i<=m;i++)cin>>b[i];
			for(long long i=0;i<=31;i++)cnt1[i]=cnt2[i]=0;
			for(long long i=1;i<=n;i++){
				for(long long j=31;j>=0;j--){
					if(a[i]>=p2[j])cnt1[j]++,a[i]-=p2[j];
				}
			}
			for(long long i=1;i<=m;i++){
				for(long long j=31;j>=0;j--){
					if(b[i]>=p2[j])cnt2[j]++,b[i]-=p2[j];
				}
			}
			bool flag=true;
			for(long long i=31;i>=0;i--)flag&=cnt1[i]%2==cnt2[i]%2;
			if(flag){
				cout<<"Yes"<<'\n';
				if(n==m)cout<<'\n';
				for(long long i=1;i<=n-m;i++){
					cout<<i%2+1<<" \n"[i==n-m];
				}
			}
			else cout<<"No"<<'\n';
		}
		return 0;
	}
}
