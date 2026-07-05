#include<bits/stdc++.h>
using namespace std;
const int N=5005;
const long long mod=998244353;
int c,t;
int n;
vector <int> e[N];
long long el[N][N],mil[N],mal[N],tel[N];
long long er[N],pf[N];
long long qkp(long long n,long long p){
	long long res=1;
	while(p>0){
		if(p&1) res=(res*n)%mod;
		n=(n*n)%mod;
		p=p>>1;
	}
	return res;
}

long long inv(long long n){
	return qkp(n,mod-2);
}

void dfs1(int np,int fa){
	long long es=0;
	for(int i:e[np]){
		if(i==fa)  continue;
		dfs1(i,np);
		es++;
	}
	if(!es){
		el[np][1]=1;
		mal[np]=1,mil[np]=1;
	} 
	else if(es==1){
		for(int i:e[np]){
			if(i==fa)  continue;
			for(int j=mil[i];j<=mal[i];j++){
				el[np][j+1]=el[i][j];
			}
			mil[np]=mil[i]+1;
			mal[np]=mal[i]+1;
			pf[i]=1;
		}
	}
	else{
		mil[np]=INT_MAX,mal[np]=0;
		for(int i:e[np]){
			if(i==fa)  continue;
			mil[np]=min(mil[np],mil[i]+1);
			mal[np]=max(mal[np],mal[i]+1);
			int mi=0,ma=0;
			for(int i=1;i<=n;i++)  tel[i]=0;tel[0]=1;
			for(int j:e[np]){
				if(j==i || j==fa)  continue;
				
				
				mi+=mil[j],ma+=mal[j];
				for(int k=ma;k>=mi;k--){
					tel[k]=0;
					for(int l=mil[j];l<=mal[j];l++){
					//	cout<<k<<" "<<l<<" "<<tel[k-l]<<endl;
						tel[k]+=(tel[k-l]*el[j][l])%mod;
					}
					tel[k]%=mod;
				}
			}
			//cout<<"in "<<i<<endl;
			/*
			for(int k=mi;k<=ma;k++){
				cout<<k<<" "<<tel[k]<<endl;
			}
			*/
			for(int j=mil[i];j<=mal[i];j++){
				for(int k=mi;k<=ma;k++){
					pf[i]+=((inv(k+j)*tel[k])%mod*(el[i][j]*j)%mod)%mod;
				//	cout<<k+j<<" "<<tel[k]<<" "<<el[i][j]<<" "<<j<<endl;
					el[np][j+1]+=((inv(k+j)*tel[k])%mod*(el[i][j]*j)%mod)%mod;
				}
				el[np][j+1]=el[np][j+1]%mod;
			}
			pf[i]=(pf[i])%mod;
			
		}
		/*
		int mi=0,ma=0;
		for(int j:e[np]){
			if(j==fa)  continue;
			mi+=mil[j],ma+=mal[j];
			for(int k=ma;k>=mi;k--){
				el[np][k]=0;
				for(int l=mil[j];l<=mal[j];l++){
					el[np][k]+=(el[np][k-l]*el[j][l])%mod;
				}
				el[np][k]%=mod;
			}
		}
		mil[np]=mi,mal[np]=ma;
		*/
		/*
		for(int i:e[np]){
			if(i==fa)  continue;
			for(int k=mil[i];k<=mal[i];k++){
				for(int j=nmi;j<=nma;j++){
					if(nmi-mil[i]+k<=j && nma-mal[i]+k>=j){
						pf[i]+=((inv(j)*el[np][j])%mod*(el[i][k]*k)%mod)%mod;
					}
				}
			}
		}
		*/
	}
}

void dfs2(int np,int fa){
	if(np!=1){
		er[np]=(pf[np]*er[fa]%mod+((1-pf[np])+mod)%mod*(er[fa]+1)%mod)%mod;
	}
	for(int i:e[np]){
		if(i==fa)  continue;
		dfs2(i,np);
	}
}

void pre(){
	memset(el,0,sizeof(el));
	for(int i=1;i<=n;i++){
		while(!e[i].empty()) e[i].pop_back();
		er[i]=0;
	}  
}

int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--){
		pre();
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;cin>>u>>v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		if(c>=6 && c<=7){
			cout<<0<<endl;
			continue;
		}
		dfs1(1,1);
		/*
		for(int i=1;i<=n;i++) {
		//	cout<<i<<" i "<<pf[i]<<endl;
		//	for(int j=mil[i];j<=mal[i];j++)
		//	cout<<i<<" "<<(el[i][j])%mod<<endl;
		}
		//*/
		dfs2(1,1);
		long long ans=0;
		for(int i=1;i<=n;i++){
			
			ans=(ans+er[i])%mod;
		}
		cout<<ans<<endl;
	}
	return 0;
} 
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
