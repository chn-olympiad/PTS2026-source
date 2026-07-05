#include <bits/stdc++.h>
#define int long long 
#define mk make_pair
#define fi first
#define se second
using namespace std;
const int N=255,p=1145141,MOD=998244853;
int CCC,T,n,m,a[N],b[N],qz[N],hs1[N],hs2[N],inv[N],mi[N];
vector<pair<int,int> > ans;
void cc(pair<int,int> x){
	while(x.fi>=2||x.se>=2){
		while(x.fi>=2){
			cout<<"1 ";
			x.fi-=2,x.se++;
		}
		while(x.se>=2){
			cout<<"2 ";
			x.se-=2,x.fi++;
		}
	}
}
int ksm(int x,int k){
	int anss=1;
	while(k){
		if(k&1)anss=anss*x%MOD;
		x=x*x%MOD;
		k=k/2;
	}
	return anss;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>CCC>>T;
	mi[0]=inv[0]=1;
	for(int i=1;i<N;i++){
		mi[i]=mi[i-1]*p%MOD;
		inv[i]=ksm(inv[i],MOD-2);
	}
	while(T--){
		cin>>n>>m;
		for(int i=1;i<=n;i++)cin>>a[i],qz[i]=qz[i-1]^a[i];
		a[n+1]=0;
		for(int i=1;i<=m;i++)cin>>b[i];
		for(int i=1;i<=n;i++){
			hs1[i]=(hs1[i-1]+mi[i]*a[i])%MOD;
		}
		for(int i=1;i<=m;i++){
			hs2[i]=(hs2[i-1]+mi[i]*b[i])%MOD;
		}
		int sum1=0;
		for(int i=0;i<=n;i++){
			sum1^=a[i];
			int sum2=0;
			for(int j=0;j<=n;j++){
				sum2^=a[n-j+1];
				if(i==0&&j==0)continue;
				if(n-i-j+1<m)continue;
				int x=i-j;
				x=(x+3*n)%3;
				if(x==1){//left
					int nw=sum1^sum2;
					for(int k=1;k<=m;k++){
						if(b[k]==nw){
							ans.clear();
							int r=n-j,w=0,flag=1;
							for(int p=k-1;p>=1;p--){
								w=0;
								int qwq=r;
								while((w!=b[p]||(abs(qwq-r)%3!=2))&&r>i){
									w^=a[r],r--;
								}
								if((w!=b[p])||(abs(qwq-r)%3!=2)){
									flag=0;
									break;
								}
								ans.push_back(mk(0,abs(qwq-r)));
							}
							if(flag==0)break;
//							int bol=0;
							
							for(int p=m;p>=k+1;p--){
//								if(((hs1[r]-hs1[i]+MOD)%MOD*inv[i]%MOD)==(hs2[p]-hs2[k]+MOD)%MOD*inv[k]%MOD){
//									bol=1;
//									break;
//								}
								w=0;
								int qwq=r;
								while((w!=b[p]||(abs(qwq-r)%3!=1))&&i+1<=r){
									w^=a[r],r--;
								}
								if(w!=b[p]||(abs(qwq-r)%3!=1)){
									flag=0;
									break;
								}
								ans.push_back(mk(0,abs(qwq-r)));
							}
//							if(flag==1&&l<=r+1&&(qz[r]^qz[l-1])==0){
							if(flag==1&&(i==r)){
								cout<<"Yes\n";
								cc(mk(i,j));
								for(int p=0;p<ans.size();p++){
									cc(ans[p]);
								}
								cout<<"\n";
								goto ed;
							}
						}
					}
				}else if(x==2){//right
					int nw=sum1^sum2;
					for(int k=1;k<=m;k++){
						if(b[k]==nw){
							ans.clear();
							int r=n-j,w=0,flag=1;
							int l=i+1;
							for(int p=k+1;p<=m;p++){
								w=0;
								int qwq=l;
								while((w!=b[p]||(abs(qwq-l)%3!=2))&&l<=n-j){
									w^=a[l],l++;
								}
								if(w!=b[p]||(abs(qwq-l)%3!=2)){
									flag=0;
									break;
								}
								ans.push_back(mk(abs(qwq-l),0));
							}
							if(flag==0)break;
							for(int p=k-1;p>=1;p--){
								w=0;
								int qwq=r;
								while((w!=b[p]||(abs(qwq-r)%3!=1))&&r>=l){
									w^=a[r],r--;
								}
								if((w!=b[p])||(abs(qwq-r)%3!=1)){
									flag=0;
									break;
								}
								ans.push_back(mk(abs(qwq-r),0));
							}
							
//							if(flag==1&&l<=r+1&&(qz[r]^qz[l-1])==0){
							if(flag==1&&l==r+1){
								cout<<"Yes\n";
								cc(mk(i,j));
								for(int p=0;p<ans.size();p++){
									cc(ans[p]);
								}
								cout<<"\n";
								goto ed;
							}
						}
					}
				}
			}
		}
		cout<<"No\n";
		ed:;
	}
}
/*
0 1
5 3
2 3 4 5 6
6 1 1



*/
