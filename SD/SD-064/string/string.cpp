#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=2004;
int f[N];
string s;
int c,T;
int as[500][500],ct;
int vs[N],nu[N];
int n,k;
void solve0(){
	if(n==1){
		printf("Impossible\n");
		return ;
	}
	for(int i=n-1;i<N;i++){
		f[i]=i*(n-1)-(1+(n-2))*(n-2)/2;
	}
	for(int i=1;i<n;i++){
		f[i]=(1+i)*i/2;
	}
	ct=0;int m=k;
	for(int i=N-1;i>=1;i--){
		while(f[i]<=m){
			as[0][++ct]=i;
			m-=f[i];
		}
		as[0][0]=ct;
	}
	int mi=ct,mii=0;
	for(int j=1;j<=10&&as[0][1]-j>=n;j++){
		as[j][1]=as[0][1]-j;
		m=k-f[as[0][1]-j];ct=1;
		for(int i=N-1;i>=1;i--){
			while(f[i]<=m){
				as[j][++ct]=i;
				m-=f[i];
			}
		}
		as[j][0]=ct;
		if(as[j][0]<mi){
			mi=as[j][0],mii=j;
		}
	}
//	cout<<as[mii][1]<<" "<<n<<endl;
	if(as[mii][1]<n){
		printf("Impossible\n");
		return ;
	}
	for(int i=1;i<=mi;i++){
	//cout<<as[mii][i]<<" ";
		for(int j=1;j<=as[mii][i];j++){
			putchar('0');
		}
		if(i!=mi)putchar('1');
	} 
	putchar('\n');
}
int check(int p,int nn){
	int vi=0,ni=-1;
	for(int i=0;i<=23;i++) vs[i]=nu[i]=0;
	while(p){
		if(p&1) vs[vi]=1;
		vi++;p>>=1;
	}
	int pp=1;
	for(int i=vi+1;i<=nn;i++) nu[++ni]=0;
	for(int i=vi-1;i>=0;i--) nu[++ni]=vs[i];
	for(int i=0;i<nn&&i+n-1<nn;i++){
		int fl=0;
	//	cout<<nu[i]<<" ";
		for(int j=0;j<n;j++){
			if(nu[i+j]!=s[j]-'0') fl=1;
		}
	//	cout<<"("<<pp<<")"<<" ";
		if(!fl) pp=0;
	}
//	cout<<endl;
	return pp;
}
int solve(int nn){
	int bg;
	if(nn==1) bg=0;
	else bg=(1<<(nn-1));
	for(int i=0;i<(1<<nn);i++){	
	//	cout<<i<<":"<<endl;
		if(check(i,nn)) continue;
	//	cout<<i<<endl;
		int cnt=0;
		for(int j=0;j<nn;j++){
		//	cout<<nu[j]<<" ";
			if(nu[j]<s[0]-'0') cnt+=nn-j;
			else if(nu[j]>s[0]-'0') cnt+=0;
			else{
				for(int k=0;k<n&&j+k<nn;k++){
					if(nu[j+k]==s[k]-'0'&&k!=n-1) cnt+=1;
					else if(nu[j+k]<s[k]-'0'){
						cnt+=nn-(j+k);
						break;
					}else if(nu[j+k]>s[k]-'0'){
						break;
					}
				}
			} 
		}
	//	cout<<endl<<cnt<<endl;
		if(cnt==k){
			for(int j=0;j<nn;j++) printf("%d",nu[j]);
			printf("\n");
			return 1;
		}
	}
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		cin>>s; 	
		if(c<4) {
			if(n==1&&s=="0"){
				printf("Impossible\n"); 
				continue;
			}
			int flll=0;
			for(int o=n;o<=15;o++){
				if(solve(o)==1){
					flll=1;
					break;
				}
			}
			if(flll==0) {
				printf("Impossible\n"); 
			}
		}
		if(c>=4&&c<=6) solve0();
	}
	return 0;
}

