#include<bits/stdc++.h>
using namespace std;
void dd(int &ss){
	ss=0;
	char ch=getchar();int ff=1;
	while(ch<'0'||ch>'9'){if(ch=='-')ff=-1;ch=getchar();}
	while('0'<=ch&&ch<='9')ss=ss*10+ch-'0',ch=getchar();
	ss*=ff;
}
const int N=1e3+5;
int n,m,T,C,ans;
int sum[N];
int aa[N],a[N],b[N],anss[N],op[N];
int ppp(){
	for(int i=n+1;i<=n*2;++i)aa[i]=a[i-n];
	int l=n+1,r=n*2;
	for(int i=1;i<=n-m;++i){
		if(op[i]==1)aa[r+1]=aa[l]^aa[l+1],l+=2,++r;
		else aa[l-1]=aa[r]^aa[r-1],r-=2,--l;
	}
	// cout<<l<<' '<<r<<'\n';
	// cout<<aa[l]<<' '<<aa[l+1]<<' '<<aa[r]<<"NMC\n";
	for(int i=1;i<=m;++i){
		if(aa[l]!=b[i])return 0;
		++l;
	}
	for(int i=1;i<=n-m;++i)
		anss[i]=op[i];
	return 1;
}
void dfs(int x){
	if(x==n-m+1){
		// cout<<op[1]<<" "<<op[2]<<"SDLK\n";
		if(ppp())ans=1;
		return ;
	}
	op[x]=2;
	dfs(x+1);
	op[x]=1;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	dd(C),dd(T);
	while(T--){
		dd(n),dd(m);
		for(int i=1;i<=n;++i)dd(a[i]),sum[i]=sum[i-1]^a[i];
		for(int i=1;i<=m;++i)dd(b[i]);
		if(4<=C&&C<=6){
			if(sum[n]!=(b[1]^b[2])){
				cout<<"No\n";
				continue;
			}
			int anss=0,ansl=0,ansr=0;
			for(int i=1;i<=n&&!anss;++i)
			for(int j=i;j<=n;++j){
				if((j-i+1)%3==0)continue;
				int sp=0,pos=1;
				if((j-i+1)%3==2)sp^=1;
				int sl=i-1,sr=n-j;
				sl%=3,sr%=3;
				if(sl==sr)continue;
				if(sl==0&&sr==1)pos=0;
				if(sl==2&&sr==0)pos=0;
				if(sl==1&&sr==2)pos=0;
				sp^=pos;++sp;
				if((sum[i-1]^sum[j])!=b[sp])continue;
				anss=1;ansl=i,ansr=j;
				break;
			}
			if(anss){
				cout<<"Yes\n";
				int suml=ansl-1;
				int sumr=n-ansr;int opo=0;
				while((suml+sumr)>1){
					if(suml<=1)cout<<2<<" ",++suml,sumr-=2;
					else cout<<1<<' ',suml-=2,++sumr;
					++opo;
				}
				int opp=(suml==1);
				suml=ansr-ansl+1;
				// cerr<<suml<<' '<<ansl<<' '<<n-ansr<<" "<<opo<<'\n';
				while(suml>=4)cout<<opp+1<<' '<<opp+1<<' '<<(opp^1)+1<<' ',suml-=3;
				cout<<'\n';
			}
			else cout<<"No\n";
			continue;
		}
		if(C==3){
			int summ=0;
			for(int i=1;i<=n;++i)
			summ^=a[i];
			if(summ==b[1]){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)
				cout<<1<<' ';
			}
			else cout<<"No";
			cout<<'\n';
			continue;
		}
		if(C<=2){
			ans=0;
			dfs(1);
			if(ans==1){
				cout<<"Yes\n";
				for(int i=1;i<=n-m;++i)
				cout<<anss[i]<<' ';
			}
			else cout<<"No";
			cout<<'\n';
			continue;
		}
		cout<<"No\n";
	}
}
//./checker night3.in night.out