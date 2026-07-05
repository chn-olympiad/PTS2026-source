#include<bits/stdc++.h>
using namespace std;

inline int read(){
	char ch=getchar();
	int sum=0,f=1;
	while(!(ch>='0'&&ch<='9')){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		sum=(sum<<3)+(sum<<1)+ch-'0';
		ch=getchar();
	}
	return sum*f;
}
int Testid,T,n,k;
string s;
//A
char ansa[16];
bool dfs(int id,int maxid,int bh,int c){
	//cout<<id<<","<<maxid<<"::"<<bh<<","<<c<<"\n";
	if(id==maxid+1){
		if(bh!=2)return false;
		int cnt=0;
		for(int lens=0;lens<maxid;++lens){
			for(int i=1;i+lens<=maxid;++i){
				string ss="";
				for(int j=i;j<=i+lens;++j){
					ss+=ansa[j];
				}
				if(ss<s)++cnt;
			}
		}
		if(cnt==k)return true;
		return false;
	}
	if(bh==1){
		ansa[id]=s[c];
		if(c+1==n)return dfs(id+1,maxid,2,c);
		return dfs(id+1,maxid,1,c+1);
	}
	ansa[id]='0';
	if(dfs(id+1,maxid,bh,c))return true;
	ansa[id]='1';
	if(dfs(id+1,maxid,bh,c))return true;
	if(bh==0){
		ansa[id]=s[c];
		if(c+1==n)return dfs(id+1,maxid,2,c);
		return dfs(id+1,maxid,1,c+1);
	}
	return false;
}
//A

//B
int cf[205];
int ansb[205],cntB;
int check(int x){
	if(x<=n-1)return cf[x];
	return cf[n-1]+(n-1)*(x-n+1);
}
bool solveB(){
	for(int i=1;i<=n;++i){
		cf[i]=cf[i-1]+i;
	}
	if(cf[n]-1>k)return true;
	while(k>3*n){
		int l=1,r=k,mid;
		while(l<=r){
			mid=(l+r)/2;
			if(check(mid)<=k-n||check(mid)==k)l=mid+1;
			else r=mid-1;
		}
		ansb[++cntB]=r;
		k-=check(r);
	}
	return false;
}
//B

//C
int solveC(){
	if(n*(n+1)/2-1>k)return -1;
	int l=1,r=k,mid;
	while(l<=r){
		mid=(l+r)/2;
		if(mid*(mid+1)/2-1>=k)r=mid-1;
		else l=mid+1;
	}
	return l;
}
//C
signed main(){
	//cout<<63*64/2<<","<<19*10<<",";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	Testid=read();
	T=read();
	while(T--){
		n=read();
		k=read();
		cin>>s;
		if(s=="0"){
			printf("Impossible\n");
			continue;
		}
		if(Testid>=1&&Testid<=3){
			bool flag=true;
			for(int i=n;i<=16;++i){
				//cout<<"i:"<<i<<"\n";
				if(dfs(1,i,0,0)){
					for(int j=1;j<=i;++j){
						printf("%c",ansa[j]);
					}
					printf("\n");
					flag=false;
					break;
				}
			}
			if(flag)printf("Impossible\n");
			continue;
		}
		if(Testid>=4&&Testid<=6){
			cntB=0;
			if(solveB())printf("Impossible\n");
			else{
				for(int i=1;i<=cntB;++i){
					for(int j=1;j<=ansb[i];++j){
						putchar('0');
					}
					if(i!=cntB||k!=0)putchar('1');
				}
				if(k!=0){
					for(int i=1;i<=k;++i){
						//cout<<"i:"<<i<<"\n";
						if(dfs(1,i,2,0)){
							for(int j=1;j<=i;++j){
								printf("%c",ansa[j]);
							}
							printf("\n");
							break;
						}
					}	
				}
				else{
					printf("\n");
				}
			}
			continue;
		}
		
		if(Testid>=7&&Testid<=9){
			int res=solveC();
			if(res==-1)printf("Impossible\n");
			else if(k==n+1){
				for(int i=1;i<=k;++i)putchar('1');
				putchar('\n');
			}
			else{
				int sum=res*(res+1)/2;
				int c=sum-k-1,cc=0;
				//cerr<<res<<":"<<sum<<":"<<c<<"\n";
				if(c>res-n){
					cc=c-res+n;
				}
				for(int i=1;i<=res-n-c;++i)putchar('0');
				for(int i=1;i<=n;++i)putchar('1');
				if(cc==0)for(int i=1;i<=c;++i)putchar('0');
				else{
					for(int i=1;i<=c-n-cc;++i)putchar('0');
					for(int i=1;i<=n;++i)putchar('1');
					for(int i=1;i<=cc;++i)putchar('0');
				}
				putchar('\n');
			}
			continue;
		}
		bool flag=true;
			for(int i=n;i<=k;++i){
				//cout<<"i:"<<i<<"\n";
				if(dfs(1,i,0,0)){
					for(int j=1;j<=i;++j){
						printf("%c",ansa[j]);
					}
					printf("\n");
					flag=false;
					break;
				}
			}
			if(flag)printf("Impossible\n");
			continue;
		
	}
}

