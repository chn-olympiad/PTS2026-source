#include<bits/stdc++.h>
#define ll long long
using namespace std;
inline int read(){
	int sum=0,x=1;
	char ch;
	ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')x=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		sum=(sum<<1)+(sum<<3)+(ch^48);
		ch=getchar();
	}
	return sum*x;
}
ll c,T,n,k,sumxk,ansxl,kk;
string s,sxk,ansxs,sxt;
ll crl,srl,sxl;
char cr[30];
bool crp,srp;
ll ans,Sfx,sxx,syy;
void dfs(int x){
	if(x-1>=ansxl&&(ansxl!=0))return ;
	if(x>=n+1){
		sxl=x-1;
		srp=0;sumxk=0;
		for(int xl=1;xl<=sxl-n+1;xl++){
			crp=1;
			for(int xr=xl;xr<=xl+n-1;xr++){
				if(cr[xr]!=s[xr-xl]){
					crp=0;
					break;
				}
			}
			if(crp==1){
				srp=1;
				break;
			}
		}
		if(srp==1){		
			sxt="";
			for(int xl=1;xl<=sxl;xl++)sxt+=cr[xl];
			for(int xl=1;xl<=sxl;xl++){
				for(int xr=xl;xr<=sxl;xr++){
					crp=0;crl=xr-xl+1;sxk="";
					for(int xk=1;xk<=crl;xk++){
						sxk+=cr[xl+xk-1];
					}
					sumxk+=(s>sxk);
				}
			}
			if(sumxk==k&&(sxt.size()<ansxl||(ansxl==0)))ansxs=sxt,ansxl=sxt.size();			
		}
	}
	if(x>=16)return ;
	cr[x]='0';
	dfs(x+1);
	cr[x]='1';
	dfs(x+1);
	return ;
}
inline ll fx(int s,int n){
	if(s>=n)return (2*s+2-n)*(n-1)/2;
	return s*(s+1)/2;
}
inline void workk(){
	n=read();k=read();
	cin>>s;
	if(c<=3){
		ansxl=0;
		dfs(1);
		if(ansxl!=0)cout<<ansxs<<endl;
		else printf("Impossible\n");
	}else if(c<=6){
		ll mid,xl,xr;
		sxx=syy=0;
		if(fx(n,n)>k){
			printf("Impossible\n");
			return ;
		}
		kk=k;
		while(kk>0){
			xl=1;xr=((2*kk)/(n-1)+n)/2+20;
			while(xl<=xr){
				mid=(xl+xr)>>1;
				if(fx(mid,n)<=kk)xl=mid+1,ans=mid;
				else xr=mid-1;
			}
			Sfx=fx(ans,n);
			kk-=Sfx;
			sxx+=ans+1;
		}
		kk=k;
		while(kk>0){
			xl=1;xr=((2*kk)/(n-1)+n)/2+20;
			while(xl<xr){
				mid=(xl+xr)>>1;
				if(fx(mid,n)<=kk)xl=mid+1,ans=mid;
				else xr=mid-1;
			}
			Sfx=fx(ans,n);
			kk-=Sfx;
			syy+=ans+1;
		}
		kk=k;
		if(sxx<syy){
			while(kk>0){
				xl=1;xr=((2*kk)/(n-1)+n)/2+20;
				while(xl<=xr){
					mid=(xl+xr)>>1;
					if(fx(mid,n)<=kk)xl=mid+1,ans=mid;
					else xr=mid-1;
				}
				Sfx=fx(ans,n);
				kk-=Sfx;
				for(int i=1;i<=ans;i++)printf("0");
				if(kk==0)break;
				printf("1");
			}	
		}else{
			while(kk>0){
				xl=1;xr=((2*kk)/(n-1)+n)/2+20;
				while(xl<xr){
					mid=(xl+xr)>>1;
					if(fx(mid,n)<=kk)xl=mid+1,ans=mid;
					else xr=mid-1;
				}
				Sfx=fx(ans,n);
				kk-=Sfx;
				for(int i=1;i<=ans;i++)printf("0");
				if(kk==0)break;
				printf("1");
			}
		}
		printf("\n");
	}else if(){
		
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	c=read();T=read();
	while(T--){
		workk();	
	}
	return 0;
}
