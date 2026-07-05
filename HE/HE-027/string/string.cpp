#include<bits/stdc++.h>
using namespace std;
char ch[200];
int cs,cases,n,m,bfch;
inline int get(int x,int y,int z,int len){
	x>>=(len-z);
	x&=((1<<(z-y+1))-1);
	return x;
}
inline void bf(){
	bfch=0;
	for(int i=1;i<=n;++i){
		bfch=bfch<<1|(ch[i]=='1');
	}
	int ans=0,asln=0;
	for(int ll=n;ll<17;++ll){
		for(int i=0;i<(1<<ll);++i){
			bool bb=1;
			for(int j=1;j+n-1<=ll;++j){
				if(get(i,j,j+n-1,ll)==bfch){
					bb=0;
					break;
				}
			}
			if(bb)
			continue;
			// for(int j=ll-1;~j;--j){
			// 	cout<<((i>>j)&1);
			// }
			// cout<<endl;
			int rtr=0;
			for(int j=ll-1;~j;--j){
				int k=j,tem=n-1;
				for(;(~k)&&(~tem)&&((i>>k)&1)==((bfch>>tem)&1);--k,--tem){
					if(tem)
					++rtr;
				}
				// cout<<k<<" "<<tem<<"--"<<rtr<<endl;
				if(k==-1||tem==-1)
				continue;
				if(((i>>k)&1)<((bfch>>tem)&1)){
					rtr+=k+1;
				}
				// cout<<k<<" "<<tem<<"  "<<rtr<<endl;
			}
			// cout<<rtr<<endl;
			if(rtr==m){
				ans=i;
				asln=ll;
				goto placea;
			}
		}
	}
	placea:;
	if(!asln){
		printf("Impossible\n");
	}else{
		for(int i=asln-1;~i;--i){
			printf("%d",(ans>>i)&1);
		}
		printf("\n");
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&cs,&cases);
	for(;cases;--cases){
		scanf("%d%d %s ",&n,&m,ch+1);
		if(cs<4){
			bf();
			continue;
		}
		// cout<<m<<endl;
		m-=(((n-1)*n)>>1)+n-1;
		if(m<0){
			printf("Impossible\n");
			continue;
		}
		for(int i=1;i<=n;++i){
			printf("0");
		}
		for(;m>=n-1;m-=n-1){
			printf("0");
		}
		// cout<<m<<endl;
		for(;m;){
			printf("1");
			int t1=0;
			for(int i=1;t1+i<=m;t1+=i,++i){
				printf("0");
			}
			m-=t1;
		}
		printf("\n");
	}
	return 0;
}