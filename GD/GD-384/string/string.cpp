#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
//#define Jiuun_mky
bool LIZ_;
const int maxn=16,maxk=250;
int id_,T_,n,k;
int num;
short a[maxn],m;
void sol(int x){
	m=0;
	while(x) a[++m]=(x&1),x>>=1;
	reverse(a+1,a+1+m);
}
int juun[maxn];
void Solve(){
	cin>>n>>k;
	num=0;
	char ch;
	for(int i=1;i<=n;i++) cin>>ch,num=(num<<1)+(ch-'0');
	int ooo=num;
	for(int i=n+1;i<maxn;i++) num=num<<1;
	for(int len=0;len<maxn;len++){
		juun[len]=(1<<len+1)-1;
		const int state=(1<<len);
		for(int s=0;s<state;s++){
			bool fl=0;
			for(int i=0;i+n<=len;i++){
				fl=1;
				for(int j=0;j<n;j++) if((ooo>>j&1)^(s>>j+i&1)) fl=0;
				if(fl) break;
			}
			if(!fl) continue;
			int cnt=0;
			for(int i=0;i<len;i++){
				for(int j=i;j<len;j++){
					int qwq=(s&juun[j])>>i;
					for(int k=(j-i+2);k<maxn;k++) qwq<<=1;
//				if(s==12) cerr<<"qwq "<<len<<' '<<s<<' '<<i<<' '<<j<<' '<<num<<' '<<qwq<<'\n';
					if(qwq<num||(qwq==num&&(j-i+1)<n)) cnt++;
					if(cnt>k) break;
				}
			}
			if(cnt==k){
				for(int i=1;i<=len;i++) a[i]=s&1,s>>=1;
				for(int i=len;i>=1;i--) cout<<a[i];
				cout<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
bool JUUN_;
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id_>>T_;
	while(T_--) Solve();
	#ifdef Jiuun_mky
	cout<<"\n\nLIMIT "<<(clock()*1./CLOCKS_PER_SEC)<<"s "<<fixed<<setprecision(3)<<((&LIZ_-&JUUN_)/1000.)<<"mb\n";
	#endif
	return 0;
}
/*
0 1
4 20
1100
*/
