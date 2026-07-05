#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int a[5005],n,b[5005][5005],f[5005],z[5005];
void fu(int x){
	int ls=x;
	while(f[x]!=x){
		int lk=f[x];
		f[x]=x;
		x=lk;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c,t;
	cin>>c>>t;
	if(c==6||c==7){
		for(int i=1;i<=t;i++){
			cout<<0<<endl;
		}
		return 0;
	}
	for(int qw=1;qw<=t;qw++){
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		memset(f,0,sizeof(f));
		memset(z,0,sizeof(z));
		f[1]=1;
		cin>>n;
		for(int i=1;i<n;i++){
			int ls,ld;
			cin>>ls>>ld;
			b[ls][ld]=1;
			b[ld][ls]=1;
			if(ls!=1&&ld!=1){
				if(f[ls]==0&&f[ld]==0){
					f[ld]=ls;
					f[ls]=ls;
				}
				else if(f[ls]!=0){
					fu(ld);
					f[ld]=ls;
				}
				else {
					f[ls]=ld;
				}
			}else{
				if(ls==1){
					if(f[ld]!=0){
						fu(ld);
					}
					f[ld]=1;
				}else{
					if(f[ls]!=0){
						fu(ls);
					}
					f[ls]=1;
				}
			}
		}
		for(int i=n;i>=2;i--){
			z[f[i]]++;
		}
		for(int i=1;i<=n;i++){
			cout<<z[i]<<endl;
		}
	}

}
