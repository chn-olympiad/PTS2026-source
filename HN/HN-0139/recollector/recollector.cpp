#include<bits/stdc++.h>
using namespace std;
long long c,t,n,uu,vv,f[5005][5005],g[5005][5005],h[5005][5005],siz[5005],u[5005][5005],nn[5005],d[5005],cx[5005],f2[5005],op=0;
vector<long long> v[5005];
const long long mod=998244353;
long long pow2(long long a1,long long b1){
	long long c1=1;
	while(b1!=0){
		if(b1%2==1){
			c1=c1*a1%mod;
		}
		a1=a1*a1%mod;
		b1/=2;
	}
	return c1;
}
void abc(long long a1,long long b1){
	siz[a1]=1;
	for(int i=0;i<(int)v[a1].size();i++){
		long long tt=v[a1][i];
		if(tt!=b1){
			//cout<<a1<<":"<<tt<<endl;
			abc(tt,a1);
		}
	}
	long long qq=0,ww=0;
	for(int i=0;i<=n+1;i++){
		h[0][i]=0;
	}
	h[0][0]=1;	
	for(int i=0;i<(int)v[a1].size();i++){
		long long tt=v[a1][i];
		if(tt!=b1){
			//cout<<a1<<":"<<tt<<endl;
			qq++;
			for(int j=0;j<=siz[a1]+siz[tt];j++){
				h[qq][j]=0;
			}
			for(int j=0;j<=siz[a1];j++){
				for(int k=1;k<=siz[tt];k++){
					h[qq][j+k]=(h[qq][j+k]+h[qq-1][j]*g[tt][k])%mod;
				}
			}
			siz[a1]+=siz[tt];
		}
	}
//	for(int i=1;i<=qq;i++){
//		for(int j=1;j<=siz[a1];j++){
//			cout<<a1<<" "<<i<<" "<<j<<" "<<h[i][j]<<endl;
//		}
//	}
	for(int i=0;i<=n+1;i++){
		u[qq+1][i]=0;
	}
	u[qq+1][0]=1;	
	for(int i=(int)v[a1].size()-1;i>=0;i--){
		long long tt=v[a1][i];
		if(tt!=b1){
			
			for(int j=0;j<=siz[a1]+siz[tt];j++){
				u[qq][j]=0;
			}
			for(int j=0;j<=siz[a1];j++){
				for(int k=1;k<=siz[tt];k++){
					u[qq][j+k]=(u[qq][j+k]+u[qq+1][j]*g[tt][k])%mod;
				}
			}
			qq--;
			//siz[a1]+=siz[tt];
		}
	}	
	qq=0;
	ww=1;
	
	for(int i=0;i<(int)v[a1].size();i++){
		
		long long tt=v[a1][i];
		if(tt!=b1){
			qq++;
			for(int j=0;j<=siz[a1];j++){
				d[j]=0;
			}
			for(int j=0;j<=ww;j++){
				for(int k=0;k<=siz[a1]-ww-siz[tt];k++){
					d[j+k]=(d[j+k]+h[qq-1][j]*u[qq+1][k])%mod;
				}
			}
			//for(int j=0;j<=siz[a1]-siz[tt];j++){
				//cout<<a1<<">"<<tt<<">"<<j<<">"<<d[j]<<endl;
			//}
			ww+=siz[tt];
			//siz[a1]+=siz[tt];
			for(int j=1;j<=siz[tt];j++){
				for(int k=0;k<=siz[a1]-siz[tt];k++){
					g[a1][j+1]=(g[a1][j+1]+g[tt][j]*d[k]%mod*nn[j+k]%mod*j)%mod;
					cx[tt]=(cx[tt]+g[tt][j]*d[k]%mod*nn[j+k]%mod*j)%mod;
				}
				//cout<<a1<<" "<<tt<<" "<<j+1<<" "<<g[a1][j+1]<<endl;
			}
		}
	}		
//	for(int i=1;i<=qq;i++){
//		for(int j=1;j<=siz[a1];j++){
//			cout<<a1<<" "<<i<<" "<<j<<" "<<u[i][j]<<endl;
//		}
//	}
	if(qq==0){
		g[a1][1]=1;
	}
	return ;
}
void abc2(long long a1,long long b1){
	if(a1!=1){
		f2[a1]=(f2[b1]*cx[a1]+(1-cx[a1]+mod)%mod*(f2[b1]+1))%mod;
	}
	for(int i=0;i<(int)v[a1].size();i++){
		long long tt=v[a1][i];
		if(tt!=b1){
			abc2(tt,a1);
		}
	}
	return ;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n;i++){
			v[i].clear();
		}
		for(int i=1;i<=n-1;i++){
			cin>>uu>>vv;
			v[uu].push_back(vv);
			v[vv].push_back(uu);
		}
		for(int i=1;i<=n;i++){
			nn[i]=pow2(i,mod-2);
			//cout<<i<<" "<<nn[i]<<endl;
		}
		//cout<<99824436ll*10ll%mod<<endl;
		for(int i=1;i<=n;i++){
			for(int j=0;j<=n+1;j++){
				f[i][j]=g[i][j]=cx[i]=0;
			}
			f2[i]=0;
		}
		abc(1,0);
		//for(int i=1;i<=n;i++){
			//for(int j=1;j<=n;j++){
				//cout<<i<<" "<<j<<" "<<g[i][j]<<endl;
			//}
		//}
		abc2(1,0);
		op=0;
		for(int i=1;i<=n;i++){
			op=(op+f2[i])%mod;
			//cout<<cx[i]<<" "<<f2[i]<<endl;
		}
		cout<<op<<endl;
	}
	return 0;
}
//0 2
//5
//1 2
//1 3
//2 4
//2 5
//0 2
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8
